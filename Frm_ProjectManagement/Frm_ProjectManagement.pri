INCLUDEPATH += $$PWD
DEPENDPATH += $$PWD

CONFIG += warning_off

# ==================== MVC架构文件 ====================
# Models - 数据模型层
# Views - 视图层（复用现有UI组件）
# Controllers - 控制器层

HEADERS += \
    $$PWD/Dialogs/MalfunctionEditDialog.h \
    $$PWD/Dialogs/ProjectEditDialog.h \
    $$PWD/Frm_Malfunction.h \
    $$PWD/Frm_ProjectManagement.h \
    $$PWD/Frm_IndexPage.h \
    $$PWD/Controllers/IndexPageController.h \
    $$PWD/Controllers/ProjectListController.h \
    $$PWD/Controllers/MalfunctionController.h \
    $$PWD/Models/ProjectDataModel.h \
    $$PWD/Models/ModuleDataModel.h \
    $$PWD/Models/RecentProjectModel.h \
    $$PWD/Models/AttentionItemModel.h \
    $$PWD/Models/ProjectListModel.h \
    $$PWD/Models/MalfunctionListModel.h \
    $$PWD/Views/StatCardView.h \
    $$PWD/Views/ChartCardView.h \
    $$PWD/Views/SidebarView.h

SOURCES += \
    $$PWD/Dialogs/MalfunctionEditDialog.cpp \
    $$PWD/Dialogs/ProjectEditDialog.cpp \
    $$PWD/Frm_Malfunction.cpp \
    $$PWD/Frm_ProjectManagement.cpp \
    $$PWD/Frm_IndexPage.cpp \
    $$PWD/Controllers/IndexPageController.cpp \
    $$PWD/Controllers/ProjectListController.cpp \
    $$PWD/Controllers/MalfunctionController.cpp \
    $$PWD/Models/ProjectDataModel.cpp \
    $$PWD/Models/ModuleDataModel.cpp \
    $$PWD/Models/RecentProjectModel.cpp \
    $$PWD/Models/AttentionItemModel.cpp \
    $$PWD/Models/ProjectListModel.cpp \
    $$PWD/Models/MalfunctionListModel.cpp \
    $$PWD/Views/StatCardView.cpp \
    $$PWD/Views/ChartCardView.cpp \
    $$PWD/Views/SidebarView.cpp
