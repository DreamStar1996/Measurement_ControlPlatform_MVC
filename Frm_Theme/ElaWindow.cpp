#include "ElaWindow.h"
#include "ElaNavigationBar.h"
#include "ElaIcon.h"

#include <QPainter>
#include <QScreen>
#include <QApplication>
#include <QCloseEvent>

#ifdef Q_OS_WIN
#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "user32.lib")
#endif

// ==================== ElaAppBar Implementation ====================
ElaAppBar::ElaAppBar(QWidget* parent)
    : QWidget(parent)
    , m_buttonFlags(ElaAppBarType::MinimizeButtonHint | ElaAppBarType::MaximizeButtonHint | ElaAppBarType::CloseButtonHint)
    , m_isFixedSize(false)
    , m_isDefaultClosed(true)
    , m_isPressed(false)
{
    setFixedHeight(35);
    setupUI();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaAppBar::onThemeChanged);
    onThemeChanged(eTheme->getThemeMode());
}

ElaAppBar::~ElaAppBar()
{
}

void ElaAppBar::setupUI()
{
    m_mainLayout = new QHBoxLayout(this);
    m_mainLayout->setContentsMargins(5, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    // 图标按钮
    m_iconBtn = new QPushButton(this);
    m_iconBtn->setFixedSize(30, 30);
    m_iconBtn->setFlat(true);
    m_iconBtn->setCursor(Qt::ArrowCursor);
    m_iconBtn->setVisible(false);
    
    // 返回按钮
    m_routeBackBtn = new QPushButton(this);
    m_routeBackBtn->setFixedSize(35, 30);
    m_routeBackBtn->setFlat(true);
    m_routeBackBtn->setText(QChar(ElaIconType::ArrowLeft));
    m_routeBackBtn->setFont(ElaIcon::getIconFont(14));
    m_routeBackBtn->setCursor(Qt::PointingHandCursor);
    m_routeBackBtn->setEnabled(false);
    connect(m_routeBackBtn, &QPushButton::clicked, this, &ElaAppBar::routeBackButtonClicked);
    
    // 标题
    m_titleLabel = new QLabel(this);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    
    // 自定义区域
    m_customWidget = new QWidget(this);
    m_customWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    
    // 窗口按钮
    m_minBtn = new QPushButton(this);
    m_minBtn->setFixedSize(45, 30);
    m_minBtn->setFlat(true);
    m_minBtn->setText(QChar(ElaIconType::WindowMinimize));
    m_minBtn->setFont(ElaIcon::getIconFont(12));
    m_minBtn->setCursor(Qt::PointingHandCursor);
    connect(m_minBtn, &QPushButton::clicked, this, &ElaAppBar::onMinimizeClicked);
    
    m_maxBtn = new QPushButton(this);
    m_maxBtn->setFixedSize(45, 30);
    m_maxBtn->setFlat(true);
    m_maxBtn->setText(QChar(ElaIconType::WindowMaximize));
    m_maxBtn->setFont(ElaIcon::getIconFont(12));
    m_maxBtn->setCursor(Qt::PointingHandCursor);
    connect(m_maxBtn, &QPushButton::clicked, this, &ElaAppBar::onMaximizeClicked);
    
    m_closeBtn = new QPushButton(this);
    m_closeBtn->setFixedSize(45, 30);
    m_closeBtn->setFlat(true);
    m_closeBtn->setText(QChar(ElaIconType::Xmark));
    m_closeBtn->setFont(ElaIcon::getIconFont(12));
    m_closeBtn->setCursor(Qt::PointingHandCursor);
    m_closeBtn->setObjectName("CloseButton");
    connect(m_closeBtn, &QPushButton::clicked, this, &ElaAppBar::onCloseClicked);
    
    m_mainLayout->addWidget(m_iconBtn);
    m_mainLayout->addWidget(m_routeBackBtn);
    m_mainLayout->addWidget(m_titleLabel);
    m_mainLayout->addWidget(m_customWidget, 1);
    m_mainLayout->addWidget(m_minBtn);
    m_mainLayout->addWidget(m_maxBtn);
    m_mainLayout->addWidget(m_closeBtn);
}

void ElaAppBar::setWindowTitle(const QString& title)
{
    m_titleLabel->setText(title);
    emit windowTitleChanged(title);
}

QString ElaAppBar::windowTitle() const
{
    return m_titleLabel->text();
}

void ElaAppBar::setWindowIcon(const QIcon& icon)
{
    m_iconBtn->setIcon(icon);
    m_iconBtn->setIconSize(QSize(20, 20));
}

void ElaAppBar::setWindowIconVisible(bool visible)
{
    m_iconBtn->setVisible(visible);
}

void ElaAppBar::setMinimizeButtonVisible(bool visible)
{
    m_minBtn->setVisible(visible);
}

void ElaAppBar::setMaximizeButtonVisible(bool visible)
{
    m_maxBtn->setVisible(visible);
}

void ElaAppBar::setCloseButtonVisible(bool visible)
{
    m_closeBtn->setVisible(visible);
}

void ElaAppBar::setWindowButtonFlags(ElaAppBarType::ButtonFlags flags)
{
    m_buttonFlags = flags;
    m_minBtn->setVisible(flags & ElaAppBarType::MinimizeButtonHint);
    m_maxBtn->setVisible(flags & ElaAppBarType::MaximizeButtonHint);
    m_closeBtn->setVisible(flags & ElaAppBarType::CloseButtonHint);
}

ElaAppBarType::ButtonFlags ElaAppBar::windowButtonFlags() const
{
    return m_buttonFlags;
}

void ElaAppBar::setIsFixedSize(bool isFixed)
{
    m_isFixedSize = isFixed;
    m_maxBtn->setEnabled(!isFixed);
}

bool ElaAppBar::getIsFixedSize() const
{
    return m_isFixedSize;
}

void ElaAppBar::setIsDefaultClosed(bool isDefault)
{
    m_isDefaultClosed = isDefault;
}

bool ElaAppBar::getIsDefaultClosed() const
{
    return m_isDefaultClosed;
}

void ElaAppBar::setRouteBackButtonEnable(bool enable)
{
    m_routeBackBtn->setEnabled(enable);
}

void ElaAppBar::onThemeChanged(ElaThemeType::ThemeMode mode)
{
    bool isDark = (mode == ElaThemeType::Dark);
    QString textColor = isDark ? "#FFFFFF" : "#000000";
    QString hoverBg = isDark ? "#3D3D3D" : "#E5E5E5";
    QString closeBg = "#E81123";
    
    QString btnStyle = QString(
        "QPushButton { background: transparent; color: %1; border: none; }"
        "QPushButton:hover { background: %2; }"
        "QPushButton:disabled { color: #808080; }"
    ).arg(textColor, hoverBg);
    
    QString closeStyle = QString(
        "QPushButton#CloseButton { background: transparent; color: %1; border: none; }"
        "QPushButton#CloseButton:hover { background: %2; color: white; }"
    ).arg(textColor, closeBg);
    
    m_minBtn->setStyleSheet(btnStyle);
    m_maxBtn->setStyleSheet(btnStyle);
    m_closeBtn->setStyleSheet(closeStyle);
    m_routeBackBtn->setStyleSheet(btnStyle);
    m_titleLabel->setStyleSheet(QString("color: %1;").arg(textColor));
    
    update();
}

void ElaAppBar::onMinimizeClicked()
{
    if (window()) {
        window()->showMinimized();
    }
}

void ElaAppBar::onMaximizeClicked()
{
    if (window() && !m_isFixedSize) {
        if (window()->isMaximized()) {
            window()->showNormal();
        } else {
            window()->showMaximized();
        }
        updateMaximizeIcon();
    }
}

void ElaAppBar::onCloseClicked()
{
    emit closeButtonClicked();
    if (m_isDefaultClosed && window()) {
        window()->close();
    }
}

void ElaAppBar::updateMaximizeIcon()
{
    if (window()) {
        if (window()->isMaximized()) {
            m_maxBtn->setText(QChar(ElaIconType::WindowRestore));
        } else {
            m_maxBtn->setText(QChar(ElaIconType::WindowMaximize));
        }
    }
}

void ElaAppBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    painter.fillRect(rect(), eTheme->backgroundColor());
}

void ElaAppBar::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        m_isPressed = true;
        m_pressPos = event->globalPos() - window()->frameGeometry().topLeft();
    }
    QWidget::mousePressEvent(event);
}

void ElaAppBar::mouseReleaseEvent(QMouseEvent* event)
{
    m_isPressed = false;
    QWidget::mouseReleaseEvent(event);
}

void ElaAppBar::mouseMoveEvent(QMouseEvent* event)
{
    if (m_isPressed && !m_isFixedSize) {
        if (window()->isMaximized()) {
            window()->showNormal();
            // 调整位置使鼠标在标题栏中心
            m_pressPos = QPoint(window()->width() / 2, height() / 2);
        }
        window()->move(event->globalPos() - m_pressPos);
    }
    QWidget::mouseMoveEvent(event);
}

void ElaAppBar::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && !m_isFixedSize) {
        onMaximizeClicked();
    }
    QWidget::mouseDoubleClickEvent(event);
}

// ==================== ElaWindow Implementation ====================
ElaWindow::ElaWindow(QWidget* parent)
    : QWidget(parent)
    , m_isNavigationBarEnable(true)
    , m_currentHistoryIndex(-1)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setAttribute(Qt::WA_TranslucentBackground, false);
    resize(1200, 740);
    
    setupUI();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaWindow::onThemeChanged);
    onThemeChanged(eTheme->getThemeMode());
    
#ifdef Q_OS_WIN
    // 启用DWM阴影
    HWND hwnd = (HWND)winId();
    DWMNCRENDERINGPOLICY policy = DWMNCRP_ENABLED;
    DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
    MARGINS margins = {1, 1, 1, 1};
    DwmExtendFrameIntoClientArea(hwnd, &margins);
#endif
}

ElaWindow::~ElaWindow()
{
}

void ElaWindow::setupUI()
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    // AppBar
    m_appBar = new ElaAppBar(this);
    connect(m_appBar, &ElaAppBar::closeButtonClicked, this, &ElaWindow::closeButtonClicked);
    connect(m_appBar, &ElaAppBar::routeBackButtonClicked, this, &ElaWindow::onRouteBackButtonClicked);
    
    // 内容区域
    QWidget* contentWidget = new QWidget(this);
    m_contentLayout = new QHBoxLayout(contentWidget);
    m_contentLayout->setContentsMargins(0, 0, 0, 0);
    m_contentLayout->setSpacing(0);
    
    // 导航栏
    m_navigationBar = new ElaNavigationBar(this);
    m_navigationBar->setFixedWidth(300);
    connect(m_navigationBar, &ElaNavigationBar::navigationNodeClicked, 
            this, &ElaWindow::onNavigationNodeClicked);
    connect(m_navigationBar, &ElaNavigationBar::userInfoCardClicked,
            this, &ElaWindow::userInfoCardClicked);
    
    // 堆叠窗口
    m_stackedWidget = new QStackedWidget(this);
    
    m_contentLayout->addWidget(m_navigationBar);
    m_contentLayout->addWidget(m_stackedWidget, 1);
    
    m_mainLayout->addWidget(m_appBar);
    m_mainLayout->addWidget(contentWidget, 1);
    
    m_centralWidget = nullptr;
}

void ElaWindow::setWindowTitle(const QString& title)
{
    m_appBar->setWindowTitle(title);
    QWidget::setWindowTitle(title);
}

QString ElaWindow::windowTitle() const
{
    return m_appBar->windowTitle();
}

void ElaWindow::setWindowIcon(const QIcon& icon)
{
    m_appBar->setWindowIcon(icon);
    m_appBar->setWindowIconVisible(true);
    QWidget::setWindowIcon(icon);
}

void ElaWindow::setCentralWidget(QWidget* widget)
{
    if (m_centralWidget) {
        m_stackedWidget->removeWidget(m_centralWidget);
    }
    m_centralWidget = widget;
    if (widget) {
        m_stackedWidget->addWidget(widget);
        m_stackedWidget->setCurrentWidget(widget);
    }
}

QWidget* ElaWindow::centralWidget() const
{
    return m_centralWidget;
}

void ElaWindow::setNavigationBarVisible(bool visible)
{
    m_navigationBar->setVisible(visible);
}

void ElaWindow::setNavigationBarWidth(int width)
{
    m_navigationBar->setNavigationBarWidth(width);
}

void ElaWindow::setIsNavigationBarEnable(bool enable)
{
    m_isNavigationBarEnable = enable;
    m_navigationBar->setVisible(enable);
}

bool ElaWindow::getIsNavigationBarEnable() const
{
    return m_isNavigationBarEnable;
}

void ElaWindow::setUserInfoCardVisible(bool visible)
{
    m_navigationBar->setUserInfoCardVisible(visible);
}

void ElaWindow::setUserInfoCardPixmap(QPixmap pix)
{
    m_navigationBar->setUserInfoCardPixmap(pix);
}

void ElaWindow::setUserInfoCardTitle(QString title)
{
    m_navigationBar->setUserInfoCardTitle(title);
}

void ElaWindow::setUserInfoCardSubTitle(QString subTitle)
{
    m_navigationBar->setUserInfoCardSubTitle(subTitle);
}

void ElaWindow::setWindowButtonFlags(ElaAppBarType::ButtonFlags flags)
{
    m_appBar->setWindowButtonFlags(flags);
}

void ElaWindow::setIsDefaultClosed(bool isDefault)
{
    m_appBar->setIsDefaultClosed(isDefault);
}

void ElaWindow::setIsFixedSize(bool isFixed)
{
    m_appBar->setIsFixedSize(isFixed);
}

void ElaWindow::moveToCenter()
{
    QScreen* screen = QApplication::primaryScreen();
    if (screen) {
        QRect screenRect = screen->availableGeometry();
        move((screenRect.width() - width()) / 2, 
             (screenRect.height() - height()) / 2);
    }
}

void ElaWindow::navigation(const QString& pageKey)
{
    m_navigationBar->navigation(pageKey);
}

void ElaWindow::addPage(const QString& title, QWidget* page, ElaIconType::IconName icon)
{
    m_navigationBar->addPageNode(title, page, icon);
    m_stackedWidget->addWidget(page);
}

void ElaWindow::addPage(const QString& title, QWidget* page, const QString& parentKey, ElaIconType::IconName icon)
{
    m_navigationBar->addPageNode(title, page, parentKey, icon);
    m_stackedWidget->addWidget(page);
}

void ElaWindow::addExpanderNode(const QString& title, QString& key, ElaIconType::IconName icon)
{
    m_navigationBar->addExpanderNode(title, key, icon);
}

void ElaWindow::addFooterNode(const QString& title, QWidget* page, QString& key, ElaIconType::IconName icon)
{
    m_navigationBar->addFooterNode(title, page, key, 0, icon);
    if (page) {
        m_stackedWidget->addWidget(page);
    }
}

void ElaWindow::onThemeChanged(ElaThemeType::ThemeMode mode)
{
    applyTheme();
}

void ElaWindow::applyTheme()
{
    update();
}

void ElaWindow::onNavigationNodeClicked(ElaNavigationType::NavigationNodeType type, QString key, bool isRouteBack)
{
    QWidget* page = m_navigationBar->getPageByKey(key);
    if (page && m_stackedWidget->indexOf(page) >= 0) {
        m_stackedWidget->setCurrentWidget(page);
        
        // 更新历史记录
        if (!isRouteBack) {
            // 清除当前位置之后的历史
            while (m_navigationHistory.size() > m_currentHistoryIndex + 1) {
                m_navigationHistory.removeLast();
            }
            m_navigationHistory.append(key);
            m_currentHistoryIndex = m_navigationHistory.size() - 1;
        }
        
        // 更新返回按钮状态
        m_appBar->setRouteBackButtonEnable(m_currentHistoryIndex > 0);
    }
    
    emit navigationNodeClicked(type, key);
}

void ElaWindow::onRouteBackButtonClicked()
{
    if (m_currentHistoryIndex > 0) {
        m_currentHistoryIndex--;
        QString key = m_navigationHistory.at(m_currentHistoryIndex);
        m_navigationBar->navigation(key, false, true);
    }
}

void ElaWindow::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    painter.fillRect(rect(), eTheme->backgroundColor());
}

void ElaWindow::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
}

void ElaWindow::closeEvent(QCloseEvent* event)
{
    QWidget::closeEvent(event);
}

bool ElaWindow::nativeEvent(const QByteArray& eventType, void* message, long* result)
{
#ifdef Q_OS_WIN
    if (eventType == "windows_generic_MSG") {
        MSG* msg = static_cast<MSG*>(message);
        if (msg->message == WM_NCHITTEST) {
            // 处理窗口边框拖拽调整大小
            if (!m_appBar->getIsFixedSize()) {
                RECT winRect;
                GetWindowRect(msg->hwnd, &winRect);
                
                int x = GET_X_LPARAM(msg->lParam) - winRect.left;
                int y = GET_Y_LPARAM(msg->lParam) - winRect.top;
                int w = winRect.right - winRect.left;
                int h = winRect.bottom - winRect.top;
                
                const int borderWidth = 5;
                
                if (x < borderWidth && y < borderWidth) {
                    *result = HTTOPLEFT;
                    return true;
                }
                if (x > w - borderWidth && y < borderWidth) {
                    *result = HTTOPRIGHT;
                    return true;
                }
                if (x < borderWidth && y > h - borderWidth) {
                    *result = HTBOTTOMLEFT;
                    return true;
                }
                if (x > w - borderWidth && y > h - borderWidth) {
                    *result = HTBOTTOMRIGHT;
                    return true;
                }
                if (x < borderWidth) {
                    *result = HTLEFT;
                    return true;
                }
                if (x > w - borderWidth) {
                    *result = HTRIGHT;
                    return true;
                }
                if (y < borderWidth) {
                    *result = HTTOP;
                    return true;
                }
                if (y > h - borderWidth) {
                    *result = HTBOTTOM;
                    return true;
                }
            }
        }
    }
#endif
    return QWidget::nativeEvent(eventType, message, result);
}
