#ifndef ELATABWIDGET_H
#define ELATABWIDGET_H

#include <QTabWidget>
#include <QTabBar>
#include <QProxyStyle>
#include <QList>

#include "ElaDef.h"
#include "ElaTheme.h"

class ElaTabBarStyle;
class ElaTabBar;

// ==================== ElaTabBarStyle ====================
// 直接搬运自ElaWidgetTools/DeveloperComponents/ElaTabBarStyle
class ElaTabBarStyle : public QProxyStyle
{
    Q_OBJECT
public:
    explicit ElaTabBarStyle(QStyle* style = nullptr);
    ~ElaTabBarStyle();
    
    void setTabSize(const QSize& size) { _pTabSize = size; }
    QSize getTabSize() const { return _pTabSize; }
    
    void drawPrimitive(PrimitiveElement pe, const QStyleOption* opt, QPainter* p, const QWidget* w) const override;
    void drawControl(ControlElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget) const override;
    QSize sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& size, const QWidget* widget) const override;
    QRect subElementRect(SubElement element, const QStyleOption* option, const QWidget* widget) const override;
    
private:
    QSize _pTabSize;
    ElaThemeType::ThemeMode _themeMode;
};

// ==================== ElaTabBar ====================
// 直接搬运自ElaWidgetTools/ElaTabBar
class ElaTabBar : public QTabBar
{
    Q_OBJECT
public:
    explicit ElaTabBar(QWidget* parent = nullptr);
    ~ElaTabBar();
    
    void setTabSize(const QSize& size);
    QSize getTabSize() const;
    
protected:
    void mouseMoveEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    
private:
    ElaTabBarStyle* _style;
};

// ==================== ElaTabWidget ====================
// 直接搬运自ElaWidgetTools/ElaTabWidget
class ELA_EXPORT ElaTabWidget : public QTabWidget
{
    Q_OBJECT
public:
    explicit ElaTabWidget(QWidget* parent = nullptr);
    ~ElaTabWidget();
    
    void setTabSize(const QSize& size);
    QSize getTabSize() const;
    
    // 设置单个Tab是否可关闭（隐藏/显示关闭按钮）
    void setTabClosable(int index, bool closable);
    
    ElaTabBar* elaTabBar() const { return _tabBar; }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void tabInserted(int index) override;
    
private Q_SLOTS:
    void onThemeChanged(ElaThemeType::ThemeMode themeMode);
    
private:
    ElaTabBar* _tabBar;
    QList<QWidget*> _allTabWidgetList;
};

#endif // ELATABWIDGET_H
