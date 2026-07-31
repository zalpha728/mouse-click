#include "mouseclick.h"
#include <windows.h>
#include <QDebug>

void MouseClick::click(Qt::MouseButton button)
{
    // 使用 Windows SendInput 模拟鼠标点击（高性能，适合高频连点）
    INPUT input = {};
    input.type = INPUT_MOUSE;

    if (button == Qt::RightButton) {
        input.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
    } else {
        input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    }
    SendInput(1, &input, sizeof(INPUT));

    if (button == Qt::RightButton) {
        input.mi.dwFlags = MOUSEEVENTF_RIGHTUP;
    } else {
        input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
    }
    SendInput(1, &input, sizeof(INPUT));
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

    connect(&clickClock, &Timer::freSignal, this, &MouseClick::click);
    connect(&clickClock, &Timer::timeoutSignal, this, &MouseClick::stop);
    connect(this, &MouseClick::startSignal, &clickClock, &Timer::start, Qt::DirectConnection);
    connect(this, &MouseClick::stopSignal, &clickClock, &Timer::stop, Qt::DirectConnection);
    qDebug() << "MouseClick entity inited successfully";
    startHotkey = new QHotkey(clickStartShortCut, true, this);
    connect(startHotkey,  &QHotkey::activated, this, &MouseClick::startSignal);
    stopHotkey = new QHotkey(clickStopShortCut, true, this);
    connect(stopHotkey,  &QHotkey::activated, this, &MouseClick::stopSignal);
}

QKeySequence MouseClick::startShortcut() const
{
    return startHotkey->shortcut();
}

QKeySequence MouseClick::stopShortcut() const
{
    return stopHotkey->shortcut();
}

bool MouseClick::setStartShortcut(const QKeySequence &key)
{
    return startHotkey->setShortcut(key, true);
}

bool MouseClick::setStopShortcut(const QKeySequence &key)
{
    return stopHotkey->setShortcut(key, true);
}

void MouseClick::suspendHotkeys()
{
    startHotkey->setRegistered(false);
    stopHotkey->setRegistered(false);
}

void MouseClick::resumeHotkeys()
{
    startHotkey->setRegistered(true);
    stopHotkey->setRegistered(true);
}
