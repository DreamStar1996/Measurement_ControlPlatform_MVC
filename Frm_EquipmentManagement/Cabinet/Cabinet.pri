#-------------------------------------------------
# Cabinet.pri - 机柜管理模块 (Ela主题版)
# 无UI文件依赖，全部代码生成
#-------------------------------------------------
# 数据库表结构 (详见 总体组成-机柜.sql):
# - cabinet_main_table: 主表
# - cabinet_composition_table: 产品组成
# - cabinet_project_table: 应用项目
# - cabinet_detail_table: 产品详情(技术规格,一对一)
# - cabinet_change_record_table: 更改记录
#-------------------------------------------------

INCLUDEPATH += $$PWD
DEPENDPATH += $$PWD

HEADERS += \
    $$PWD/Frm_Cabinet.h \
    $$PWD/Cabinet_EditDialog.h \
    $$PWD/Cabinet_ProductComposition.h \
    $$PWD/Cabinet_ProjectApplication.h \
    $$PWD/Cabinet_ProductDetail.h \
    $$PWD/Cabinet_ChangeRecord.h

SOURCES += \
    $$PWD/Frm_Cabinet.cpp \
    $$PWD/Cabinet_EditDialog.cpp \
    $$PWD/Cabinet_ProductComposition.cpp \
    $$PWD/Cabinet_ProjectApplication.cpp \
    $$PWD/Cabinet_ProductDetail.cpp \
    $$PWD/Cabinet_ChangeRecord.cpp

# 需要的Qt模块
QT += sql

# 注意：需要先包含 Frm_Theme.pri
# 示例:
# include($$PWD/../Frm_Theme/Frm_Theme.pri)
# include($$PWD/Cabinet.pri)
