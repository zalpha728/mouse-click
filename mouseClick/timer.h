#ifndef TIMER_H
#define TIMER_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QString>
#include <vector>
#include <chrono>
#include <atomic>

// 连点按钮模式
enum class ClickMode { Left, Right, Custom };

class Timer : public QObject
{
    Q_OBJECT

signals:
    // freSignal: 每个周期发送一次，触发一次鼠标点击
    void freSignal(Qt::MouseButton button);
    // timeoutSignal: 超过设定时长后发出，强制结束连点
    void timeoutSignal();

public slots:
    void start();
    void stop();

public:
    Timer(const Timer&) = delete;
    Timer& operator=(const Timer&) = delete;

    static Timer& timer();
    ~Timer() override;

    void infoUpdate(std::chrono::duration<double> T = std::chrono::duration<double>(0.1),
        std::chrono::duration<double> timeout = std::chrono::duration<double>(10));

    void setClickMode(ClickMode mode);
    ClickMode clickMode() const;
    void setCustomSequence(const QString &text);

    double getPeriodS() const;
    double getTimeoutS() const;

    bool isRunning() const { return m_running.load(); }

private slots:
    void runLoop();

private:
    Qt::MouseButton nextButton();
    Timer();

    QThread m_thread;

    // 以下状态被 GUI 线程写、工作线程读，必须原子化
    std::atomic<bool> m_stopFlag{false};
    std::atomic<bool> m_running{false};
    std::atomic<ClickMode> m_mode{ClickMode::Left};
    std::atomic<std::chrono::duration<double>> m_T{std::chrono::duration<double>(0.1)};
    std::atomic<std::chrono::duration<double>> m_timeout{std::chrono::duration<double>(10)};

    // 自定义点击序列：GUI 线程整段替换，工作线程逐项读取，用互斥锁保护
    QMutex m_customMutex;
    std::vector<QString> m_custom;
    size_t m_customIndex = 0;

    // 仅工作线程访问，无需原子
    Qt::MouseButton m_button = Qt::LeftButton;
};

#endif // TIMER_H
