#ifndef MOUSECLICK_H
#define MOUSECLICK_H

#include <QObject>

#include "timer.h"
#include "qhotkey.h"

inline const QKeySequence clickToggleShortCut("Ctrl+Alt+Q");

class MouseClick : public QObject
{
    Q_OBJECT

signals:
    void startSignal();
    void stopSignal();

public slots:
    // 启动/停止切换：根据当前运行状态取反
    void toggle();
    // 鼠标点击函数
    void click(Qt::MouseButton button);
    // 停止点击函数
    void stop();

public:
    // 禁止拷贝构造
    MouseClick(const MouseClick&) = delete;
    MouseClick& operator=(const MouseClick&) = delete;

    // 唯一实例化对象
    static MouseClick& mouseClick();

    // 快捷键管理
    QKeySequence toggleShortcut() const;
    bool setToggleShortcut(const QKeySequence &key);
    bool isToggleHotkeyRegistered() const;
    void suspendHotkeys();
    void resumeHotkeys();

private:
    MouseClick();
    QHotkey *toggleHotkey = nullptr;
};

#endif // MOUSECLICK_H
