#ifndef ELATABLEDELEGATES_H
#define ELATABLEDELEGATES_H

/**
 * @file ElaTableDelegates.h
 * @brief 全局表格代理类定义 - 用于统一的表格样式渲染
 * 
 * 职责：
 * 1. 提供通用的表格单元格绘制代理
 * 2. 支持进度条、状态、优先级等特殊单元格样式
 * 3. 支持主题切换（明暗模式）
 * 4. 支持特殊行高亮（逾期闪烁）
 * 
 * 注意：故障清单的代理类(Issue*)定义在Frm_Malfunction.cpp中
 */

#include <QStyledItemDelegate>
#include <QPainter>
#include <QColor>
#include <QModelIndex>
#include <QStyleOptionViewItem>

// ==================== 全局主题状态管理 ====================

/**
 * @class ElaTableTheme
 * @brief 表格主题管理单例类
 */
class ElaTableTheme
{
public:
    static ElaTableTheme& instance();
    
    // 主题状态
    void setDarkMode(bool isDark) { m_isDark = isDark; }
    bool isDarkMode() const { return m_isDark; }
    
    // 闪烁状态（用于逾期行）
    void setFlashState(bool state) { m_flashState = state; }
    bool flashState() const { return m_flashState; }
    
    // 颜色获取
    QColor textColor() const;
    QColor subTextColor() const;
    QColor alternateColor() const;
    QColor normalBgColor() const;
    QColor flashColor() const;
    QColor criticalBgColor() const;  // 严重/致命行背景
    
private:
    ElaTableTheme() : m_isDark(false), m_flashState(false) {}
    bool m_isDark;
    bool m_flashState;
};

// ==================== 项目管理表格代理类 ====================

/**
 * @class ProjectProgressDelegate
 * @brief 项目进度条代理 - 带闪烁背景支持
 */
class ProjectProgressDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit ProjectProgressDelegate(QObject *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionViewItem &option, 
               const QModelIndex &index) const override;
    
    // 设置状态列索引（用于判断逾期）
    void setStatusColumn(int col) { m_statusColumn = col; }
    
private:
    int m_statusColumn = 11;  // 默认状态列
};

/**
 * @class ProjectStatusDelegate
 * @brief 项目状态代理 - 彩色圆点样式
 */
class ProjectStatusDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit ProjectStatusDelegate(QObject *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;
    
    void setStatusColumn(int col) { m_statusColumn = col; }
    
private:
    int m_statusColumn = 11;
};

/**
 * @class ProjectPriorityDelegate
 * @brief 项目优先级代理 - 彩色圆点样式
 */
class ProjectPriorityDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit ProjectPriorityDelegate(QObject *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;
    
    void setStatusColumn(int col) { m_statusColumn = col; }
    
private:
    int m_statusColumn = 11;
};

#endif // ELATABLEDELEGATES_H
