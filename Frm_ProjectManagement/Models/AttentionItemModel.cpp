#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file AttentionItemModel.cpp
 * @brief 关注故障问题数据模型实现
 * 
 * 从故障表(Malfunction_main_table)加载需要关注的问题：
 * - 严重/致命级别的问题
 * - 未解决且已逾期的问题
 * - 处理中的高优先级问题
 */

#include "AttentionItemModel.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QDebug>

/**
 * @brief 构造函数
 */
AttentionItemModel::AttentionItemModel(QObject *parent)
    : QObject(parent)
{
}

/**
 * @brief 设置数据库连接
 * @param database 数据库连接
 */
void AttentionItemModel::setDatabase(QSqlDatabase database)
{
    m_db = database;
}

/**
 * @brief 按级别筛选关注项
 * @param level 关注级别
 * @return 符合条件的关注项列表
 */
QList<AttentionItem> AttentionItemModel::filterByLevel(AttentionLevel level) const
{
    QList<AttentionItem> result;
    
    for (const AttentionItem &item : m_items) {
        if (item.level == level) {
            result.append(item);
        }
    }
    
    return result;
}

/**
 * @brief 获取紧急项目数量
 * @return 紧急级别的关注项数量
 */
int AttentionItemModel::criticalCount() const
{
    return filterByLevel(AttentionLevel::Critical).size();
}

/**
 * @brief 获取警告项目数量
 * @return 警告级别的关注项数量
 */
int AttentionItemModel::warningCount() const
{
    return filterByLevel(AttentionLevel::Warning).size();
}

/**
 * @brief 根据关注级别获取对应颜色
 * @param level 关注级别
 * @return 颜色值
 */
QColor AttentionItemModel::colorForLevel(AttentionLevel level)
{
    switch (level) {
        case AttentionLevel::Critical:
            return QColor("#ef4444");  // 红色 - 严重/致命
        case AttentionLevel::Warning:
            return QColor("#f59e0b");  // 橙色 - 逾期/高优先级
        case AttentionLevel::Info:
            return QColor("#3b82f6");  // 蓝色 - 待处理
        case AttentionLevel::Notice:
            return QColor("#8b5cf6");  // 紫色 - 其他通知
        default:
            return QColor("#6b7280");  // 灰色 - 默认
    }
}

/**
 * @brief 从故障数据库表加载数据
 * 
 * 按以下优先级排序加载关注项：
 * 1. 严重/致命级别的未解决问题（Critical - 红色）
 * 2. 已逾期的未解决问题（Warning - 橙色）
 * 3. 高优先级处理中的问题（Warning - 橙色）
 * 4. 待验证的问题（Info - 蓝色）
 */
void AttentionItemModel::loadData()
{
    m_items.clear();
    
    if (!m_db.isOpen()) {
        qDebug() << "AttentionItemModel: 数据库未连接，使用模拟数据";
        loadMockData();
        return;
    }
    
    QSqlQuery query(m_db);
    
    // ==================== 1. 严重/致命级别的未解决问题 ====================
    query.prepare("SELECT issue_id, title, severity FROM Malfunction_main_table "
                  "WHERE is_deleted = 0 "
                  "AND severity IN ('严重', '致命') "
                  "AND status NOT IN ('已解决', '已关闭', '已拒绝') "
                  "ORDER BY CASE severity WHEN '致命' THEN 1 WHEN '严重' THEN 2 END "
                  "LIMIT 3");
    
    if (query.exec()) {
        while (query.next()) {
            QString issueId = query.value(0).toString();
            QString title = query.value(1).toString();
            QString severity = query.value(2).toString();
            
            QString displayText = QString("%1 - %2").arg(title).arg(severity);
            m_items.append(AttentionItem(
                displayText,
                AttentionLevel::Critical,
                colorForLevel(AttentionLevel::Critical),
                issueId
            ));
        }
    }
    
    // ==================== 2. 已逾期的未解决问题 ====================
    query.prepare("SELECT issue_id, title, due_date FROM Malfunction_main_table "
                  "WHERE is_deleted = 0 "
                  "AND status NOT IN ('已解决', '已关闭', '已拒绝') "
                  "AND due_date < date('now') "
                  "AND severity NOT IN ('严重', '致命') "  // 避免重复
                  "ORDER BY due_date ASC "
                  "LIMIT 2");
    
    if (query.exec()) {
        while (query.next()) {
            QString issueId = query.value(0).toString();
            QString title = query.value(1).toString();
            QDate dueDate = query.value(2).toDate();
            
            int daysOverdue = dueDate.daysTo(QDate::currentDate());
            QString displayText = QString("%1 - 已逾期%2天").arg(title).arg(daysOverdue);
            m_items.append(AttentionItem(
                displayText,
                AttentionLevel::Warning,
                colorForLevel(AttentionLevel::Warning),
                issueId
            ));
        }
    }
    
    // ==================== 3. 高优先级处理中的问题 ====================
    query.prepare("SELECT issue_id, title, priority FROM Malfunction_main_table "
                  "WHERE is_deleted = 0 "
                  "AND status = '处理中' "
                  "AND priority IN ('紧急', '高') "
                  "AND severity NOT IN ('严重', '致命') "  // 避免重复
                  "ORDER BY CASE priority WHEN '紧急' THEN 1 WHEN '高' THEN 2 END "
                  "LIMIT 2");
    
    if (query.exec()) {
        while (query.next()) {
            QString issueId = query.value(0).toString();
            QString title = query.value(1).toString();
            QString priority = query.value(2).toString();
            
            QString displayText = QString("%1 - %2优先级处理中").arg(title).arg(priority);
            m_items.append(AttentionItem(
                displayText,
                AttentionLevel::Warning,
                colorForLevel(AttentionLevel::Warning),
                issueId
            ));
        }
    }
    
    // ==================== 4. 待验证的问题 ====================
    query.prepare("SELECT issue_id, title FROM Malfunction_main_table "
                  "WHERE is_deleted = 0 "
                  "AND status = '待验证' "
                  "ORDER BY id DESC "
                  "LIMIT 2");
    
    if (query.exec()) {
        while (query.next()) {
            QString issueId = query.value(0).toString();
            QString title = query.value(1).toString();
            
            QString displayText = QString("%1 - 待验证").arg(title);
            m_items.append(AttentionItem(
                displayText,
                AttentionLevel::Info,
                colorForLevel(AttentionLevel::Info),
                issueId
            ));
        }
    }
    
    // 如果数据库中没有数据，使用模拟数据
    if (m_items.isEmpty()) {
        loadMockData();
    }
    
    emit dataChanged();
}

/**
 * @brief 加载模拟数据（用于演示或数据库未连接时）
 */
void AttentionItemModel::loadMockData()
{
    // 严重/致命（红色）
    m_items.append(AttentionItem(
        QString::fromUtf8("液压系统故障 - 致命"),
        AttentionLevel::Critical,
        colorForLevel(AttentionLevel::Critical),
        "ISS-001"
    ));
    
    m_items.append(AttentionItem(
        QString::fromUtf8("控制器异常 - 严重"),
        AttentionLevel::Critical,
        colorForLevel(AttentionLevel::Critical),
        "ISS-002"
    ));
    
    // 逾期/高优先级（橙色）
    m_items.append(AttentionItem(
        QString::fromUtf8("传感器校准 - 已逾期3天"),
        AttentionLevel::Warning,
        colorForLevel(AttentionLevel::Warning),
        "ISS-003"
    ));
    
    m_items.append(AttentionItem(
        QString::fromUtf8("电气接口问题 - 紧急优先级处理中"),
        AttentionLevel::Warning,
        colorForLevel(AttentionLevel::Warning),
        "ISS-004"
    ));
    
    // 待验证（蓝色）
    m_items.append(AttentionItem(
        QString::fromUtf8("软件升级问题 - 待验证"),
        AttentionLevel::Info,
        colorForLevel(AttentionLevel::Info),
        "ISS-005"
    ));
    
    emit dataChanged();
}

/**
 * @brief 刷新数据
 */
void AttentionItemModel::refresh()
{
    loadData();
}
