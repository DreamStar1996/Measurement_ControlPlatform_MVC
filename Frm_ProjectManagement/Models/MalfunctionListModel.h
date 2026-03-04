#ifndef MALFUNCTIONLISTMODEL_H
#define MALFUNCTIONLISTMODEL_H

/**
 * @file MalfunctionListModel.h
 * @brief 故障清单数据模型 - MVC架构中的Model层
 * 
 * 职责：
 * 1. 管理故障问题列表数据的存储和访问
 * 2. 提供故障的CRUD操作接口
 * 3. 计算故障统计数据
 * 4. 与数据库交互
 */

#include <QObject>
#include <QList>
#include <QSqlDatabase>
#include <QDate>

/**
 * @struct MalfunctionInfo
 * @brief 故障/问题信息结构体
 */
struct MalfunctionInfo {
    int id = 0;                     ///< 数据库ID
    QString issueId;                ///< 问题ID (如 ISS-2024-0001)
    QString title;                  ///< 问题标题
    QString description;            ///< 问题描述
    QString projectName;            ///< 所属项目
    QString location;               ///< 故障场地
    
    QString priority;               ///< 优先级：紧急/高/普通/低
    QString severity;               ///< 严重程度：致命/严重/一般/轻微
    QString status;                 ///< 状态：待处理/处理中/待验证/已解决/已关闭/已拒绝
    
    QString reporter;               ///< 报告人
    QString assignee;               ///< 责任人/指派人
    QString reportDate;             ///< 报告日期
    QString dueDate;                ///< 预期解决日期
    QString resolvedDate;           ///< 实际解决日期
    
    QString category;               ///< 问题分类：Bug/需求/优化/咨询
    QString module;                 ///< 所属模块
    QString sourceType;             ///< 来源类型
    QString sourceId;               ///< 来源ID
    
    QString solution;               ///< 解决方案
    QString impactAssessment;       ///< 影响评估
    QString relatedDocs;            ///< 相关文档
    
    int progress = 0;               ///< 处理进度
    QString labels;                 ///< 标签
    QString remarks;                ///< 备注
    
    QString createTime;             ///< 创建时间
    QString updateTime;             ///< 更新时间
};

/**
 * @struct MalfunctionStatistics
 * @brief 故障统计数据结构体
 */
struct MalfunctionStatistics {
    int totalCount = 0;             ///< 问题总数
    int pendingCount = 0;           ///< 待处理数量
    int processingCount = 0;        ///< 处理中数量
    int verifyingCount = 0;         ///< 待验证数量
    int resolvedCount = 0;          ///< 已解决数量
    int closedCount = 0;            ///< 已关闭数量
    int rejectedCount = 0;          ///< 已拒绝数量
    int criticalCount = 0;          ///< 严重/致命数量
    int overdueCount = 0;           ///< 逾期数量
    double resolveRate = 0.0;       ///< 解决率
};

/**
 * @class MalfunctionListModel
 * @brief 故障清单数据模型类
 */
class MalfunctionListModel : public QObject
{
    Q_OBJECT

public:
    explicit MalfunctionListModel(QObject *parent = nullptr);
    ~MalfunctionListModel();
    
    // ==================== 数据库设置 ====================
    /**
     * @brief 设置数据库连接
     * @param database 数据库连接
     */
    void setDatabase(QSqlDatabase database);
    
    /**
     * @brief 确保数据表存在
     */
    void ensureTableExists();
    
    // ==================== 数据访问 ====================
    /**
     * @brief 获取所有故障
     * @return 故障列表
     */
    QList<MalfunctionInfo> getAllIssues() const { return m_issues; }
    
    /**
     * @brief 获取故障数量
     */
    int count() const { return m_issues.size(); }
    
    /**
     * @brief 根据索引获取故障
     * @param index 索引
     * @return 故障信息
     */
    MalfunctionInfo getIssue(int index) const;
    
    /**
     * @brief 根据数据库ID获取故障
     * @param id 数据库ID
     * @return 故障信息
     */
    MalfunctionInfo getIssueById(int id) const;
    
    /**
     * @brief 获取统计数据
     * @return 统计数据结构体
     */
    MalfunctionStatistics getStatistics() const { return m_statistics; }
    
    // ==================== CRUD操作 ====================
    /**
     * @brief 添加故障
     * @param issue 故障信息
     * @return 是否成功
     */
    bool addIssue(const MalfunctionInfo &issue);
    
    /**
     * @brief 更新故障
     * @param issue 故障信息
     * @return 是否成功
     */
    bool updateIssue(const MalfunctionInfo &issue);
    
    /**
     * @brief 删除故障
     * @param id 数据库ID
     * @return 是否成功
     */
    bool deleteIssue(int id);
    
    /**
     * @brief 更新故障进度
     * @param id 数据库ID
     * @param progress 进度值
     * @return 是否成功
     */
    bool updateProgress(int id, int progress);
    
    /**
     * @brief 更新故障状态
     * @param id 数据库ID
     * @param status 状态值
     * @return 是否成功
     */
    bool updateStatus(int id, const QString &status);
    
    /**
     * @brief 指派故障给某人
     * @param id 数据库ID
     * @param assignee 被指派人
     * @return 是否成功
     */
    bool assignTo(int id, const QString &assignee);
    
    // ==================== 数据生成 ====================
    /**
     * @brief 生成新的故障ID
     * @return 故障ID字符串
     */
    QString generateIssueId();
    
    /**
     * @brief 计算剩余/逾期天数
     * @param dueDate 预期日期
     * @return 天数（负数表示逾期）
     */
    int calculateDaysRemaining(const QString &dueDate) const;

public slots:
    /**
     * @brief 从数据库加载所有故障
     */
    void loadData();
    
    /**
     * @brief 刷新数据
     */
    void refresh();
    
    /**
     * @brief 计算统计数据
     */
    void calculateStatistics();

signals:
    /**
     * @brief 数据变化信号
     */
    void dataChanged();
    
    /**
     * @brief 统计数据变化信号
     */
    void statisticsChanged();
    
    /**
     * @brief 错误信号
     * @param message 错误信息
     */
    void errorOccurred(const QString &message);

private:
    QSqlDatabase m_db;                  ///< 数据库连接
    QList<MalfunctionInfo> m_issues;    ///< 故障列表
    MalfunctionStatistics m_statistics; ///< 统计数据
};

#endif // MALFUNCTIONLISTMODEL_H
