#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QMouseEvent>
#include <QApplication>
#include <QMessageBox>
#include <QSettings>
#include <cmath>
#include <chrono>

using namespace std::chrono;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //初始化窗口界面
    ui->setupUi(this);
    setFixedSize(300, 400);

    // 为 label 安装事件过滤器，实现点击切换频率/周期
    ui->label->installEventFilter(this);
    ui->label->setCursor(Qt::PointingHandCursor);

    // 录制快捷键期间，在整个应用层面捕获按键（不依赖具体控件焦点）
    qApp->installEventFilter(this);

    //帮助按钮
    connect(ui->helpButton, &QPushButton::clicked, this, [this]()
    {
        auto *help = new HelpWidget(this);
        help->setAttribute(Qt::WA_DeleteOnClose); // 关闭即释放，避免多开累积
        help->show();
    });

    //配置频率和超时时间
    connect(ui->confirmButton, &QPushButton::clicked, this, [this]()
    {
        bool ok1 = false;
        bool ok2 = false;

        double freValue = ui->freEdit->text().toDouble(&ok1);
        double timeoutValue = ui->timeoutEdit->text().toDouble(&ok2);

        // 合法性判断：可解析 + 有限数值（拒绝 nan/inf）
        bool valid = ok1 && ok2 && std::isfinite(freValue) && std::isfinite(timeoutValue);
        double periodMs = 0;
        if (valid) {
            if (!m_isPeriodMode) {
                // 频率模式：period_ms = 1000 / freq
                if (freValue <= 0) {
                    valid = false;
                } else {
                    periodMs = 1000.0 / freValue;
                }
            } else {
                // 周期模式：直接使用
                periodMs = freValue;
            }
            if (valid && periodMs < PERIOD_MIN_MS) {
                valid = false;
            }
            if (valid && (timeoutValue < TIMEOUT_MIN_S || timeoutValue > TIMEOUT_MAX_S)) {
                valid = false;
            }
        }

        if (!valid) {
            ui->freEdit->setText(QString(INPUT_ERROR_TEXT));
            ui->timeoutEdit->setText(QString(INPUT_ERROR_TEXT));
        } else {
            Timer::timer().infoUpdate(
                duration<double>(periodMs / 1000.0),
                duration<double>(timeoutValue));
        }
    });

    // 从 Timer 读取当前存储的周期和超时时间
    connect(ui->showButton, &QPushButton::clicked, this, [this]()
    {
        double T_s = Timer::timer().getPeriodS();
        double timeout_s = Timer::timer().getTimeoutS();

        if (m_isPeriodMode) {
            ui->freEdit->setText(QString::number(T_s * 1000.0, 'f', 2));
        } else {
            ui->freEdit->setText(QString::number(T_s > 0 ? (1.0 / T_s) : 0.0, 'f', 2));
        }
        ui->timeoutEdit->setText(QString::number(timeout_s, 'f', 2));
    });

    //清空输入框
    connect(ui->clearButton, &QPushButton::clicked, this, [this]()
    {
        ui->customizedEdit->clear();
        ui->timeoutEdit->clear();
        ui->freEdit->clear();
    });

    //选择连点方式
    connect(ui->leftSelect, &QRadioButton::toggled, this, [this](bool checked)
    {
        if (checked)
            Timer::timer().setClickMode(ClickMode::Left);
    });
    connect(ui->rightSelect, &QRadioButton::toggled, this, [this](bool checked)
    {
        if (checked)
            Timer::timer().setClickMode(ClickMode::Right);
    });
    connect(ui->customizedSelect, &QRadioButton::toggled, this, [this](bool checked)
    {
        if (checked) {
            Timer::timer().setClickMode(ClickMode::Custom);
            Timer::timer().setCustomSequence(ui->customizedEdit->text());
        }
    });

    // 自定义编辑框文本变化时，若当前为自定义模式则实时更新序列
    connect(ui->customizedEdit, &QLineEdit::textChanged, this, [this](const QString &text)
    {
        if (ui->customizedSelect->isChecked())
            Timer::timer().setCustomSequence(text);
    });

    //鼠标点击对象初始化
    MouseClick& mc = MouseClick::mouseClick();

    // 初始化快捷键按钮文字
    ui->toggleShortcutBtn->setText(mc.toggleShortcut().toString());

    // 快捷键按钮 - 点击进入录制状态
    connect(ui->toggleShortcutBtn, &QPushButton::clicked, this, [this, &mc]()
    {
        if (m_recordState != RecordState::None)
            return;  // 已在录制中，忽略
        m_recordState = RecordState::Recording;
        m_recordingBtn = ui->toggleShortcutBtn;
        mc.suspendHotkeys();
        m_recordingBtn->setText("...按下新快捷键 (Esc 取消)...");
        setFocus();
        m_recordingBtn->setStyleSheet("color: red;");
    });

    // 录制期间若焦点完全离开本应用，则自动取消录制（避免卡死在录制态）
    connect(qApp, &QApplication::focusChanged, this, [this](QWidget *, QWidget *now)
    {
        if (m_recordState == RecordState::None)
            return;
        const bool outside = !now || (now != this && !isAncestorOf(now));
        if (outside)
            cancelRecording();
    });

    // 状态指示器：每 200ms 轮询 Timer 运行状态
    m_statusTimer = new QTimer(this);
    connect(m_statusTimer, &QTimer::timeout, this, &MainWindow::updateStatusIndicator);
    m_statusTimer->start(200);

    // 恢复上次的参数配置
    loadSettings();

    // 若默认快捷键注册失败，给出明确提示
    if (!mc.isToggleHotkeyRegistered())
        QMessageBox::warning(this, "提示",
            "全局快捷键注册失败，可能已被其他程序占用。\n请点击下方按钮重新设置一个组合键。");
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    // 录制模式：捕获按键（任意控件上的按键都交到这里处理）
    if (m_recordState != RecordState::None && event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
        applyRecordedShortcut(static_cast<Qt::Key>(keyEvent->key()), keyEvent->modifiers());
        return true;  // 事件已处理
    }

    if (watched == ui->label && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            // 切换模式
            m_isPeriodMode = !m_isPeriodMode;
            ui->label->setText(m_isPeriodMode ? QString("周期(ms)：") : QString("频率(Hz)："));

            // 自动转换 freEdit 中的数值（Hz 与 ms 互为倒数，两个方向公式相同）
            QString currentText = ui->freEdit->text().trimmed();
            if (currentText != QString(INPUT_ERROR_TEXT)) {
                bool ok = false;
                double val = currentText.toDouble(&ok);
                if (ok && val > 0 && std::isfinite(val)) {
                    ui->freEdit->setText(QString::number(1000.0 / val, 'f', 2));
                }
            }
            return true;  // 事件已处理
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::applyRecordedShortcut(Qt::Key key, Qt::KeyboardModifiers mods)
{
    // 忽略纯修饰键
    if (key == Qt::Key_Control || key == Qt::Key_Alt || key == Qt::Key_Shift || key == Qt::Key_Meta)
        return;

    MouseClick &mc = MouseClick::mouseClick();

    // Esc 取消录制
    if (key == Qt::Key_Escape) {
        cancelRecording();
        return;
    }

    // 去掉 modifiers 中的 Keypad 等杂项，只保留核心修饰键
    mods &= (Qt::ControlModifier | Qt::AltModifier | Qt::ShiftModifier | Qt::MetaModifier);

    // 构造新的快捷键
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QKeySequence newShortcut((key | mods).toCombined());
#else
    QKeySequence newShortcut(static_cast<int>(key | mods));
#endif

    if (newShortcut.isEmpty())
        return;

    const QKeySequence oldShortcut = mc.toggleShortcut();
    if (newShortcut == oldShortcut) {
        cancelRecording();  // 没变化，直接结束
        return;
    }

    const bool ok = mc.setToggleShortcut(newShortcut);
    if (!ok) {
        // 注册失败：回滚旧快捷键，并提示用户
        mc.setToggleShortcut(oldShortcut);
        QMessageBox::warning(this, "提示",
            "快捷键注册失败，可能已被其他程序占用，请换一个组合键。");
    }

    if (m_recordingBtn)
        m_recordingBtn->setText(mc.toggleShortcut().toString());

    cancelRecording();
}

void MainWindow::cancelRecording()
{
    if (m_recordState == RecordState::None)
        return;
    m_recordState = RecordState::None;
    MouseClick::mouseClick().resumeHotkeys();
    if (m_recordingBtn) {
        m_recordingBtn->setStyleSheet("");
        m_recordingBtn->setText(MouseClick::mouseClick().toggleShortcut().toString());
        m_recordingBtn = nullptr;
    }
}

void MainWindow::updateStatusIndicator()
{
    if (Timer::timer().isRunning()) {
        ui->statusLabel->setText("● 连点中");
        ui->statusLabel->setStyleSheet("color: red;");
    } else {
        ui->statusLabel->setText("● 空闲");
        ui->statusLabel->setStyleSheet("color: green;");
    }
}

void MainWindow::loadSettings()
{
    QSettings s("Zaolinx", "mouseClick");

    m_isPeriodMode = s.value("periodMode", false).toBool();
    ui->label->setText(m_isPeriodMode ? QString("周期(ms)：") : QString("频率(Hz)："));

    const double periodS = s.value("periodS", DEFAULT_PERIOD_S).toDouble();
    const double timeoutS = s.value("timeoutS", DEFAULT_TIMEOUT_S).toDouble();
    Timer::timer().infoUpdate(duration<double>(periodS), duration<double>(timeoutS));

    if (m_isPeriodMode)
        ui->freEdit->setText(QString::number(periodS * 1000.0, 'f', 2));
    else
        ui->freEdit->setText(QString::number(periodS > 0 ? (1.0 / periodS) : 0.0, 'f', 2));
    ui->timeoutEdit->setText(QString::number(timeoutS, 'f', 2));

    ui->customizedEdit->setText(s.value("customSequence").toString());

    const ClickMode mode = ClickMode(s.value("clickMode", int(ClickMode::Left)).toInt());
    switch (mode) {
    case ClickMode::Right:
        ui->rightSelect->setChecked(true);
        break;
    case ClickMode::Custom:
        ui->customizedSelect->setChecked(true);
        break;
    case ClickMode::Left:
    default:
        ui->leftSelect->setChecked(true);
        break;
    }
    Timer::timer().setClickMode(mode);

    const QString hotkey = s.value("toggleShortcut", "Ctrl+Alt+Q").toString();
    if (!hotkey.isEmpty()) {
        const QKeySequence seq(hotkey);
        if (!seq.isEmpty())
            MouseClick::mouseClick().setToggleShortcut(seq);
    }
    ui->toggleShortcutBtn->setText(MouseClick::mouseClick().toggleShortcut().toString());
}

void MainWindow::saveSettings()
{
    QSettings s("Zaolinx", "mouseClick");
    s.setValue("periodMode", m_isPeriodMode);
    s.setValue("periodS", Timer::timer().getPeriodS());
    s.setValue("timeoutS", Timer::timer().getTimeoutS());
    s.setValue("clickMode", int(Timer::timer().clickMode()));
    s.setValue("customSequence", ui->customizedEdit->text());
    s.setValue("toggleShortcut", MouseClick::mouseClick().toggleShortcut().toString());
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveSettings();
    QMainWindow::closeEvent(event);
}
