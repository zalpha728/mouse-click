#include "timer.h"
#include <QThread>
#include <QDebug>
#include <QMutexLocker>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std::chrono;

Timer& Timer::timer()
{
    static Timer inst;
    return inst;
}

Timer::Timer()
{
    moveToThread(&m_thread);
    connect(&m_thread, &QThread::started, this, &Timer::runLoop);
    m_thread.start();
}

Timer::~Timer()
{
    m_stopFlag = true;
    if (m_thread.isRunning()) {
        m_thread.quit();
        m_thread.wait(3000);
    }
}

void Timer::start()
{
    m_running = true;
    qDebug() << "clicking started";
}

void Timer::stop()
{
    m_running = false;
}

void Timer::infoUpdate(std::chrono::duration<double> T, std::chrono::duration<double> timeout)
{
    m_T = T;
    m_timeout = timeout;
}

void Timer::setClickMode(ClickMode mode)
{
    m_mode = mode;
    if (mode == ClickMode::Custom) {
        QMutexLocker lock(&m_customMutex);
        m_customIndex = 0; // 切换到自定义模式时从头播放序列
    }
}

ClickMode Timer::clickMode() const
{
    return m_mode.load();
}

void Timer::setCustomSequence(const QString &text)
{
    std::vector<QString> filtered;
    const QString trimmed = text.trimmed();
    for (const QChar &ch : trimmed) {
        if (ch == 'L' || ch == 'l' || ch == 'R' || ch == 'r')
            filtered.push_back(QString(ch));
    }
    QMutexLocker lock(&m_customMutex);
    m_custom = std::move(filtered);
    m_customIndex = 0;
}

double Timer::getPeriodS() const
{
    return m_T.load().count();
}

double Timer::getTimeoutS() const
{
    return m_timeout.load().count();
}

Qt::MouseButton Timer::nextButton()
{
    switch (m_mode.load()) {
    case ClickMode::Right:
        m_button = Qt::RightButton;
        break;
    case ClickMode::Custom: {
        QMutexLocker lock(&m_customMutex);
        if (!m_custom.empty()) {
            if (m_customIndex >= m_custom.size())
                m_customIndex = 0;
            const QString &val = m_custom[m_customIndex++];
            m_button = (val.compare("L", Qt::CaseInsensitive) == 0)
                           ? Qt::LeftButton
                           : Qt::RightButton;
        }
        // 序列为空：沿用上一个按钮
        break;
    }
    case ClickMode::Left:
    default:
        m_button = Qt::LeftButton;
        break;
    }
    return m_button;
}

void Timer::runLoop()
{
#ifdef _WIN32
    // 提升系统定时器分辨率到 ~1ms，让高频连点周期更准确
    timeBeginPeriod(1);
#endif
    while (!m_stopFlag) {
        // 等待 start() 被调用
        while (!m_stopFlag && !m_running) {
            QThread::msleep(20);
        }
        if (m_stopFlag)
            break;

        auto startTime = steady_clock::now();

        // 连点循环
        while (!m_stopFlag && m_running) {
            auto loopStart = steady_clock::now();

            emit freSignal(nextButton());

            // 检查是否超时
            auto elapsed = steady_clock::now() - startTime;
            if (elapsed > m_timeout.load()) {
                emit timeoutSignal();
                m_running = false;
                break;
            }

            // 精确睡眠剩余时间
            auto workDuration = steady_clock::now() - loopStart;
            auto sleepDuration = m_T.load() - workDuration;
            if (sleepDuration > duration<double>(0)) {
                auto sleepEnd = steady_clock::now() + sleepDuration;
                while (!m_stopFlag && m_running && steady_clock::now() < sleepEnd) {
                    QThread::msleep(1);
                }
            }
        }
    }
#ifdef _WIN32
    timeEndPeriod(1);
#endif
}
