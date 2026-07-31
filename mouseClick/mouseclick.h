#ifndef MOUSECLICK_H
#define MOUSECLICK_H

#include <QObject>

#include "timer.h"
#include "qhotkey.h"

inline const QKeySequence clickStartShortCut("Ctrl+Alt+Q");
inline const QKeySequence clickStopShortCut("Ctrl+Alt+W");

class MouseClick : public QObject
{
    Q_OBJECT

signals:
    void startSignal();
    void stopSignal();
public slots:
    //鼠标点击函数
    void click(Qt::MouseButton button);
    //停止点击函数
    void stop();
public:
    //禁止拷贝构造
    MouseClick(const MouseClick&) = delete;
    MouseClick& operator=(const MouseClick&) = delete;

    //唯一实例化对象
    static MouseClick& mouseClick();

    // 快捷键管理
    QKeySequence startShortcut() const;
    QKeySequence stopShortcut() const;
    bool setStartShortcut(const QKeySequence &key);
    bool setStopShortcut(const QKeySequence &key);
    void suspendHotkeys();
    void resumeHotkeys();

private:
    MouseClick();
    QHotkey *startHotkey = nullptr;
    QHotkey *stopHotkey = nullptr;
};

#endif // MOUSECLICK_H
