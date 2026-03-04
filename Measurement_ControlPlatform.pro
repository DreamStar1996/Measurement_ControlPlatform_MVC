QT       += core gui sql network charts widgets printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
greaterThan(QT_MAJOR_VERSION, 5): QT += core5compat

CONFIG += c++11 warning_off resources_big

RC_ICONS += Src/image/AVIC.ico

TARGET      = CeKong_Control
TEMPLATE    = app

#指定编译产生的文件分门别类放到对应目录
MOC_DIR     = temp/moc
RCC_DIR     = temp/rcc
UI_DIR      = temp/ui
OBJECTS_DIR = temp/obj

#指定编译生成的可执行文件放到源码上一级目录下的bin目录
!android {
!wasm {
DESTDIR = $$PWD/bin
}}

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

#引用分包模块
INCLUDEPATH += $$PWD
RESOURCES   += Src/main.qrc

INCLUDEPATH += $$PWD/Frm_Theme
include ($$PWD/Frm_Theme/Frm_Theme.pri)

INCLUDEPATH += $$PWD/Frm_DBData
include ($$PWD/Frm_DBData/Frm_DBData.pri)

INCLUDEPATH += $$PWD/Frm_ProjectManagement
include ($$PWD/Frm_ProjectManagement/Frm_ProjectManagement.pri)

INCLUDEPATH += $$PWD/Frm_EquipmentManagement
include ($$PWD/Frm_EquipmentManagement/Frm_EquipmentManagement.pri)

INCLUDEPATH += $$PWD/Frm_Settings
include ($$PWD/Frm_Settings/Frm_Settings.pri)

INCLUDEPATH += $$PWD/Logs
include ($$PWD/Logs/Logs.pri)

#INCLUDEPATH += $$PWD/UnitTests
#include ($$PWD/UnitTests/UnitTests.pro)

# QXlsx Excel读写库
INCLUDEPATH += $$PWD/QXlsx/header
include ($$PWD/QXlsx/QXlsx.pri)

SOURCES += \
    Frm_MenuBar.cpp \
    main.cpp \
    Index_MainFrame.cpp

HEADERS += \
    Frm_MenuBar.h \
    Index_MainFrame.h \
    OSCompat.h

FORMS += Index_MainFrame.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# UTF-8编码支持
msvc {
    QMAKE_CXXFLAGS += /utf-8
}
