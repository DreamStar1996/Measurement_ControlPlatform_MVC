#ifndef ELAWINDOW_H
#define ELAWINDOW_H

#include <QWidget>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QMouseEvent>
#include <QPropertyAnimation>
#include "ElaDef.h"
#include "ElaTheme.h"

class ElaNavigationBar;
class ElaAppBar;

// ==================== ElaAppBar ====================
class ELA_EXPORT ElaAppBar : public QWidget
{
    Q_OBJECT
public:
    explicit ElaAppBar(QWidget* parent = nullptr);
    ~ElaAppBar();
    
    void setWindowTitle(const QString& title);
    QString windowTitle() const;
    
    void setWindowIcon(const QIcon& icon);
    void setWindowIconVisible(bool visible);
    
    void setMinimizeButtonVisible(bool visible);
    void setMaximizeButtonVisible(bool visible);
    void setCloseButtonVisible(bool visible);
    
    void setWindowButtonFlags(ElaAppBarType::ButtonFlags flags);
    ElaAppBarType::ButtonFlags windowButtonFlags() const;
    
    void setIsFixedSize(bool isFixed);
    bool getIsFixedSize() const;
    
    void setIsDefaultClosed(bool isDefault);
    bool getIsDefaultClosed() const;
    
    void setRouteBackButtonEnable(bool enable);
    
    QPushButton* routeBackButton() const { return m_routeBackBtn; }
    
signals:
    void routeBackButtonClicked();
    void closeButtonClicked();
    void windowTitleChanged(const QString& title);
    void navigationButtonClicked();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    
private slots:
    void onThemeChanged(ElaThemeType::ThemeMode mode);
    void onMinimizeClicked();
    void onMaximizeClicked();
    void onCloseClicked();
    
private:
    void setupUI();
    void updateMaximizeIcon();
    
    QHBoxLayout* m_mainLayout;
    QPushButton* m_iconBtn;
    QPushButton* m_routeBackBtn;
    QLabel* m_titleLabel;
    QWidget* m_customWidget;
    QPushButton* m_minBtn;
    QPushButton* m_maxBtn;
    QPushButton* m_closeBtn;
    
    ElaAppBarType::ButtonFlags m_buttonFlags;
    bool m_isFixedSize;
    bool m_isDefaultClosed;
    bool m_isPressed;
    QPoint m_pressPos;
};

// ==================== ElaWindow ====================
class ELA_EXPORT ElaWindow : public QWidget
{
    Q_OBJECT
public:
    explicit ElaWindow(QWidget* parent = nullptr);
    ~ElaWindow();
    
    void setWindowTitle(const QString& title);
    QString windowTitle() const;
    
    void setWindowIcon(const QIcon& icon);
    
    void setCentralWidget(QWidget* widget);
    QWidget* centralWidget() const;
    
    ElaAppBar* appBar() const { return m_appBar; }
    ElaNavigationBar* navigationBar() const { return m_navigationBar; }
    QStackedWidget* stackedWidget() const { return m_stackedWidget; }
    
    void setNavigationBarVisible(bool visible);
    void setNavigationBarWidth(int width);
    
    void setIsNavigationBarEnable(bool enable);
    bool getIsNavigationBarEnable() const;
    
    void setUserInfoCardVisible(bool visible);
    void setUserInfoCardPixmap(QPixmap pix);
    void setUserInfoCardTitle(QString title);
    void setUserInfoCardSubTitle(QString subTitle);
    
    void setWindowButtonFlags(ElaAppBarType::ButtonFlags flags);
    void setIsDefaultClosed(bool isDefault);
    void setIsFixedSize(bool isFixed);
    
    void moveToCenter();
    
    // 导航相关方法
    void navigation(const QString& pageKey);
    void addPage(const QString& title, QWidget* page, ElaIconType::IconName icon = ElaIconType::None);
    void addPage(const QString& title, QWidget* page, const QString& parentKey, ElaIconType::IconName icon = ElaIconType::None);
    void addExpanderNode(const QString& title, QString& key, ElaIconType::IconName icon = ElaIconType::None);
    void addFooterNode(const QString& title, QWidget* page, QString& key, ElaIconType::IconName icon = ElaIconType::None);

signals:
    void closeButtonClicked();
    void navigationNodeClicked(ElaNavigationType::NavigationNodeType nodeType, QString nodeKey);
    void userInfoCardClicked();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
    bool nativeEvent(const QByteArray& eventType, void* message, long* result) override;
    
private slots:
    void onThemeChanged(ElaThemeType::ThemeMode mode);
    void onNavigationNodeClicked(ElaNavigationType::NavigationNodeType type, QString key, bool isRouteBack);
    void onRouteBackButtonClicked();
    
private:
    void setupUI();
    void applyTheme();
    
    ElaAppBar* m_appBar;
    ElaNavigationBar* m_navigationBar;
    QStackedWidget* m_stackedWidget;
    QWidget* m_centralWidget;
    QVBoxLayout* m_mainLayout;
    QHBoxLayout* m_contentLayout;
    
    bool m_isNavigationBarEnable;
    QStringList m_navigationHistory;
    int m_currentHistoryIndex;
};

#endif // ELAWINDOW_H
