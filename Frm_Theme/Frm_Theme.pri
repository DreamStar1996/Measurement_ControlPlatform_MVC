#-------------------------------------------------
# Frm_Theme.pri - ElaWidgetTools 完整版
# 适用于 Qt 5.14.2 MinGW (无私有API依赖)
# 包含 70+ 组件
#-------------------------------------------------

# 头文件路径
INCLUDEPATH += $$PWD
DEPENDPATH += $$PWD

# 资源文件
RESOURCES += $$PWD/ElaWidgetTools.qrc

#-------------------------------------------------
# 核心定义
#-------------------------------------------------
HEADERS += \
    $$PWD/ElaDef.h \
    $$PWD/ElaIcon.h \
    $$PWD/ElaTheme.h

SOURCES += \
    $$PWD/ElaIcon.cpp \
    $$PWD/ElaTheme.cpp

#-------------------------------------------------
# 基础组件 (ElaWidgets.h)
# - ElaComboBox, ElaCheckBox, ElaSpinBox
# - ElaPushButton, ElaLineEdit, ElaSlider
# - ElaText, ElaIconButton, ElaToolButton
# - ElaCalendarPicker, ElaTableView, ElaMenu
#-------------------------------------------------
HEADERS += $$PWD/ElaWidgets.h
SOURCES += $$PWD/ElaWidgets.cpp

#-------------------------------------------------
# 扩展组件 (ElaWidgetsPlus.h)
# - ElaScrollArea, ElaScrollBar, ElaProgressBar
# - ElaProgressRing, ElaToggleSwitch, ElaToggleButton
# - ElaRadioButton, ElaContentDialog, ElaInteractiveCard
# - ElaFlowLayout, ElaStatusBar, ElaSuggestBox
# - ElaBreadcrumbBar, ElaToolBar
#-------------------------------------------------
HEADERS += $$PWD/ElaWidgetsPlus.h
SOURCES += $$PWD/ElaWidgetsPlus.cpp

#-------------------------------------------------
# 卡片组件 (ElaCards.h)
# - ElaAcrylicUrlCard, ElaImageCard
# - ElaPopularCard, ElaPromotionCard
# - ElaReminderCard, ElaPromotionView
#-------------------------------------------------
HEADERS += $$PWD/ElaCards.h
SOURCES += $$PWD/ElaCards.cpp

#-------------------------------------------------
# 视图组件 (ElaViews.h)
# - ElaListView, ElaTreeView
# - ElaGraphicsView, ElaGraphicsScene
# - ElaGraphicsItem, ElaGraphicsLineItem
# - ElaScrollPage, ElaScrollPageArea
# - ElaPivot, ElaRoller, ElaRollerPicker
#-------------------------------------------------
HEADERS += $$PWD/ElaViews.h
SOURCES += $$PWD/ElaViews.cpp

#-------------------------------------------------
# 杂项组件 (ElaMisc.h)
# - ElaDialog, ElaDockWidget, ElaMenuBar
# - ElaLCDNumber, ElaToolTip, ElaColorDialog
# - ElaCalendar, ElaDrawerArea, ElaEventBus
# - ElaApplication, ElaMessageButton
# - ElaMultiSelectComboBox, ElaKeyBinder
# - ElaWidget, ElaLog, ElaNavigationRouter
#-------------------------------------------------
HEADERS += $$PWD/ElaMisc.h
SOURCES += $$PWD/ElaMisc.cpp

#-------------------------------------------------
# 导航栏
#-------------------------------------------------
HEADERS += $$PWD/ElaNavigationBar.h
SOURCES += $$PWD/ElaNavigationBar.cpp

#-------------------------------------------------
# 窗口组件 (ElaWindow, ElaAppBar)
#-------------------------------------------------
HEADERS += $$PWD/ElaWindow.h
SOURCES += $$PWD/ElaWindow.cpp

#-------------------------------------------------
# 消息组件
#-------------------------------------------------
HEADERS += $$PWD/ElaMessageBar.h
SOURCES += $$PWD/ElaMessageBar.cpp

#-------------------------------------------------
# 页面和标签
#-------------------------------------------------
HEADERS += \
    $$PWD/ElaNavPage.h \
    $$PWD/ElaTabWidget.h

SOURCES += \
    $$PWD/ElaNavPage.cpp \
    $$PWD/ElaTabWidget.cpp

#-------------------------------------------------
# 表格委托
#-------------------------------------------------
HEADERS += $$PWD/ElaTableDelegates.h
SOURCES += $$PWD/ElaTableDelegates.cpp

#-------------------------------------------------
# 数据库委托 (Ela主题版DbDelegate)
#-------------------------------------------------
HEADERS += $$PWD/ElaDbDelegate.h
SOURCES += $$PWD/ElaDbDelegate.cpp

#-------------------------------------------------
# 其他组件
#-------------------------------------------------
HEADERS += $$PWD/zoomableimagelabel.h
SOURCES += $$PWD/zoomableimagelabel.cpp

#-------------------------------------------------
# Windows 平台配置
#-------------------------------------------------
win32 {
    LIBS += -ldwmapi -luser32
}

#-------------------------------------------------
# 组件清单 (70+ 组件):
#
# 【基础输入】
# ElaComboBox, ElaCheckBox, ElaSpinBox, ElaDoubleSpinBox
# ElaSlider, ElaPushButton, ElaLineEdit, ElaPlainTextEdit
# ElaRadioButton, ElaToggleSwitch, ElaToggleButton
#
# 【按钮】
# ElaIconButton, ElaToolButton, ElaMessageButton
#
# 【容器】
# ElaScrollArea, ElaScrollPage, ElaScrollPageArea
# ElaDrawerArea, ElaFlowLayout
#
# 【卡片】
# ElaAcrylicUrlCard, ElaImageCard, ElaInteractiveCard
# ElaPopularCard, ElaPromotionCard, ElaReminderCard
#
# 【视图】
# ElaListView, ElaTreeView, ElaTableView
# ElaGraphicsView, ElaGraphicsScene
# ElaGraphicsItem, ElaGraphicsLineItem
# ElaPromotionView
#
# 【导航】
# ElaNavigationBar, ElaBreadcrumbBar, ElaPivot
# ElaNavigationRouter
#
# 【选择器】
# ElaCalendar, ElaCalendarPicker, ElaColorDialog
# ElaRoller, ElaRollerPicker, ElaMultiSelectComboBox
#
# 【对话框】
# ElaDialog, ElaContentDialog
#
# 【进度】
# ElaProgressBar, ElaProgressRing
#
# 【显示】
# ElaText, ElaLCDNumber, ElaToolTip, ElaMessageBar
#
# 【窗口】
# ElaWindow, ElaAppBar, ElaWidget
# ElaDockWidget, ElaTabWidget
#
# 【菜单】
# ElaMenu, ElaMenuBar, ElaStatusBar, ElaToolBar
#
# 【工具】
# ElaKeyBinder, ElaSuggestBox, ElaTheme, ElaIcon
# ElaEventBus, ElaApplication, ElaLog
#
# 【其他】
# zoomableimagelabel
#-------------------------------------------------
