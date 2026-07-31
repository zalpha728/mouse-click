#ifndef TIMER_H
#define TIMER_H

#include <QObject>
#include <QThread>
#include <chrono>
#include <atomic>

class Timer : public QObject
{
    Q_OBJECT

signals:
    //freSignal:频率信号，以周期T发送调用鼠标连点
    void freSignal(Qt::MouseButton button);
    //timeoutSignal:超时信号，限制连点时间
    void timeoutSignal();

public slots:
    void start();
    void stop();

    void setButton(Qt::MouseButton button);

public:
    Timer(const Timer&) = delete;
    Timer& operator=(const Timer&) = delete;

    static Timer& timer();
    ~Timer();

    void infoUpdate(std::chrono::duration<double> T = std::chrono::duration<double>(0.1),
        std::chrono::duration<double> timeout = std::chrono::duration<double>(10));

    double getPeriodS() const;
    double getTimeoutS() const;

    bool isRunning() const { return m_running; }

private slots:
    void runLoop();

private:
    void updateButtonFromCustomizedData();
    Timer();
    QThread m_thread;
    std::atomic<bool> m_stopFlag{false};
    std::atomic<bool> m_running{false};
    std::chrono::duration<double> m_T = std::chrono::duration<double>(0.1);
    std::chrono::duration<double> m_timeout = std::chrono::duration<double>(10);
    Qt::MouseButton m_button = Qt::LeftButton;
};

#endif // TIMER_H