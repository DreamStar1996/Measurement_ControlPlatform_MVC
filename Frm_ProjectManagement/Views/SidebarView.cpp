#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file SidebarView.cpp
 * @brief 侧边栏视图实现
 */

#include "SidebarView.h"
#include <QMouseEvent>
#include <QHBoxLayout>

// ==================== SidebarItemView 实现 ====================

/**
 * @brief 侧边栏项构造函数（含彩色圆点）
 * @param name 模块名称
 * @param value 数量值
 * @param color 彩色圆点颜色
 * @param parent 父控件
 */
SidebarItemView::SidebarItemView(const QString &name, int value, const QColor &color, QWidget *parent)
    : QFrame(parent)
    , m_name(name)
    , m_dotColor(color)
{
    setFixedHeight(44);
    setCursor(Qt::PointingHandCursor);
    
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(12, 10, 12, 10);
    layout->setSpacing(10);
    
    // 彩色圆点
    m_dotLabel = new QLabel(this);
    m_dotLabel->setFixedSize(10, 10);
    m_dotLabel->setStyleSheet(QString(
        "background: %1; border-radius: 5px;"
    ).arg(color.name()));
    layout->addWidget(m_dotLabel);
    
    // 名称标签
    m_nameLabel = new QLabel(name, this);
    m_nameLabel->setStyleSheet("font-size: 13px; color: #4b5563;");
    layout->addWidget(m_nameLabel);
    
    layout->addStretch();
    
    // 数值标签
    m_valueLabel = new QLabel(QString::number(value), this);
    m_valueLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #1f2937;");
    layout->addWidget(m_valueLabel);
}

/**
 * @brief 设置数值
 */
void SidebarItemView::setValue(int value)
{
    if (m_valueLabel) {
        m_valueLabel->setText(QString::number(value));
    }
}

/**
 * @brief 设置圆点颜色
 */
void SidebarItemView::setDotColor(const QColor &color)
{
    m_dotColor = color;
    if (m_dotLabel) {
        m_dotLabel->setStyleSheet(QString(
            "background: %1; border-radius: 5px;"
        ).arg(color.name()));
    }
}

/**
 * @brief 更新主题
 */
void SidebarItemView::updateTheme(bool isDark)
{
    setStyleSheet(QString(
        "QFrame { background: %1; border-radius: 8px; }"
        "QFrame:hover { background: %2; }"
    ).arg(isDark ? "#2D2D2D" : "#f9fafb")
     .arg(isDark ? "#353535" : "#f3f4f6"));
    
    // 圆点颜色保持不变（彩色）
    if (m_dotLabel) {
        m_dotLabel->setStyleSheet(QString(
            "background: %1; border-radius: 5px;"
        ).arg(m_dotColor.name()));
    }
    
    // 名称标签 - 深色模式调亮
    if (m_nameLabel) {
        m_nameLabel->setStyleSheet(QString("font-size: 13px; color: %1;")
            .arg(isDark ? "#D1D5DB" : "#4b5563"));
    }
    
    if (m_valueLabel) {
        m_valueLabel->setStyleSheet(QString("font-size: 14px; font-weight: bold; color: %1;")
            .arg(isDark ? "#E5E7EB" : "#1f2937"));
    }
}

/**
 * @brief 鼠标点击事件
 */
void SidebarItemView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked(m_name);
    }
    QFrame::mousePressEvent(event);
}

// ==================== SidebarView 实现 ====================

/**
 * @brief 侧边栏视图构造函数
 */
SidebarView::SidebarView(QWidget *parent)
    : QWidget(parent)
    , m_isDark(false)
{
    setFixedWidth(200);
    
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(16, 20, 16, 20);
    m_layout->setSpacing(8);
    m_layout->addStretch();
}

/**
 * @brief 设置模块数据
 */
void SidebarView::setModuleData(const QList<ModuleInfo> &modules)
{
    // 清空现有内容
    for (QLabel *label : m_groupTitles) {
        m_layout->removeWidget(label);
        delete label;
    }
    m_groupTitles.clear();
    
    for (SidebarItemView *item : m_items) {
        m_layout->removeWidget(item);
        delete item;
    }
    m_items.clear();
    m_itemMap.clear();
    
    // 按分类分组
    QMap<QString, QList<ModuleInfo>> grouped;
    for (const ModuleInfo &info : modules) {
        grouped[info.category].append(info);
    }
    
    // 定义分类顺序
    QStringList categoryOrder = {
        QStringLiteral("板卡类"),
        QStringLiteral("结构类"),
        QStringLiteral("总体类")
    };
    
    // 移除stretch
    QLayoutItem *stretch = m_layout->takeAt(m_layout->count() - 1);
    
    // 按顺序添加分组
    for (const QString &category : categoryOrder) {
        if (!grouped.contains(category)) continue;
        
        // 添加分组标题
        QLabel *title = createGroupTitle(category);
        m_layout->addWidget(title);
        m_groupTitles.append(title);
        
        // 添加该分类下的项目
        for (const ModuleInfo &info : grouped[category]) {
            SidebarItemView *item = createItem(info.name, info.count, info.color);
            m_layout->addWidget(item);
            m_items.append(item);
            m_itemMap[info.name] = item;
            
            // 连接点击信号
            connect(item, &SidebarItemView::clicked, this, &SidebarView::moduleClicked);
        }
    }
    
    // 重新添加stretch
    m_layout->addStretch();
    
    // 应用当前主题
    updateTheme(m_isDark);
}

/**
 * @brief 更新单个模块数值
 */
void SidebarView::updateValue(const QString &name, int value)
{
    if (m_itemMap.contains(name)) {
        m_itemMap[name]->setValue(value);
    }
}

/**
 * @brief 创建分组标题
 */
QLabel* SidebarView::createGroupTitle(const QString &title)
{
    QLabel *label = new QLabel(title, this);
    label->setStyleSheet("font-size: 11px; color: #4b5563; padding-top: 8px; padding-bottom: 4px;");
    return label;
}

/**
 * @brief 创建模块项
 * @param name 模块名称
 * @param value 数量值
 * @param color 彩色圆点颜色
 */
SidebarItemView* SidebarView::createItem(const QString &name, int value, const QColor &color)
{
    return new SidebarItemView(name, value, color, this);
}

/**
 * @brief 更新主题
 */
void SidebarView::updateTheme(bool isDark)
{
    m_isDark = isDark;
    
    // 更新背景
    setStyleSheet(QString("background: %1;").arg(isDark ? "#252525" : "#FFFFFF"));
    
    // 更新分组标题 - 深色模式调亮
    for (QLabel *label : m_groupTitles) {
        label->setStyleSheet(QString("font-size: 11px; color: %1; padding-top: 8px; padding-bottom: 4px;")
            .arg(isDark ? "#9CA3AF" : "#4b5563"));
    }
    
    // 更新所有项目
    for (SidebarItemView *item : m_items) {
        item->updateTheme(isDark);
    }
}
