#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QEvent>
#include <QKeyEvent>
#include <QPushButton>
#include <QTimer>
#include <vector>
#include <QString>

#include "helpwidget.h"
#include "mouseclick.h"

// 常量定义
#define PERIOD_MIN_MS       2        // 周期最小值(ms)
#define TIMEOUT_MIN_S       1        // 超时最小值(s)
#define TIMEOUT_MAX_S       3600     // 超时最大值(s)
#define INPUT_ERROR_TEXT    "input error"  // 非法输入时的显示文本
#define DEFAULT_PERIOD_S    0.1      // 默认周期(秒)
#define DEFAULT_TIMEOUT_S   10       // 默认超时(秒)

inline int8_t clickedSelect = 1;

// 全局自定义连点序列
inline std::vector<QString> g_customizedData;
inline size_t g_customizedIndex = 0;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// 快捷键录制状态
enum class RecordState { None, RecordingStart, RecordingStop };

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    void applyRecordedShortcut(Qt::Key key, Qt::KeyboardModifiers mods);

    Ui::MainWindow *ui;
    bool m_isPeriodMode = false;  // false=频率(Hz)模式, true=周期(ms)模式
    RecordState m_recordState = RecordState::None;
    QPushButton *m_recordingBtn = nullptr;  // 当前正在录制的按钮
    QTimer *m_statusTimer = nullptr;         // 状态轮询定时器

    void updateStatusIndicator();
};
#endif // MAINWINDOW_H