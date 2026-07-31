#include "timer.h"
#include "mainwindow.h"
#include <QThread>
#include <QDebug>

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
    qDebug() << "MouseClick started successfully";
}

void Timer::stop()
{
    m_running = false;
}

void Timer::setButton(Qt::MouseButton button)
{
    m_button = button;
}

void Timer::infoUpdate(std::chrono::duration<double> T, std::chrono::duration<double> timeout)
{
    m_T = T;
    m_timeout = timeout;
}

double Timer::getPeriodS() const
{
    return m_T.count();
}

double Timer::getTimeoutS() const
{
    return m_timeout.count();
}

void Timer::updateButtonFromCustomizedData()
{
    if (clickedSelect == -1) {
        // 左键模式
        setButton(Qt::LeftButton);
    } else if (clickedSelect == 1) {
        // 右键模式
        setButton(Qt::RightButton);
    } else {
        // 自定义模式 (clickedSelect == 0)
        if (g_customizedData.empty()) {
            qDebug() << "[customized] g_customizedData is empty, keeping current button";
            return;
        }
        size_t size = g_customizedData.size();
        for (size_t i = 0; i < size; ++i) {
            if (g_customizedIndex >= size) g_customizedIndex = 0;
            const QString& val = g_customizedData[g_customizedIndex];
            if (val.compare("L", Qt::CaseInsensitive) == 0) {
                setButton(Qt::LeftButton);
                qDebug() << "[customized] index" << g_customizedIndex << "-> LeftButton";
                ++g_customizedIndex;
                return;
            } else if (val.compare("R", Qt::CaseInsensitive) == 0) {
                setButton(Qt::RightButton);
                qDebug() << "[customized] index" << g_customizedIndex << "-> RightButton";
                ++g_customizedIndex;
                return;
            }
            ++g_customizedIndex;
        }
        // 遍历完所有元素都没找到 L/R，回绕到 0
        qDebug() << "[customized] no L/R found in data, reset index to 0";
        g_customizedIndex = 0;
    }
}

void Timer::runLoop()
{
    while (!m_stopFlag) {
        // 等待 start() 被调用
        while (!m_stopFlag && !m_running) {
            QThread::msleep(20);
        }
        if (m_stopFlag) break;

        auto startTime = steady_clock::now();

        // 连点循环
        while (!m_stopFlag && m_running) {
            auto loopStart = steady_clock::now();

            updateButtonFromCustomizedData();
            emit freSignal(m_button);

            // 检查是否超时
            auto elapsed = steady_clock::now() - startTime;
            if (elapsed > m_timeout) {
                emit timeoutSignal();
                m_running = false;
                break;
            }

            // 计算本次循环已用时间，精确睡眠剩余时间
            auto workDuration = steady_clock::now() - loopStart;
            auto sleepDuration = m_T - workDuration;
            if (sleepDuration > duration<double>(0)) {
                auto sleepEnd = steady_clock::now() + sleepDuration;
                while (!m_stopFlag && m_running && steady_clock::now() < sleepEnd) {
                    QThread::msleep(1);
                }
            }
        }
    }
}