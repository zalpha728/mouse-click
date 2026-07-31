### 鼠标连点器v1.0配置

## 功能要求：

# 自定义鼠标键位点击顺序和点击频率（时间间隔）和超时退出功能

# 快捷键配置，后台也可以启动、关闭连点

1. 时钟周期配置

    timer文件配置时钟周期

        信号：
            频率信号 freSignal      以设定连点频率发送该信号，来处理连点信息
            超时信号 timeoutSignal  连点时间超过时间阈值则发送该信号，强制超时退出连点，防止软件过载

        槽函数：
            开始信号 start 接收到startSignal则开始连点器连点
            停止信号 stop 接收到stopSignal则终止连点器连点

            点击按钮选择  setButton 选择点击按钮

        函数：
            构造函数 Timer() 传入参数：父类，周期T，超时时间timeout
            析构函数

2. 连点器配置
    使用vector容器配置点击顺序
    MouseClick文件配置连点器
        信号：
            中止信号 stopSignal     发送到时钟周期函数，终止连点信号
            开始信号 startSignal    发送到时钟周期函数，开始连点信号

        槽函数：
            点击信号 click  触发则点击一次鼠标
            终止点击 stop   


3. UI界面

主界面
    按钮：
        选择按钮 saveButton             保存鼠标配置
        配置按钮 configButton           配置鼠标连点顺序
        设置快捷键按钮  settingButton   设置鼠标快捷键
    显示：
        点击频率(Hz)
        超时周期(s)
    信号：
        开始连点信号    start
配置界面

    

