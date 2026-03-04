#ifndef PROJECTDATAMODEL_H
#define PROJECTDATAMODEL_H

/**
 * @file ProjectDataModel.h
 * @brief 项目统计数据模型 - MVC架构中的Model层
 * 
 * 职责：
 * 1. 存储项目相关的统计数据
 * 2. 提供数据访问接口
 * 3. 从数据源加载数据
 * 4. 数据变化时发送信号通知View层
 * 
 * 设计原则：
 * - Model层不依赖View层
 * - 通过信号槽机制与其他层通信
 * - 数据变化时主动通知订阅者
 */

#include <QObject>
#include <QStringList>

/**
 * @class ProjectDataModel
 * @brief 项目统计数据模型类
 * 
 * 管理项目的统计信息，包括：
 * - 项目数量统计（总数、进行中、已完成等）
 * - 财务数据（预算、合同额、已付款）
 * - 完成率计算
 */
class ProjectDataModel : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父对象指针，用于Qt对象树管理
     */
    explicit ProjectDataModel(QObject *parent = nullptr);

    // ==================== 数据访问接口（Getters）====================
    
    /** @brief 获取项目总数 */
    int totalProjects() const { return m_totalProjects; }
    
    /** @brief 获取进行中项目数 */
    int ongoingProjects() const { return m_ongoingProjects; }
    
    /** @brief 获取已完成项目数 */
    int completedProjects() const { return m_completedProjects; }
    
    /** @brief 获取已暂停项目数 */
    int pausedProjects() const { return m_pausedProjects; }
    
    /** @brief 获取逾期/需关注项目数 */
    int overdueProjects() const { return m_overdueProjects; }
    
    /** @brief 获取未开始项目数 */
    int notStartedProjects() const { return m_notStartedProjects; }
    
    /** @brief 获取总预算（万元） */
    double totalBudget() const { return m_totalBudget; }
    
    /** @brief 获取合同总额（万元） */
    double totalContract() const { return m_totalContract; }
    
    /** @brief 获取已付款金额（万元） */
    double totalPayment() const { return m_totalPayment; }
    
    /**
     * @brief 计算项目完成率
     * @return 完成率百分比（0-100）
     */
    double completionRate() const;

public slots:
    /**
     * @brief 从数据源加载数据
     * 
     * 当前实现使用模拟数据，后续可替换为：
     * - 数据库查询
     * - API调用
     * - 文件读取
     */
    void loadData();
    
    /**
     * @brief 刷新数据（重新加载）
     */
    void refresh();

signals:
    /**
     * @brief 数据变化信号
     * 
     * 当数据加载完成或更新时发射此信号，
     * View层监听此信号以更新界面显示
     */
    void dataChanged();

private:
    // ==================== 项目数量统计 ====================
    int m_totalProjects;        ///< 项目总数
    int m_ongoingProjects;      ///< 进行中项目数
    int m_completedProjects;    ///< 已完成项目数
    int m_pausedProjects;       ///< 已暂停项目数
    int m_overdueProjects;      ///< 逾期/需关注项目数
    int m_notStartedProjects;   ///< 未开始项目数
    
    // ==================== 财务数据 ====================
    double m_totalBudget;       ///< 总预算（万元）
    double m_totalContract;     ///< 合同总额（万元）
    double m_totalPayment;      ///< 已付款金额（万元）
};

#endif // PROJECTDATAMODEL_H
