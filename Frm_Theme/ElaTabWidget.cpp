#include "ElaTabWidget.h"

#include <QDebug>
#include <QPainter>
#include <QPainterPath>
#include <QStyleOption>
#include <QMouseEvent>

// ==================== ElaTabBarStyle ====================
// 直接搬运自ElaWidgetTools/DeveloperComponents/ElaTabBarStyle.cpp
ElaTabBarStyle::ElaTabBarStyle(QStyle* style) : QProxyStyle(style)
{
    _pTabSize = QSize(220, 35);
    _themeMode = eTheme->getThemeMode();
    connect(eTheme, &ElaTheme::themeModeChanged, this, [=](ElaThemeType::ThemeMode themeMode) {
        _themeMode = themeMode;
    });
}

ElaTabBarStyle::~ElaTabBarStyle()
{
}

void ElaTabBarStyle::drawPrimitive(PrimitiveElement pe, const QStyleOption* opt, QPainter* p, const QWidget* w) const
{
    switch (pe)
    {
    case QStyle::PE_FrameTabBarBase:
    case QStyle::PE_IndicatorArrowLeft:
    case QStyle::PE_IndicatorArrowRight:
    case QStyle::PE_PanelButtonTool:
    case QStyle::PE_IndicatorTabTear:
        return;
    case QStyle::PE_IndicatorTabClose:
    {
        p->save();
        p->setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
        bool isDark = _themeMode == ElaThemeType::Dark;
        if (opt->state.testFlag(QStyle::State_MouseOver))
        {
            p->setPen(Qt::NoPen);
            p->setBrush(isDark ? QColor(255, 255, 255, 30) : QColor(0, 0, 0, 20));
            p->drawRoundedRect(opt->rect, 2, 2);
        }
        // 绘制X图标
        QColor textColor = isDark ? QColor("#D0D0D0") : QColor("#606060");
        if (opt->state.testFlag(QStyle::State_MouseOver))
        {
            textColor = isDark ? QColor("#FFFFFF") : QColor("#000000");
        }
        p->setPen(QPen(textColor, 1.5, Qt::SolidLine, Qt::RoundCap));
        int cx = opt->rect.center().x();
        int cy = opt->rect.center().y();
        int s = 4;
        p->drawLine(cx - s, cy - s, cx + s, cy + s);
        p->drawLine(cx + s, cy - s, cx - s, cy + s);
        p->restore();
        return;
    }
    default:
        break;
    }
    QProxyStyle::drawPrimitive(pe, opt, p, w);
}

void ElaTabBarStyle::drawControl(ControlElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget) const
{
    int margin = 9;
    int topRadius = 7;
    bool isDark = _themeMode == ElaThemeType::Dark;
    
    switch (element)
    {
    case QStyle::CE_TabBarTab:
    {
        if (const QStyleOptionTab* topt = qstyleoption_cast<const QStyleOptionTab*>(option))
        {
            drawControl(CE_TabBarTabShape, topt, painter, widget);
            drawControl(CE_TabBarTabLabel, topt, painter, widget);
            return;
        }
        break;
    }
    case QStyle::CE_TabBarTabShape:
    {
        if (const QStyleOptionTab* topt = qstyleoption_cast<const QStyleOptionTab*>(option))
        {
            QRect tabRect = topt->rect;
            painter->save();
            painter->setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
            painter->setPen(Qt::NoPen);
            if (topt->state.testFlag(QStyle::State_Selected))
            {
                // 选中背景绘制
                tabRect.setLeft(tabRect.left() - margin);
                tabRect.setRight(tabRect.right() + margin + 1);
                QColor bgColor = topt->state.testFlag(QStyle::State_Sunken) 
                    ? (isDark ? QColor(60, 60, 60) : QColor(220, 220, 220))
                    : (isDark ? QColor(0x1A, 0x1A, 0x1A) : QColor(0xFF, 0xFF, 0xFF));
                painter->setBrush(bgColor);
                QPainterPath path;
                path.moveTo(tabRect.x(), tabRect.bottom() + 1);
                path.arcTo(QRectF(tabRect.x() - margin, tabRect.bottom() - margin * 2 + 1, margin * 2, margin * 2), -90, 90);
                path.lineTo(tabRect.x() + margin, tabRect.y() + topRadius);
                path.arcTo(QRectF(tabRect.x() + margin, tabRect.y(), topRadius * 2, topRadius * 2), 180, -90);
                path.lineTo(tabRect.right() - margin - topRadius, tabRect.y());
                path.arcTo(QRectF(tabRect.right() - margin - 2 * topRadius, tabRect.y(), topRadius * 2, topRadius * 2), 90, -90);
                path.lineTo(tabRect.right() - margin, tabRect.bottom() - margin);
                path.arcTo(QRectF(tabRect.right() - margin, tabRect.bottom() - 2 * margin + 1, margin * 2, margin * 2), -180, 90);
                path.lineTo(tabRect.right(), tabRect.bottom() + 10);
                path.lineTo(tabRect.x(), tabRect.bottom() + 10);
                path.closeSubpath();
                painter->drawPath(path);
                // 选中指示器
                painter->setPen(Qt::NoPen);
                painter->setBrush(eTheme->primaryColor());
                painter->drawRoundedRect(QRectF(tabRect.left() + margin + 7, tabRect.y() + 7, 3, tabRect.height() - 14), 2, 2);
            }
            else
            {
                if (topt->state.testFlag(QStyle::State_MouseOver))
                {
                    painter->setBrush(isDark ? QColor(255, 255, 255, 15) : QColor(0, 0, 0, 10));
                }
                else
                {
                    painter->setBrush(Qt::transparent);
                }
                tabRect.setHeight(tabRect.height() + 10);
                painter->drawRoundedRect(tabRect, 0, 0);
                tabRect.setHeight(tabRect.height() - 10);
            }
            painter->restore();
            return;
        }
        break;
    }
    case QStyle::CE_TabBarTabLabel:
    {
        if (const QStyleOptionTab* topt = qstyleoption_cast<const QStyleOptionTab*>(option))
        {
            QRect textRect = subElementRect(QStyle::SE_TabBarTabText, topt, widget);
            textRect.setLeft(textRect.left() + 10);
            painter->save();
            painter->setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
            // 图标绘制
            QIcon icon = topt->icon;
            if (!icon.isNull())
            {
                QRectF iconRect(topt->rect.x() + 15, textRect.center().y() - (qreal)topt->iconSize.height() / 2 + 1, topt->iconSize.width(), topt->iconSize.height());
                QPixmap iconPix = icon.pixmap(topt->iconSize,
                                              (topt->state & State_Enabled) ? QIcon::Normal : QIcon::Disabled,
                                              (topt->state & State_Selected) ? QIcon::On : QIcon::Off);
                painter->drawPixmap(iconRect.x(), iconRect.y(), iconPix);
            }
            // 文字绘制
            painter->setPen(isDark ? QColor("#E0E0E0") : QColor("#1A1A1A"));
            QString text = painter->fontMetrics().elidedText(topt->text, Qt::ElideRight, textRect.width());
            painter->drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter | Qt::TextDontClip, text);
            painter->restore();
            return;
        }
        break;
    }
    default:
        break;
    }
    QProxyStyle::drawControl(element, option, painter, widget);
}

QSize ElaTabBarStyle::sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& size, const QWidget* widget) const
{
    switch (type)
    {
    case CT_TabBarTab:
        return _pTabSize;
    default:
        break;
    }
    return QProxyStyle::sizeFromContents(type, option, size, widget);
}

QRect ElaTabBarStyle::subElementRect(SubElement element, const QStyleOption* option, const QWidget* widget) const
{
    switch (element)
    {
    case QStyle::SE_TabBarScrollLeftButton:
    case QStyle::SE_TabBarScrollRightButton:
    case QStyle::SE_TabBarTearIndicatorLeft:
    case QStyle::SE_TabBarTearIndicatorRight:
        return QRect();
    default:
        break;
    }
    return QProxyStyle::subElementRect(element, option, widget);
}

// ==================== ElaTabBar ====================
// 直接搬运自ElaWidgetTools/ElaTabBar.cpp（简化版）
ElaTabBar::ElaTabBar(QWidget* parent) : QTabBar(parent)
{
    setObjectName("ElaTabBar");
    setMouseTracking(true);
    setStyleSheet("#ElaTabBar{background-color:transparent;}");
    setTabsClosable(true);
    setMovable(true);
    setExpanding(false);
    setElideMode(Qt::ElideRight);
    _style = new ElaTabBarStyle(style());
    setStyle(_style);
}

ElaTabBar::~ElaTabBar()
{
    delete _style;
}

void ElaTabBar::setTabSize(const QSize& size)
{
    _style->setTabSize(size);
    update();
}

QSize ElaTabBar::getTabSize() const
{
    return _style->getTabSize();
}

void ElaTabBar::mouseMoveEvent(QMouseEvent* event)
{
    QTabBar::mouseMoveEvent(event);
}

void ElaTabBar::wheelEvent(QWheelEvent* event)
{
    QTabBar::wheelEvent(event);
    event->accept();
}

// ==================== ElaTabWidget ====================
// 直接搬运自ElaWidgetTools/ElaTabWidget.cpp（简化版）
ElaTabWidget::ElaTabWidget(QWidget* parent) : QTabWidget(parent)
{
    setObjectName("ElaTabWidget");
    _tabBar = new ElaTabBar(this);
    setTabBar(_tabBar);
    setDocumentMode(true);
    
    // QTabWidget会自动将QTabBar的tabCloseRequested信号转发为自己的tabCloseRequested信号
    // 不需要手动连接
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaTabWidget::onThemeChanged);
}

ElaTabWidget::~ElaTabWidget()
{
}

void ElaTabWidget::setTabSize(const QSize& size)
{
    _tabBar->setTabSize(size);
}

QSize ElaTabWidget::getTabSize() const
{
    return _tabBar->getTabSize();
}

void ElaTabWidget::setTabClosable(int index, bool closable)
{
    if (index < 0 || index >= count()) return;
    
    if (closable) {
        // 恢复关闭按钮（重新添加tab时会自动创建）
        // 这里不需要做什么，因为默认就是可关闭的
    } else {
        // 隐藏关闭按钮 - 参考原始项目的方式
        _tabBar->setTabButton(index, QTabBar::RightSide, nullptr);
        _tabBar->setTabButton(index, QTabBar::LeftSide, nullptr);
    }
}

void ElaTabWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    bool isDark = eTheme->isDarkMode();
    
    // 绘制TabBar背景
    QRect tabBarRect(0, 0, width(), _tabBar->height());
    painter.setPen(Qt::NoPen);
    painter.setBrush(isDark ? QColor(0x25, 0x25, 0x25) : QColor(0xF5, 0xF5, 0xF5));
    painter.drawRect(tabBarRect);
    
    // 底部边框
    painter.setPen(eTheme->borderColor());
    painter.drawLine(0, _tabBar->height() - 1, width(), _tabBar->height() - 1);
}

void ElaTabWidget::tabInserted(int index)
{
    QWidget* tabWidget = widget(index);
    if (tabWidget && !_allTabWidgetList.contains(tabWidget))
    {
        _allTabWidgetList.append(tabWidget);
    }
    QTabWidget::tabInserted(index);
}

void ElaTabWidget::onThemeChanged(ElaThemeType::ThemeMode themeMode)
{
    Q_UNUSED(themeMode)
    bool isDark = eTheme->isDarkMode();
    setStyleSheet(QString(
        "QTabWidget::pane { background: %1; border: none; }"
        "QTabWidget::tab-bar { left: 0px; }"
    ).arg(isDark ? "#1A1A1A" : "#FFFFFF"));
    _tabBar->update();
}
