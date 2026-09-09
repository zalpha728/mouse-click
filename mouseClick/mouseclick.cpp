#include "mouseclick.h"
#include <QDebug>
#ifdef _WIN32
#include <windows.h>
#endif

void MouseClick::click(Qt::MouseButton button)
{
#ifdef _WIN32
    // 使用 Windows SendInput 模拟鼠标点击（高性能，适合高频连点）
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = (button == Qt::RightButton) ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_LEFTDOWN;
    SendInput(1, &input, sizeof(INPUT));
    input.mi.dwFlags = (button == Qt::RightButton) ? MOUSEEVENTF_RIGHTUP : MOUSEEVENTF_LEFTUP;
    SendInput(1, &input, sizeof(INPUT));
#else
    Q_UNUSED(button);
    qWarning() << "MouseClick is only supported on Windows";
#endif
}

void MouseClick::toggle()
{
    if (Timer::timer().isRunning())
        emit stopSignal();
    else
        emit startSignal();
}

void MouseClick::stop()
{
    emit stopSignal();
}

MouseClick& MouseClick::mouseClick()
{
    static MouseClick instance;
    return instance;
}

MouseClick::MouseClick()
{
    Timer& clickClock = Timer::timer();

    // 点击槽在工作线程内同步执行（DirectConnection）：
    // 时序更精确，也不会在 GUI 事件队列里堆积出"停止后仍点击"的残留事件。
    connect(&clickClock, &Timer::freSignal, this, &MouseClick::click, Qt::DirectConnection);
    connect(&clickClock, &Timer::timeoutSignal, this, &MouseClick::stop);
    connect(this, &MouseClick::startSignal, &clickClock, &Timer::start, Qt::DirectConnection);
    connect(this, &MouseClick::stopSignal, &clickClock, &Timer::stop, Qt::DirectConnection);
    qDebug() << "MouseClick entity inited successfully";

    toggleHotkey = new QHotkey(clickToggleShortCut, true, this);
    connect(toggleHotkey, &QHotkey::activated, this, &MouseClick::toggle);
    if (!toggleHotkey->isRegistered())
        qWarning() << "toggle hotkey failed to register:" << clickToggleShortCut.toString();
}

QKeySequence MouseClick::toggleShortcut() const
{
    return toggleHotkey->shortcut();
}

bool MouseClick::setToggleShortcut(const QKeySequence &key)
{
    return toggleHotkey->setShortcut(key, true);
}

bool MouseClick::isToggleHotkeyRegistered() const
{
    return toggleHotkey->isRegistered();
}

void MouseClick::suspendHotkeys()
{
    toggleHotkey->setRegistered(false);
}

void MouseClick::resumeHotkeys()
{
    toggleHotkey->setRegistered(true);
}
