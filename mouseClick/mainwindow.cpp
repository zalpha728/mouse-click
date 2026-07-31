#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QRegularExpression>
#include <QDebug>
#include <QMouseEvent>
#include <chrono>

using namespace std::chrono;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //初始化窗口界面
    ui->setupUi(this);
    this -> setFixedSize(300, 400);

    // 为 label 安装事件过滤器，实现点击切换频率/周期
    ui->label->installEventFilter(this);
    // 让 label 能够接收鼠标点击事件
    ui->label->setCursor(Qt::PointingHandCursor);

    //帮助按钮
    connect(ui->helpButton, &QPushButton::clicked, this, [this]()
    {
        qDebug() << "helpwidget showed successfully";
        HelpWidget *help = new HelpWidget(this);
        help->show();
    });

    //配置频率和超时时间
    connect(ui->confirmButton, &QPushButton::clicked, this, [this]()
    {
        bool ok1 = false;
        bool ok2 = false;

        // 读取 freEdit 值
        double freValue = ui->freEdit->text().toDouble(&ok1);
        // 读取 timeoutEdit 值
        double timeoutValue = ui->timeoutEdit->text().toDouble(&ok2);

        // 合法性判断
        bool valid = ok1 && ok2;
        double periodMs = 0;
        if (valid) {
            // 将 freEdit 值转为周期(ms)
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
            // 检查周期范围
            if (valid && periodMs < PERIOD_MIN_MS) {
                valid = false;
            }
            // 检查超时范围
            if (valid && (timeoutValue < TIMEOUT_MIN_S || timeoutValue > TIMEOUT_MAX_S)) {
                valid = false;
            }
        }

        if (!valid) {
            // 非法输入：显示 "input error"，不上传
            ui->freEdit->setText(QString(INPUT_ERROR_TEXT));
            ui->timeoutEdit->setText(QString(INPUT_ERROR_TEXT));
        } else {
            // 合法输入：上传到 Timer
            double T_seconds = periodMs / 1000.0;
            Timer::timer().infoUpdate(
                duration<double>(T_seconds),
                duration<double>(timeoutValue));
        }
    });
    connect(ui->showButton, &QPushButton::clicked, this, [this]()
    {
        // 从 Timer 读取当前存储的周期和超时时间
        double T_s = Timer::timer().getPeriodS();
        double timeout_s = Timer::timer().getTimeoutS();

        // 根据当前模式显示
        if (m_isPeriodMode) {
            // 周期模式：显示 ms
            double periodMs = T_s * 1000.0;
            ui->freEdit->setText(QString::number(periodMs, 'f', 2));
        } else {
            // 频率模式：显示 Hz
            double freqHz = (T_s > 0) ? (1.0 / T_s) : 0;
            ui->freEdit->setText(QString::number(freqHz, 'f', 2));
        }
        ui->timeoutEdit->setText(QString::number(timeout_s, 'f', 2));
    });

    //选择连点方式
    connect(ui->clearButton, &QPushButton::clicked, this, [this]()
    {
        ui->customizedEdit->clear();
        ui->timeoutEdit->clear();
        ui->freEdit->clear();
    });
    connect(ui->leftSelect, &QRadioButton::toggled, this, [this](bool checked)
    {
        if(checked)
            {
                clickedSelect = -1;
                qDebug() << "Left mouse mode selected";
            }
    });
    connect(ui->rightSelect, &QRadioButton::toggled, this, [this](bool checked)
    {
        if(checked)
            {
                clickedSelect = 1;
                qDebug() << "Right mouse mode selected";
            }
    });
    connect(ui->customizedSelect, &QRadioButton::toggled, this, [this](bool checked)
    {
        if(checked)
            {
                qDebug() << "customized mouse mode selected";
                clickedSelect = 0;
                g_customizedIndex = 0;

                // 清空容器并重新填充（逐字符过滤，只保留 L/l/R/r）
                g_customizedData.clear();
                QString text = ui->customizedEdit->text().trimmed();
                for (const QChar& ch : text) {
                    if (ch == 'L' || ch == 'l' || ch == 'R' || ch == 'r') {
                        g_customizedData.push_back(QString(ch));
                    }
                }
            }
    });

    // 自定义编辑框文本变化时，若当前为自定义模式则实时更新序列
    connect(ui->customizedEdit, &QLineEdit::textChanged, this, [this](const QString& text)
    {
        if (clickedSelect == 0) {
            g_customizedIndex = 0;
            g_customizedData.clear();
            // 逐字符过滤，只保留 L/l/R/r
            for (const QChar& ch : text.trimmed()) {
                if (ch == 'L' || ch == 'l' || ch == 'R' || ch == 'r') {
                    g_customizedData.push_back(QString(ch));
                }
            }
        }
    });

    //快捷键配置：


    //鼠标点击对象初始化
    MouseClick& mc = MouseClick::mouseClick();

    // 初始化快捷键按钮文字
    ui->startShortcutBtn->setText(mc.startShortcut().toString());
    ui->stopShortcutBtn->setText(mc.stopShortcut().toString());

    // 启动快捷键按钮 - 点击进入录制状态
    connect(ui->startShortcutBtn, &QPushButton::clicked, this, [this, &mc]()
    {
        if (m_recordState != RecordState::None)
            return;  // 已在录制中，忽略
        m_recordState = RecordState::RecordingStart;
        m_recordingBtn = ui->startShortcutBtn;
        mc.suspendHotkeys();
        m_recordingBtn->setText("...按下新快捷键 (Esc 取消)...");
        setFocus();  // 让主窗口获取焦点以接收按键事件
        m_recordingBtn->setStyleSheet("color: red;");
    });

    // 停止快捷键按钮 - 点击进入录制状态
    connect(ui->stopShortcutBtn, &QPushButton::clicked, this, [this, &mc]()
    {
        if (m_recordState != RecordState::None)
            return;
        m_recordState = RecordState::RecordingStop;
        m_recordingBtn = ui->stopShortcutBtn;
        mc.suspendHotkeys();
        m_recordingBtn->setText("...按下新快捷键 (Esc 取消)...");
        setFocus();  // 让主窗口获取焦点以接收按键事件
        m_recordingBtn->setStyleSheet("color: red;");
    });

    // 状态指示器：每 200ms 轮询 Timer 运行状态
    m_statusTimer = new QTimer(this);
    connect(m_statusTimer, &QTimer::timeout, this, &MainWindow::updateStatusIndicator);
    m_statusTimer->start(200);
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->label && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            // 切换模式
            m_isPeriodMode = !m_isPeriodMode;

            // 更新 label 文字
            if (m_isPeriodMode) {
                ui->label->setText(QString("周期(ms)："));
            } else {
                ui->label->setText(QString("频率(Hz)："));
            }

            // 自动转换 freEdit 中的数值（仅当内容不为 "input error" 且可解析时）
            QString currentText = ui->freEdit->text().trimmed();
            if (currentText != QString(INPUT_ERROR_TEXT)) {
                bool ok = false;
                double val = currentText.toDouble(&ok);
                if (ok && val > 0) {
                    double newVal;
                    if (m_isPeriodMode) {
                        // 刚从频率切换到周期：Hz → ms
                        newVal = 1000.0 / val;
                    } else {
                        // 刚从周期切换到频率：ms → Hz
                        newVal = 1000.0 / val;
                    }
                    ui->freEdit->setText(QString::number(newVal, 'f', 2));
                }
            }

            return true;  // 事件已处理
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // 录制模式：捕获按键
    if (m_recordState != RecordState::None) {
        applyRecordedShortcut(static_cast<Qt::Key>(event->key()), event->modifiers());
        return;
    }
    QMainWindow::keyPressEvent(event);
}

void MainWindow::applyRecordedShortcut(Qt::Key key, Qt::KeyboardModifiers mods)
{
    // 忽略纯修饰键
    if (key == Qt::Key_Control || key == Qt::Key_Alt || key == Qt::Key_Shift || key == Qt::Key_Meta)
        return;

    // Esc 取消录制
    if (key == Qt::Key_Escape) {
        m_recordState = RecordState::None;
        MouseClick::mouseClick().resumeHotkeys();
        if (m_recordingBtn) {
            m_recordingBtn->setStyleSheet("");
            // 恢复原始快捷键文字
            if (m_recordingBtn == ui->startShortcutBtn)
                m_recordingBtn->setText(MouseClick::mouseClick().startShortcut().toString());
            else
                m_recordingBtn->setText(MouseClick::mouseClick().stopShortcut().toString());
            m_recordingBtn = nullptr;
        }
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

    MouseClick &mc = MouseClick::mouseClick();
    const QKeySequence &otherShortcut = (m_recordState == RecordState::RecordingStart)
                                            ? mc.stopShortcut()
                                            : mc.startShortcut();

    // 不能与另一个快捷键相同
    if (newShortcut == otherShortcut)
        return;

    bool ok = false;
    if (m_recordState == RecordState::RecordingStart) {
        ok = mc.setStartShortcut(newShortcut);
    } else {
        ok = mc.setStopShortcut(newShortcut);
    }

    if (ok && m_recordingBtn) {
        m_recordingBtn->setText(newShortcut.toString());
    }

    // 恢复热键注册并退出录制状态
    mc.resumeHotkeys();
    m_recordState = RecordState::None;
    if (m_recordingBtn) {
        m_recordingBtn->setStyleSheet("");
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