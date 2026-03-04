#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file StatCardView.cpp
 * @brief 统计卡片视图实现
 */

#include "StatCardView.h"
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>

/**
 * @brief 构造函数
 */
StatCardView::StatCardView(QWidget *parent)
    : QFrame(parent)
    , m_titleLabel(nullptr)
    , m_valueLabel(nullptr)
    , m_subLabel(nullptr)
    , m_accentColor(QColor("#3b82f6"))
    , m_isDark(false)
{
    setupUI();
}

/**
 * @brief 初始化UI布局
 * 
 * 布局结构：
 * ┌─────────────────────────┐
 * │  标题 (小字、灰色)       │
 * │  数值 (大字、强调色)     │
 * │  副标题 (小字、灰色)     │
 * └─────────────────────────┘
 */
void StatCardView::setupUI()
{
    // 设置卡片基本属性 - 加长卡片
    setFixedSize(225, 138);  // 尺寸 220x130 -> 225x138
    setCursor(Qt::PointingHandCursor);
    
    // 创建布局
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(26, 20, 26, 20);  // 增加内边距
    layout->setSpacing(10);  // 增加间距 8->10
    
    // ==================== 标题标签 ====================
    m_titleLabel = new QLabel(this);
    m_titleLabel->setStyleSheet("font-size: 16px; color: #9CA3AF;");
    layout->addWidget(m_titleLabel);
    
    // ==================== 数值标签 ====================
    m_valueLabel = new QLabel(this);
    m_valueLabel->setStyleSheet("font-size: 28px; font-weight: bold;");
    layout->addWidget(m_valueLabel);
    
    // ==================== 副标题标签 ====================
    m_subLabel = new QLabel(this);
    m_subLabel->setStyleSheet("font-size: 15px; color: #6B7280;");
    layout->addWidget(m_subLabel);
    
    layout->addStretch();
    
    // ==================== 阴影效果 ====================
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 25));
    setGraphicsEffect(shadow);
}

/**
 * @brief 设置标题
 */
void StatCardView::setTitle(const QString &title)
{
    m_title = title;
    if (m_titleLabel) {
        m_titleLabel->setText(title);
    }
}

/**
 * @brief 设置数值
 */
void StatCardView::setValue(const QString &value)
{
    m_value = value;
    if (m_valueLabel) {
        m_valueLabel->setText(value);
    }
}

/**
 * @brief 设置副标题
 */
void StatCardView::setSubText(const QString &text)
{
    m_subText = text;
    if (m_subLabel) {
        m_subLabel->setText(text);
    }
}

/**
 * @brief 设置强调色
 */
void StatCardView::setAccentColor(const QColor &color)
{
    m_accentColor = color;
    
    // 更新数值标签颜色
    if (m_valueLabel) {
        m_valueLabel->setStyleSheet(QString(
            "font-size: 28px; font-weight: bold; color: %1;"
        ).arg(color.name()));
    }
}

/**
 * @brief 更新主题样式
 * @param isDark 是否深色主题
 */
void StatCardView::updateTheme(bool isDark)
{
    m_isDark = isDark;
    
    // 卡片背景
    setStyleSheet(QString("QFrame { background: %1; border-radius: 12px; }")
        .arg(isDark ? "#2D2D2D" : "#FFFFFF"));
    
    // 标题颜色 - 16px (深色模式调亮)
    if (m_titleLabel) {
        m_titleLabel->setStyleSheet(QString("font-size: 16px; color: %1;")
            .arg(isDark ? "#D1D5DB" : "#374151"));
    }
    
    // 数值颜色（保持强调色）- 28px
    if (m_valueLabel) {
        m_valueLabel->setStyleSheet(QString(
            "font-size: 28px; font-weight: bold; color: %1;"
        ).arg(m_accentColor.name()));
    }
    
    // 副标题颜色 - 15px (深色模式调亮)
    if (m_subLabel) {
        m_subLabel->setStyleSheet(QString("font-size: 15px; color: %1;")
            .arg(isDark ? "#9CA3AF" : "#4b5563"));
    }
    
    // 阴影效果
    QGraphicsDropShadowEffect *shadow = qobject_cast<QGraphicsDropShadowEffect*>(graphicsEffect());
    if (shadow) {
        shadow->setColor(isDark ? QColor(0, 0, 0, 60) : QColor(0, 0, 0, 25));
    }
}

/**
 * @brief 鼠标点击事件
 */
void StatCardView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QFrame::mousePressEvent(event);
}
