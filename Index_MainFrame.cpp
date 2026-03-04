#include "Index_MainFrame.h"
#include "ui_Index_MainFrame.h"
#include "Frm_MenuBar.h"
#include "Frm_Theme/ElaNavigationBar.h"
#include "Frm_Theme/ElaTabWidget.h"
#include "Frm_ProjectManagement/Frm_IndexPage.h"
#include "Frm_DBData/Frm_DBPage.h"
#include "Frm_Settings/Frm_Settings.h"
#include "Frm_Settings/Frm_About.h"
#include "Frm_Settings/AppSettings.h"
#include "Frm_ProjectManagement/Frm_ProjectManagement.h"
#include "Frm_ProjectManagement/Frm_Malfunction.h"
#include "Frm_EquipmentManagement/Cabinet/Frm_Cabinet.h"
#include "Frm_DBData/App_DBBase.h"
#include "ElaMessageBar.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStatusBar>
#include <QDate>
#include <QTime>
#include <QFrame>
#include <QPainter>
#include <QGraphicsDropShadowEffect>
#include <QApplication>
#include <QFont>
#include <QOperatingSystemVersion>
#include <QDebug>

Index_MainFrame::Index_MainFrame(QWidget *parent) 
    : QMainWindow(parent)
    , ui(new Ui::Index_MainFrame)
    , m_centralWidget(nullptr)
    , m_menuBar(nullptr)
    , m_tabWidget(nullptr)
    , m_labelStatusInfo(nullptr)
    , m_timer(new QTimer(this))
{
    ui->setupUi(this);
    //setWindowTitle("测控系统管理平台 V1.0.1");
    resize(1280, 800);
    setMinimumSize(1024, 600);
    
    qDebug() << "初始化主窗口...";
    
    // 应用配置设置
    try {
        applySettings();
        
        // 设置主题
        if (appSettings) {
            eTheme->setThemeMode(appSettings->isDarkMode() ? ElaThemeType::Dark : ElaThemeType::Light);
        }
        
        initLayout();
        initStatusBar();
        updateTheme();
        
        // 监听配置变化
        if (appSettings) {
            connect(appSettings, &AppSettings::settingsChanged, this, &Index_MainFrame::onSettingsChanged);
            connect(appSettings, &AppSettings::fontSizeChanged, this, &Index_MainFrame::onFontSizeChanged);
            connect(appSettings, &AppSettings::refreshIntervalChanged, this, &Index_MainFrame::onRefreshIntervalChanged);
        }
        
        qDebug() << "主窗口初始化完成";
    }
    catch (const std::exception& e) {
        qCritical() << "主窗口初始化失败:" << e.what();
    }
}

Index_MainFrame::~Index_MainFrame() { 
    qDebug() << "开始析构主窗口...";
    
    // 先停止定时器
    if (m_timer && m_timer->isActive()) {
        m_timer->stop();
    }
    
    // 保存窗口位置
    try {
        if (appSettings && appSettings->rememberWindowPos()) {
            appSettings->setWindowGeometry(saveGeometry());
            appSettings->save();
            qDebug() << "窗口位置已保存";
        }
    }
    catch (const std::exception& e) {
        qWarning() << "保存窗口位置失败:" << e.what();
    }
    
    // 清理页面映射
    m_pageMap.clear();
    m_pageReverseMap.clear();
    
    delete ui;
    
    qDebug() << "主窗口析构完成";
}

void Index_MainFrame::applySettings()
{
    if (!appSettings) {
        qWarning() << "AppSettings未初始化";
        return;
    }
    
    // 应用字体大小
    QFont font = qApp->font();
    font.setPointSize(appSettings->fontSize());
    qApp->setFont(font);
    qDebug() << "应用字体大小:" << appSettings->fontSize();
    
    // 应用消息显示时间
    ElaMessageBar::setDefaultDisplayMsec(appSettings->messageDuration() * 1000);
    
    // 恢复窗口位置
    if (appSettings->rememberWindowPos()) {
        QByteArray geometry = appSettings->windowGeometry();
        if (!geometry.isEmpty()) {
            restoreGeometry(geometry);
            qDebug() << "恢复窗口位置";
        }
    }
    
    // 启动时最大化
    if (appSettings->startMaximized()) {
        QTimer::singleShot(0, this, [this]() {
            showMaximized();
            qDebug() << "窗口最大化";
        });
    }
}

void Index_MainFrame::onSettingsChanged()
{
    if (!appSettings) return;
    
    // 应用消息显示时间
    ElaMessageBar::setDefaultDisplayMsec(appSettings->messageDuration() * 1000);
    qDebug() << "配置已更新";
}

void Index_MainFrame::onFontSizeChanged(int size)
{
    QFont font = qApp->font();
    font.setPointSize(size);
    qApp->setFont(font);
    qDebug() << "字体大小已更新:" << size;
}

void Index_MainFrame::onRefreshIntervalChanged(int msec)
{
    Q_UNUSED(msec)
    qDebug() << "刷新间隔已更新:" << msec;
    // TODO: 通知各页面更新刷新间隔
}

void Index_MainFrame::initLayout() {
    m_centralWidget = new QWidget(this);
    m_centralWidget->setObjectName("CentralWidget");
    setCentralWidget(m_centralWidget);
    
    QHBoxLayout *mainLayout = new QHBoxLayout(m_centralWidget);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    m_menuBar = new Frm_MenuBar(this);
    mainLayout->addWidget(m_menuBar);
    
    m_tabWidget = new ElaTabWidget(this);
    m_tabWidget->setObjectName("MainTabWidget");
    m_tabWidget->setMinimumWidth(800);
    
    // Win7下禁用某些视觉效果以提升性能
#if defined(Q_OS_WIN)
    QOperatingSystemVersion current = QOperatingSystemVersion::current();
    if (current < QOperatingSystemVersion::Windows8) {
        qDebug() << "Win7模式：禁用某些视觉效果";
        // 可以在这里添加Win7特定的优化
    }
#endif
    
    mainLayout->addWidget(m_tabWidget, 1);
    
    connect(m_menuBar, &Frm_MenuBar::menuItemClicked, this, &Index_MainFrame::onMenuItemClicked);
    connect(m_menuBar, &Frm_MenuBar::themeChanged, this, &Index_MainFrame::onThemeChanged);
    connect(m_tabWidget, &QTabWidget::tabCloseRequested, this, &Index_MainFrame::onTabCloseRequested);
    
    ElaNavigationBar *navBar = m_menuBar->navigationBar();
    if (navBar) {
        connect(navBar, &ElaNavigationBar::navigationNodeClicked, 
                [this, navBar](ElaNavigationType::NavigationNodeType, QString, bool) {
            auto mode = navBar->getDisplayMode();
            m_menuBar->setFixedWidth((mode == ElaNavigationType::Compact || mode == ElaNavigationType::Minimal) ? 60 : 260);
        });
        
        connect(navBar, &ElaNavigationBar::settingsButtonClicked, this, [this]() {
            Frm_Settings settingsDialog(this);
            settingsDialog.exec();
        });
        
        connect(navBar, &ElaNavigationBar::aboutButtonClicked, this, [this]() {
            Frm_About aboutDialog(this);
            aboutDialog.exec();
        });
    }
    
    // 默认打开首页
    onMenuItemClicked("首页", nullptr);
}

void Index_MainFrame::initStatusBar() {
    m_labelStatusInfo = new QLabel(this);
    m_labelStatusInfo->setMinimumWidth(this->width() / 2);
    statusBar()->addWidget(m_labelStatusInfo);
    
    // 使用500ms更新间隔，使显示更平滑
    m_timer->start(500);
    connect(m_timer, &QTimer::timeout, this, &Index_MainFrame::updateDateTime);
    updateDateTime();
}

void Index_MainFrame::updateDateTime() {
    QString dateTimeText = tr("庆安航空电子有限公司 | 测控部【时间】") +
                           QDate::currentDate().toString(tr("yyyy-MM-dd dddd ")) +
                           QTime::currentTime().toString("HH:mm:ss");
    m_labelStatusInfo->setText(dateTimeText);
}

void Index_MainFrame::updateTheme() {
    bool isDark = eTheme->isDarkMode();
    
    qDebug() << "更新主题:" << (isDark ? "深色" : "浅色");
    
    // 更新状态栏
    statusBar()->setStyleSheet(QString(
        "QStatusBar { background: %1; border-top: 1px solid %2; color: %3; padding: 4px 12px; }"
        "QStatusBar::item { border: none; }"
    ).arg(isDark ? "#252525" : "#F5F5F5")
     .arg(isDark ? "#3A3A3A" : "#E0E0E0")
     .arg(isDark ? "#B0B0B0" : "#606060"));
     
    m_labelStatusInfo->setStyleSheet(QString("color: %1; background: transparent;")
        .arg(isDark ? "#B0B0B0" : "#606060"));
        
    m_centralWidget->setStyleSheet(QString("#CentralWidget { background: %1; }")
        .arg(isDark ? "#1A1A1A" : "#FFFFFF"));
    
    // 只更新当前可见的标签页和首页
    for (int i = 0; i < m_tabWidget->count(); ++i) {
        QWidget *page = m_tabWidget->widget(i);
        if (page && (i == m_tabWidget->currentIndex() || i == 0)) {
            updatePageTheme(page, isDark);
        }
    }
}

void Index_MainFrame::updatePageTheme(QWidget *page, bool isDark) {
    if (!page) return;
    
    page->setStyleSheet(QString("background: %1;").arg(isDark ? "#1A1A1A" : "#FFFFFF"));
    
    // 更新标签
    for (QLabel *label : page->findChildren<QLabel*>()) {
        if (label->objectName() == "TitleLabel") {
            label->setStyleSheet(QString("font-size: 24pt; font-weight: bold; color: %1; background: transparent;")
                .arg(isDark ? "#FFFFFF" : "#1A1A1A"));
        }
        else if (label->objectName() == "InfoLabel") {
            label->setStyleSheet(QString("color: %1; font-size: 11pt; background: transparent;")
                .arg(isDark ? "#A0A0A0" : "#606060"));
        }
    }
    
    // 更新分隔线
    for (QFrame *line : page->findChildren<QFrame*>()) {
        if (line->objectName() == "SepLine") {
            line->setStyleSheet(QString("background: %1;")
                .arg(isDark ? "#3A3A3A" : "#E0E0E0"));
        }
    }
    
    // 更新卡片
    for (QWidget *card : page->findChildren<QWidget*>("InfoCard")) {
        card->setStyleSheet(QString("background: %1; border: 1px solid %2; border-radius: 12px;")
            .arg(isDark ? "#252525" : "#F5F5F5")
            .arg(isDark ? "#3A3A3A" : "#E0E0E0"));
    }
}

QWidget* Index_MainFrame::getOrCreatePage(const QString &menuText) {
    // 检查menuText是否为空
    if (menuText.isEmpty()) {
        qWarning() << "菜单文本为空";
        return nullptr;
    }
    
    // 检查缓存
    if (m_pageMap.contains(menuText)) {
        qDebug() << "从缓存获取页面:" << menuText;
        return m_pageMap[menuText];
    }
    
    qDebug() << "创建新页面:" << menuText;
    
    QWidget *page = nullptr;
    
    try {
        if (menuText == "首页") {
            Frm_IndexPage* indexPage = new Frm_IndexPage(this);
            connect(indexPage, &Frm_IndexPage::navigateToPage, this, [this](const QString& pageName) {
                onMenuItemClicked(pageName, nullptr);
            });
            page = indexPage;
        } 
        else if (menuText == "项目清单") {
            page = new Frm_ProjectManagement(this);
        }
        else if (menuText == "问题清单") {
            page = new Frm_Malfunction(this);
        }
        else if (menuText == "机柜") {
            Frm_Cabinet* cabinetPage = new Frm_Cabinet(this);
            QSqlDatabase db = App_DBBase::getDatabase("Cabinet");
            if (db.isValid() && db.isOpen()) {
                cabinetPage->setDatabase(db);
                page = cabinetPage;
            } else {
                qWarning() << "数据库连接无效";
                delete cabinetPage;
                ElaMessageBar::error(ElaMessageBarType::Top, 
                                   "数据库错误",
                                   "数据库连接失败，请检查配置", 
                                   3000, this);
                return nullptr;
            }
        }
        else if (menuText == "数据查询" || menuText == "数据库全查询") {
            page = new Frm_DBPage(this);
        }
        else {
            page = createPlaceholderPage(menuText);
        }
        
        if (page) { 
            m_pageMap.insert(menuText, page); 
            m_pageReverseMap.insert(page, menuText);
            qDebug() << "页面创建成功:" << menuText;
        }
    }
    catch (const std::exception& e) {
        qCritical() << "创建页面失败:" << menuText << "错误:" << e.what();
        ElaMessageBar::error(ElaMessageBarType::Top,
                           "页面创建错误", 
                           QString("创建页面失败: %1").arg(e.what()), 
                           3000, this);
        if (page) {
            delete page;
            page = nullptr;
        }
    }
    
    return page;
}

QWidget* Index_MainFrame::createPlaceholderPage(const QString &menuText) {
    bool isDark = eTheme->isDarkMode();
    QWidget *page = new QWidget(this);  // 添加parent
    page->setObjectName(menuText);
    page->setStyleSheet(QString("background: %1;").arg(isDark ? "#1A1A1A" : "#FFFFFF"));
    
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(32, 32, 32, 32);
    layout->setSpacing(16);
    
    QLabel *titleLabel = new QLabel(menuText, page);
    titleLabel->setObjectName("TitleLabel");
    titleLabel->setStyleSheet(QString("font-size: 24pt; font-weight: bold; color: %1; background: transparent;")
        .arg(isDark ? "#FFFFFF" : "#1A1A1A"));
    layout->addWidget(titleLabel);
    
    QFrame *line = new QFrame(page);
    line->setObjectName("SepLine");
    line->setFixedHeight(1);
    line->setStyleSheet(QString("background: %1;").arg(isDark ? "#3A3A3A" : "#E0E0E0"));
    layout->addWidget(line);
    layout->addSpacing(8);
    
    QWidget *card = new QWidget(page);
    card->setObjectName("InfoCard");
    card->setStyleSheet(QString("background: %1; border: 1px solid %2; border-radius: 12px;")
        .arg(isDark ? "#252525" : "#F5F5F5")
        .arg(isDark ? "#3A3A3A" : "#E0E0E0"));
    
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(24, 24, 24, 24);
    cardLayout->setSpacing(16);
    
    QLabel *iconLabel = new QLabel(card);
    iconLabel->setFixedSize(64, 64);
    QPixmap iconPm(64, 64);
    iconPm.fill(Qt::transparent);
    QPainter iconPainter(&iconPm);
    iconPainter.setRenderHint(QPainter::Antialiasing);
    iconPainter.setBrush(eTheme->primaryColor());
    iconPainter.setPen(Qt::NoPen);
    iconPainter.drawEllipse(4, 4, 56, 56);
    iconPainter.setPen(QPen(Qt::white, 4));
    QFont iconFont; 
    iconFont.setPointSize(28); 
    iconFont.setBold(true);
    iconPainter.setFont(iconFont);
    iconPainter.drawText(QRect(0, 0, 64, 64), Qt::AlignCenter, "i");
    iconLabel->setPixmap(iconPm);
    iconLabel->setStyleSheet("background: transparent;");
    cardLayout->addWidget(iconLabel, 0, Qt::AlignCenter);
    
    QLabel *infoLabel = new QLabel(
        QString("这是 [%1] 页面的内容区域\n\n"
                "请在 Index_MainFrame::getOrCreatePage() 方法中\n"
                "取消对应页面创建代码的注释，并确保已引入头文件。").arg(menuText),
        card);
    infoLabel->setObjectName("InfoLabel");
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setStyleSheet(QString("color: %1; font-size: 11pt; background: transparent; line-height: 1.6;")
        .arg(isDark ? "#A0A0A0" : "#606060"));
    cardLayout->addWidget(infoLabel);
    
    layout->addWidget(card);
    layout->addStretch();
    
    // Win7兼容：检查系统版本再决定是否添加阴影效果
#if defined(Q_OS_WIN)
    QOperatingSystemVersion current = QOperatingSystemVersion::current();
    if (current >= QOperatingSystemVersion::Windows8) {
#endif
        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(card);  // 指定parent
        shadow->setBlurRadius(25);
        shadow->setOffset(0, 6);
        shadow->setColor(QColor(0, 0, 0, isDark ? 100 : 40));
        card->setGraphicsEffect(shadow);
#if defined(Q_OS_WIN)
    }
#endif
    
    return page;
}

void Index_MainFrame::onMenuItemClicked(const QString &menuText, QWidget *page) {
    Q_UNUSED(page)
    
    // 检查menuText和tabWidget
    if (menuText.isEmpty()) {
        qWarning() << "菜单文本为空";
        return;
    }
    
    if (!m_tabWidget) {
        qCritical() << "TabWidget未初始化";
        return;
    }
    
    QWidget *targetPage = getOrCreatePage(menuText);
    if (!targetPage) {
        qWarning() << "无法创建页面:" << menuText;
        return;
    }
    
    int tabIndex = -1;
    for (int i = 0; i < m_tabWidget->count(); ++i) {
        if (m_tabWidget->widget(i) == targetPage) { 
            tabIndex = i; 
            break; 
        }
    }
    
    if (tabIndex == -1) {
        tabIndex = m_tabWidget->addTab(targetPage, menuText);
        if (menuText == "首页") {
            m_tabWidget->setTabClosable(tabIndex, false);
        }
        qDebug() << "添加新标签页:" << menuText << "索引:" << tabIndex;
    }
    
    m_tabWidget->setCurrentIndex(tabIndex);
}

void Index_MainFrame::onTabCloseRequested(int index) {
    QWidget *page = m_tabWidget->widget(index);
    if (!page) {
        qWarning() << "标签页控件为空，索引:" << index;
        return;
    }
    
    QString menuText = m_pageReverseMap.value(page);
    if (menuText == "首页") {
        qDebug() << "首页不能关闭";
        return;
    }
    
    qDebug() << "关闭标签页:" << menuText;
    
    m_tabWidget->removeTab(index);
    m_pageMap.remove(menuText);
    m_pageReverseMap.remove(page);
    page->deleteLater();
}

void Index_MainFrame::onThemeChanged(ElaThemeType::ThemeMode themeMode) {
    Q_UNUSED(themeMode)
    
    // 使用单次定时器避免频繁更新
    static QTimer *updateTimer = nullptr;
    if (!updateTimer) {
        updateTimer = new QTimer(this);
        updateTimer->setSingleShot(true);
        connect(updateTimer, &QTimer::timeout, this, &Index_MainFrame::updateTheme);
    }
    
    if (!updateTimer->isActive()) {
        updateTimer->start(100);  // 100ms后更新
    }
}
