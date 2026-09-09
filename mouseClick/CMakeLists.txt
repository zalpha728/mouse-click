cmake_minimum_required(VERSION 3.19)
project(mouseClick LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

# ----------  QHotkey 源文件按平台区分  ----------
set(QHOTKEY_HEADERS
    QHotkey/QHotkey/qhotkey.h
    QHotkey/QHotkey/qhotkey_p.h
)

set(QHOTKEY_COMMON_SOURCES
    QHotkey/QHotkey/qhotkey.cpp
)

# 根据当前平台添加对应的实现文件及链接库
if(WIN32)
    set(QHOTKEY_PLATFORM_SOURCES
        QHotkey/QHotkey/qhotkey_win.cpp
    )
    set(QHOTKEY_PLATFORM_LIBS user32 winmm)   # user32: RegisterHotKey; winmm: timeBeginPeriod 高精度定时
elseif(APPLE)
    set(QHOTKEY_PLATFORM_SOURCES
        QHotkey/QHotkey/qhotkey_mac.cpp
    )
    set(QHOTKEY_PLATFORM_LIBS "-framework Carbon")
elseif(UNIX AND NOT APPLE)   # Linux / X11
    set(QHOTKEY_PLATFORM_SOURCES
        QHotkey/QHotkey/qhotkey_x11.cpp
    )
    find_package(X11 REQUIRED)                 # 必须找到 X11
    set(QHOTKEY_PLATFORM_LIBS X11::X11)
endif()

# ----------  生成可执行文件  ----------
qt_add_executable(mouseClick
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    ${QHOTKEY_HEADERS}
    ${QHOTKEY_COMMON_SOURCES}
    ${QHOTKEY_PLATFORM_SOURCES}
    timer.h timer.cpp
    mouseclick.h mouseclick.cpp
    helpwidget.h helpwidget.cpp helpwidget.ui
)

# Windows 图标/版本资源仅在 Windows 下编译
if(WIN32)
    target_sources(mouseClick PRIVATE resources.rc)
endif()

# 让 #include "qhotkey.h" 能直接找到头文件（假设你的代码里是这样引用的）
target_include_directories(mouseClick PRIVATE QHotkey/QHotkey)

# ----------  翻译文件  ----------
qt_add_translations(
    TARGETS mouseClick
    TS_FILES mouseClick_zh_CN.ts
)

# ----------  链接库  ----------
target_link_libraries(mouseClick
    PRIVATE
        Qt::Core
        Qt::Widgets
        ${QHOTKEY_PLATFORM_LIBS}
)

# ----------  安装与部署  ----------
install(TARGETS mouseClick
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET mouseClick
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})