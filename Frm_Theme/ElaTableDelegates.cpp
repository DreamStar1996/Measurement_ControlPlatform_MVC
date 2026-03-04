#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file ElaTableDelegates.cpp
 * @brief 全局表格代理类实现
 * 
 * 注意：故障清单的代理类(Issue*)实现在Frm_Malfunction.cpp中
 */

#include "ElaTableDelegates.h"
#include <QApplication>

// ==================== ElaTableTheme 单例实现 ====================

ElaTableTheme& ElaTableTheme::instance()
{
    static ElaTableTheme instance;
    return instance;
}

QColor ElaTableTheme::textColor() const
{
    return m_isDark ? QColor("#e5e7eb") : QColor("#374151");
}

QColor ElaTableTheme::subTextColor() const
{
    return m_isDark ? QColor("#9ca3af") : QColor("#6b7280");
}

QColor ElaTableTheme::alternateColor() const
{
    return m_isDark ? QColor("#262626") : QColor("#f5f5f5");
}

QColor ElaTableTheme::normalBgColor() const
{
    return m_isDark ? QColor("#2d2d2d") : QColor("#ffffff");
}

QColor ElaTableTheme::flashColor() const
{
    if (m_isDark) {
        return m_flashState ? QColor(127, 29, 29) : QColor(45, 45, 45);
    } else {
        return m_flashState ? QColor(254, 202, 202) : QColor(255, 255, 255);
    }
}

QColor ElaTableTheme::criticalBgColor() const
{
    return m_isDark ? QColor("#450a0a") : QColor("#fef2f2");
}

// ==================== 辅助函数 ====================

/**
 * @brief 检查行是否为已逾期（项目管理表格）
 */
static bool isOverdueRow(const QModelIndex &index, int statusColumn)
{
    const QAbstractItemModel *model = index.model();
    if (!model) return false;
    QModelIndex statusIndex = model->index(index.row(), statusColumn);
    return statusIndex.data().toString() == QString::fromUtf8("已逾期");
}

/**
 * @brief 绘制闪烁背景或交替行背景
 */
static void drawFlashBackground(QPainter *painter, const QStyleOptionViewItem &option,
                                 const QModelIndex &index, int statusColumn)
{
    ElaTableTheme &theme = ElaTableTheme::instance();
    
    if (isOverdueRow(index, statusColumn)) {
        painter->fillRect(option.rect, theme.flashColor());
    } else {
        if (index.row() % 2 == 1) {
            painter->fillRect(option.rect, theme.alternateColor());
        } else {
            painter->fillRect(option.rect, theme.normalBgColor());
        }
    }
}

// ==================== ProjectProgressDelegate ====================

ProjectProgressDelegate::ProjectProgressDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void ProjectProgressDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                     const QModelIndex &index) const
{
    painter->save();
    
    // 绘制背景
    drawFlashBackground(painter, option, index, m_statusColumn);
    
    // 获取进度值
    int progress = index.data(Qt::UserRole).toInt();
    if (progress <= 0) {
        progress = index.data().toString().remove("%").toInt();
    }
    progress = qBound(0, progress, 100);
    
    ElaTableTheme &theme = ElaTableTheme::instance();
    
    // 绘制进度条
    QRect progressRect = option.rect.adjusted(8, 8, -8, -8);
    
    // 背景
    QColor bgColor = theme.isDarkMode() ? QColor("#374151") : QColor("#e5e7eb");
    painter->setPen(Qt::NoPen);
    painter->setBrush(bgColor);
    painter->drawRoundedRect(progressRect, 4, 4);
    
    // 进度
    if (progress > 0) {
        QRect fillRect = progressRect;
        fillRect.setWidth(progressRect.width() * progress / 100);
        
        QColor progressColor;
        if (progress >= 100) {
            progressColor = QColor("#10b981");  // 绿色
        } else if (progress >= 60) {
            progressColor = QColor("#3b82f6");  // 蓝色
        } else if (progress >= 30) {
            progressColor = QColor("#f59e0b");  // 橙色
        } else {
            progressColor = QColor("#ef4444");  // 红色
        }
        
        painter->setBrush(progressColor);
        painter->drawRoundedRect(fillRect, 4, 4);
    }
    
    // 文字
    painter->setPen(theme.textColor());
    painter->drawText(option.rect, Qt::AlignCenter, QString("%1%").arg(progress));
    
    painter->restore();
}

// ==================== ProjectStatusDelegate ====================

ProjectStatusDelegate::ProjectStatusDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void ProjectStatusDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                   const QModelIndex &index) const
{
    painter->save();
    
    // 绘制背景
    drawFlashBackground(painter, option, index, m_statusColumn);
    
    QString status = index.data().toString();
    ElaTableTheme &theme = ElaTableTheme::instance();
    
    // 确定颜色
    QColor dotColor;
    if (status == QString::fromUtf8("已完成")) {
        dotColor = QColor("#10b981");
    } else if (status == QString::fromUtf8("进行中")) {
        dotColor = QColor("#3b82f6");
    } else if (status == QString::fromUtf8("未开始")) {
        dotColor = QColor("#6b7280");
    } else if (status == QString::fromUtf8("已暂停")) {
        dotColor = QColor("#f59e0b");
    } else if (status == QString::fromUtf8("已逾期")) {
        dotColor = QColor("#ef4444");
    } else {
        dotColor = QColor("#6b7280");
    }
    
    // 绘制圆点
    int dotSize = 8;
    QRect textRect = option.rect;
    int dotX = textRect.left() + 12;
    int dotY = textRect.center().y() - dotSize / 2;
    
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(Qt::NoPen);
    painter->setBrush(dotColor);
    painter->drawEllipse(dotX, dotY, dotSize, dotSize);
    
    // 绘制文字
    textRect.setLeft(dotX + dotSize + 8);
    painter->setPen(theme.textColor());
    painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, status);
    
    painter->restore();
}

// ==================== ProjectPriorityDelegate ====================

ProjectPriorityDelegate::ProjectPriorityDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void ProjectPriorityDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                     const QModelIndex &index) const
{
    painter->save();
    
    // 绘制背景
    drawFlashBackground(painter, option, index, m_statusColumn);
    
    QString priority = index.data().toString();
    ElaTableTheme &theme = ElaTableTheme::instance();
    
    // 确定颜色
    QColor dotColor;
    if (priority == QString::fromUtf8("紧急")) {
        dotColor = QColor("#ef4444");
    } else if (priority == QString::fromUtf8("高")) {
        dotColor = QColor("#f59e0b");
    } else if (priority == QString::fromUtf8("普通")) {
        dotColor = QColor("#3b82f6");
    } else if (priority == QString::fromUtf8("低")) {
        dotColor = QColor("#6b7280");
    } else {
        dotColor = QColor("#6b7280");
    }
    
    // 绘制圆点
    int dotSize = 8;
    QRect textRect = option.rect;
    int dotX = textRect.left() + 12;
    int dotY = textRect.center().y() - dotSize / 2;
    
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(Qt::NoPen);
    painter->setBrush(dotColor);
    painter->drawEllipse(dotX, dotY, dotSize, dotSize);
    
    // 绘制文字
    textRect.setLeft(dotX + dotSize + 8);
    painter->setPen(theme.textColor());
    painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, priority);
    
    painter->restore();
}
