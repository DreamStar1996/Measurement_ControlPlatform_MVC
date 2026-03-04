#ifndef PROJECTLISTMODEL_H
#define PROJECTLISTMODEL_H

/**
 * @file ProjectListModel.h
 * @brief 项目清单数据模型 - MVC架构中的Model层
 * 
 * 职责：
 * 1. 管理项目列表数据的存储和访问
 * 2. 提供项目的CRUD操作接口
 * 3. 计算项目统计数据
 * 4. 与数据库交互
 */

#include <QObject>
#include <QList>
#include <QSqlDatabase>
#include <QDate>

/**
 * @struct ProjectInfo
 * @brief 项目信息结构体
 */
struct ProjectInfo {
    int id = 0;                     ///< 数据库ID
    QString projectId;              ///< 项目ID (如 PRJ-2024-0001)
    QString projectName;            ///< 项目名称
    QString projectCode;            ///< 项目代号
    QString projectDescription;     ///< 项目描述
    QString customerName;           ///< 客户名称
    QString customerContact;        ///< 客户联系人
    QString contactPhone;           ///< 联系电话
    QString acceptanceUnit;         ///< 验收单位
    QString projectLocation;        ///< 项目地点
    QString startDate;              ///< 开始日期
    QString endDate;                ///< 结束日期
    QString status;                 ///< 状态：未开始/进行中/已完成/已暂停/已逾期
    int progress = 0;               ///< 进度百分比
    QString priority;               ///< 优先级：紧急/高/普通/低
    double budget = 0.0;            ///< 预算金额(万元)
    double actualCost = 0.0;        ///< 实际成本(万元)
    double contractAmount = 0.0;    ///< 合同金额(万元)
    double paymentReceived = 0.0;   ///< 已收款(万元)
    QString categoryName;           ///< 项目分类
    QString projectManager;         ///< 项目经理
    QString teamMembers;            ///< 团队成员
    QString tags;                   ///< 标签
    QString remarks;                ///< 备注
    QString dataSource;             ///< 数据来源
};

/**
 * @struct ProjectStatistics
 * @brief 项目统计数据结构体
 */
struct ProjectStatistics {
    int totalCount = 0;             ///< 项目总数
    int ongoingCount = 0;           ///< 进行中数量
    int completedCount = 0;         ///< 已完成数量
    int pausedCount = 0;            ///< 已暂停数量
    int overdueCount = 0;           ///< 已逾期数量
    int notStartedCount = 0;        ///< 未开始数量
    double totalBudget = 0.0;       ///< 总预算
    double totalContract = 0.0;     ///< 合同总额
    double totalPayment = 0.0;      ///< 已付款总额
    double completionRate = 0.0;    ///< 完成率
};

/**
 * @class ProjectListModel
 * @brief 项目清单数据模型类
 */
class ProjectListModel : public QObject
{
    Q_OBJECT

public:
    explicit ProjectListModel(QObject *parent = nullptr);
    ~ProjectListModel();
    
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
     * @brief 获取所有项目
     * @return 项目列表
     */
    QList<ProjectInfo> getAllProjects() const { return m_projects; }
    
    /**
     * @brief 获取项目数量
     */
    int count() const { return m_projects.size(); }
    
    /**
     * @brief 根据索引获取项目
     * @param index 索引
     * @return 项目信息
     */
    ProjectInfo getProject(int index) const;
    
    /**
     * @brief 根据数据库ID获取项目
     * @param id 数据库ID
     * @return 项目信息
     */
    ProjectInfo getProjectById(int id) const;
    
    /**
     * @brief 获取统计数据
     * @return 统计数据结构体
     */
    ProjectStatistics getStatistics() const { return m_statistics; }
    
    // ==================== CRUD操作 ====================
    /**
     * @brief 添加项目
     * @param project 项目信息
     * @return 是否成功
     */
    bool addProject(const ProjectInfo &project);
    
    /**
     * @brief 更新项目
     * @param project 项目信息
     * @return 是否成功
     */
    bool updateProject(const ProjectInfo &project);
    
    /**
     * @brief 删除项目
     * @param id 数据库ID
     * @return 是否成功
     */
    bool deleteProject(int id);
    
    /**
     * @brief 更新项目进度
     * @param id 数据库ID
     * @param progress 进度值
     * @return 是否成功
     */
    bool updateProgress(int id, int progress);
    
    /**
     * @brief 更新项目状态
     * @param id 数据库ID
     * @param status 状态值
     * @return 是否成功
     */
    bool updateStatus(int id, const QString &status);
    
    // ==================== 数据生成 ====================
    /**
     * @brief 生成新的项目ID
     * @return 项目ID字符串
     */
    QString generateProjectId();

public slots:
    /**
     * @brief 从数据库加载所有项目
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
    QList<ProjectInfo> m_projects;      ///< 项目列表
    ProjectStatistics m_statistics;     ///< 统计数据
};

#endif // PROJECTLISTMODEL_H
