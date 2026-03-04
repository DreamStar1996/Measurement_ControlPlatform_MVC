#-------------------------------------------------
# Frm_DBData.pri - 数据库管理模块
#-------------------------------------------------

CONFIG += warning_off

HEADERS += \
    $$PWD/Frm_DBPage.h \
    $$PWD/App_DBBase.h \
    $$PWD/App_DBTableList.h \
    $$PWD/dbdelegate.h

SOURCES += \
    $$PWD/Frm_DBPage.cpp \
    $$PWD/App_DBBase.cpp \
    $$PWD/App_DBTableList.cpp \
    $$PWD/dbdelegate.cpp
