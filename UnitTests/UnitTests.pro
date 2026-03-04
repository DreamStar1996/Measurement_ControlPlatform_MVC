QT += testlib sql widgets
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

# 包含主项目的头文件路径
INCLUDEPATH += $$PWD/..
INCLUDEPATH += $$PWD/../Frm_DBData
INCLUDEPATH += $$PWD/../Frm_ProjectManagement
INCLUDEPATH += $$PWD/../Frm_ProjectManagement/Models
INCLUDEPATH += $$PWD/../Frm_ProjectManagement/Controllers
INCLUDEPATH += $$PWD/../Logs

# 包含主项目的源文件
include($$PWD/../Frm_DBData/Frm_DBData.pri)
include($$PWD/../Logs/Logs.pri)

# 测试源文件
SOURCES += \
    main.cpp \
    TestAppDBBase.cpp \
    TestProjectDataModel.cpp \
    TestAppLogger.cpp \
    TestProjectListController.cpp

HEADERS += \
    TestAppDBBase.h \
    TestProjectDataModel.h \
    TestAppLogger.h \
    TestProjectListController.h

# 测试数据库路径
DEFINES += TEST_DB_PATH=\\\"$$PWD/test_data\\\"
