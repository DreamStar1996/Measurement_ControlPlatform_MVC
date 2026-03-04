#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file ProjectDataModel.cpp
 * @brief 项目统计数据模型实现
 */

#include "ProjectDataModel.h"

/**
 * @brief 构造函数 - 初始化所有数据为0
 */
ProjectDataModel::ProjectDataModel(QObject *parent)
    : QObject(parent)
    , m_totalProjects(0)
    , m_ongoingProjects(0)
    , m_completedProjects(0)
    , m_pausedProjects(0)
    , m_overdueProjects(0)
    , m_notStartedProjects(0)
    , m_totalBudget(0)
    , m_totalContract(0)
    , m_totalPayment(0)
{
}

/**
 * @brief 计算项目完成率
 * @return 完成率百分比，如果总数为0则返回0
 */
double ProjectDataModel::completionRate() const
{
    if (m_totalProjects == 0) {
        return 0.0;
    }
    return (double)m_completedProjects / m_totalProjects * 100.0;
}

/**
 * @brief 从数据源加载数据
 * 
 * TODO: 当前使用模拟数据，后续需要替换为实际数据源
 * 
 * 可能的数据源：
 * 1. SQLite/MySQL数据库
 * 2. REST API
 * 3. 本地配置文件
 */
void ProjectDataModel::loadData()
{
    // ==================== 模拟数据加载 ====================
    // 实际项目中，这里应该是数据库查询或API调用
    
    // 项目数量统计
    m_totalProjects = 156;
    m_ongoingProjects = 42;
    m_completedProjects = 89;
    m_pausedProjects = 12;
    m_overdueProjects = 8;
    m_notStartedProjects = 5;
    
    // 财务数据（单位：万元）
    m_totalBudget = 2580.5;
    m_totalContract = 3200.0;
    m_totalPayment = 1890.3;
    
    // ==================== 通知数据变化 ====================
    // 发射信号，通知所有监听者数据已更新
    emit dataChanged();
}

/**
 * @brief 刷新数据
 * 
 * 调用loadData重新加载数据，
 * 可以在此添加缓存清理等逻辑
 */
void ProjectDataModel::refresh()
{
    loadData();
}
