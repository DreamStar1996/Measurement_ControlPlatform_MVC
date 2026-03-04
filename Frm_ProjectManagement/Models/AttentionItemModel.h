#ifndef ATTENTIONITEMMODEL_H
#define ATTENTIONITEMMODEL_H

/**
 * @file AttentionItemModel.h
 * @brief 关注故障问题数据模型 - MVC架构中的Model层
 * 
 * 职责：
 * 1. 从故障表(Malfunction_main_table)加载需要关注的问题
 * 2. 管理不同优先级的关注项（严重/致命、逾期、高优先级等）
 * 3. 提供关注项目数据访问
 */

#include <QObject>
#include <QList>
#include <QString>
#include <QColor>
#include <QSqlDatabase>

/**
 * @enum AttentionLevel
 * @brief 关注级别枚举
 */
enum class AttentionLevel
{
    Critical,   ///< 紧急（红色） - 严重/致命级别问题
    Warning,    ///< 警告（橙色） - 逾期/高优先级问题
    Info,       ///< 提示（蓝色） - 待验证问题
    Notice      ///< 通知（紫色） - 其他通知
};

/**
 * @struct AttentionItem
 * @brief 关注项目结构体
 */
struct AttentionItem
{
    QString text;           ///< 显示文本
    AttentionLevel level;   ///< 关注级别
    QColor dotColor;        ///< 圆点颜色
    QString projectId;      ///< 关联故障ID（可选）
    
    AttentionItem() : level(AttentionLevel::Info) {}
    AttentionItem(const QString &t, AttentionLevel l, const QColor &c, const QString &id = QString())
        : text(t), level(l), dotColor(c), projectId(id) {}
};

/**
 * @class AttentionItemModel
 * @brief 关注故障问题数据模型类
 * 
 * 管理需要关注的故障问题列表：
 * - 严重/致命级别的问题
 * - 已逾期的问题
 * - 高优先级处理中的问题
 * - 待验证的问题
 */
class AttentionItemModel : public QObject
{
    Q_OBJECT

public:
    explicit AttentionItemModel(QObject *parent = nullptr);
    
    /**
     * @brief 设置数据库连接
     * @param database 数据库连接
     */
    void setDatabase(QSqlDatabase database);
    
    /**
     * @brief 获取所有关注项
     * @return 关注项列表
     */
    QList<AttentionItem> getAllItems() const { return m_items; }
    
    /**
     * @brief 获取关注项数量
     */
    int count() const { return m_items.size(); }
    
    /**
     * @brief 按级别筛选关注项
     * @param level 关注级别
     * @return 符合条件的关注项列表
     */
    QList<AttentionItem> filterByLevel(AttentionLevel level) const;
    
    /**
     * @brief 获取紧急项目数量（红色 - 严重/致命）
     */
    int criticalCount() const;
    
    /**
     * @brief 获取警告项目数量（橙色 - 逾期/高优先级）
     */
    int warningCount() const;
    
    /**
     * @brief 根据级别获取颜色
     * @param level 关注级别
     * @return 对应的颜色
     */
    static QColor colorForLevel(AttentionLevel level);

public slots:
    /** @brief 从故障数据库表加载数据 */
    void loadData();
    
    /** @brief 刷新数据 */
    void refresh();

signals:
    /** @brief 数据变化信号 */
    void dataChanged();

private:
    /** @brief 加载模拟数据（数据库未连接时使用） */
    void loadMockData();
    
    QList<AttentionItem> m_items;  ///< 关注项列表
    QSqlDatabase m_db;              ///< 数据库连接
};

#endif // ATTENTIONITEMMODEL_H
