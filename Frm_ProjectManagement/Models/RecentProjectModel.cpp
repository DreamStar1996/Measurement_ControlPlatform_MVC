#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file RecentProjectModel.cpp
 * @brief 最近项目数据模型实现
 */

#include "RecentProjectModel.h"

/**
 * @brief 构造函数
 */
RecentProjectModel::RecentProjectModel(QObject *parent)
    : QObject(parent)
{
}

/**
 * @brief 根据索引获取项目
 * @param index 项目索引
 * @return 项目记录
 */
ProjectRecord RecentProjectModel::getProject(int index) const
{
    if (index >= 0 && index < m_projects.size()) {
        return m_projects.at(index);
    }
    return ProjectRecord();
}

/**
 * @brief 按状态筛选项目
 * @param status 状态条件
 * @return 筛选后的项目列表
 */
QList<ProjectRecord> RecentProjectModel::filterByStatus(const QString &status) const
{
    QList<ProjectRecord> result;
    
    for (const ProjectRecord &project : m_projects) {
        if (project.status == status) {
            result.append(project);
        }
    }
    
    return result;
}

/**
 * @brief 从数据源加载数据
 * 
 * TODO: 替换为数据库查询
 */
void RecentProjectModel::loadData()
{
    m_projects.clear();
    
    // ==================== 模拟数据 ====================
    // 实际项目中应从数据库加载
    
    struct ProjectData {
        const char* name;
        const char* customer;
        const char* startDate;
        const char* endDate;
        double budget;
        int progress;
        const char* status;
    };
    
    ProjectData data[] = {
        {"液压伺服测试系统", "航空工业", "2024-01-15", "2024-12-31", 85.5, 75, "进行中"},
        {"燃油控制器试验台", "中航机电", "2024-03-01", "2024-09-30", 120.0, 90, "已逾期"},
        {"飞控计算机测试设备", "成飞集团", "2024-02-20", "2024-08-15", 65.0, 100, "已完成"},
        {"起落架测试系统", "西飞公司", "2024-04-10", "2024-11-20", 98.5, 60, "进行中"},
        {"发动机监测系统", "航发集团", "2024-01-05", "2024-06-30", 150.0, 100, "已完成"},
        {"机舱压力模拟器", "商飞公司", "2024-05-15", "2025-02-28", 78.0, 35, "已暂停"},
        {"电气负载测试台", "沈飞公司", "2024-03-20", "2024-10-15", 55.0, 80, "进行中"},
        {"液压泵站测试系统", "哈飞集团", "2024-06-01", "2025-01-31", 110.0, 0, "未开始"},
        {"舱门控制器测试", "昌飞公司", "2024-02-01", "2024-07-30", 42.0, 100, "已完成"},
        {"传感器标定设备", "洪都航空", "2024-04-25", "2024-12-15", 38.5, 55, "进行中"}
    };
    
    for (const auto &d : data) {
        ProjectRecord record;
        record.name = QString::fromUtf8(d.name);
        record.customer = QString::fromUtf8(d.customer);
        record.startDate = QDate::fromString(d.startDate, "yyyy-MM-dd");
        record.endDate = QDate::fromString(d.endDate, "yyyy-MM-dd");
        record.budget = d.budget;
        record.progress = d.progress;
        record.status = QString::fromUtf8(d.status);
        m_projects.append(record);
    }
    
    emit dataChanged();
}

/**
 * @brief 刷新数据
 */
void RecentProjectModel::refresh()
{
    loadData();
}
