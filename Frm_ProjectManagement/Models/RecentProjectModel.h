#ifndef RECENTPROJECTMODEL_H
#define RECENTPROJECTMODEL_H

/**
 * @file RecentProjectModel.h
 * @brief 最近项目数据模型 - MVC架构中的Model层
 * 
 * 职责：
 * 1. 存储最近项目列表数据
 * 2. 提供项目数据访问接口
 * 3. 支持项目筛选和排序
 */

#include <QObject>
#include <QList>
#include <QString>
#include <QDate>

/**
 * @struct ProjectRecord
 * @brief 项目记录结构体
 */
struct ProjectRecord
{
    QString name;           ///< 项目名称
    QString customer;       ///< 客户单位
    QDate startDate;        ///< 开始日期
    QDate endDate;          ///< 结束日期
    double budget;          ///< 预算（万元）
    int progress;           ///< 进度百分比（0-100）
    QString status;         ///< 状态（进行中、已完成、已暂停等）
    
    ProjectRecord() : budget(0), progress(0) {}
};

/**
 * @class RecentProjectModel
 * @brief 最近项目数据模型类
 * 
 * 管理最近项目列表，提供：
 * - 项目列表访问
 * - 按状态筛选
 * - 按日期排序
 */
class RecentProjectModel : public QObject
{
    Q_OBJECT

public:
    explicit RecentProjectModel(QObject *parent = nullptr);
    
    /**
     * @brief 获取所有项目列表
     * @return 项目记录列表
     */
    QList<ProjectRecord> getAllProjects() const { return m_projects; }
    
    /**
     * @brief 获取项目数量
     */
    int count() const { return m_projects.size(); }
    
    /**
     * @brief 根据索引获取项目
     * @param index 项目索引
     * @return 项目记录，索引无效则返回空记录
     */
    ProjectRecord getProject(int index) const;
    
    /**
     * @brief 按状态筛选项目
     * @param status 状态筛选条件
     * @return 符合条件的项目列表
     */
    QList<ProjectRecord> filterByStatus(const QString &status) const;

public slots:
    /** @brief 从数据源加载数据 */
    void loadData();
    
    /** @brief 刷新数据 */
    void refresh();

signals:
    /** @brief 数据变化信号 */
    void dataChanged();

private:
    QList<ProjectRecord> m_projects;  ///< 项目列表
};

#endif // RECENTPROJECTMODEL_H
