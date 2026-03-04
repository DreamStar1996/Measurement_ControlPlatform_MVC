#ifndef TESTPROJECTLISTCONTROLLER_H
#define TESTPROJECTLISTCONTROLLER_H

#include <QObject>
#include <QtTest>

/**
 * @brief 项目列表控制器单元测试
 */
class TestProjectListController : public QObject
{
    Q_OBJECT
    
private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    // CRUD操作测试
    void testLoadProjectList();
    void testCreateProject();
    void testUpdateProject();
    void testDeleteProject();
    
    // 查询测试
    void testSearchProjects();
    void testFilterByStatus();
    void testFilterByCustomer();
    void testFilterByDateRange();
    
    // 排序测试
    void testSortByName();
    void testSortByDate();
    void testSortByProgress();
    
    // 统计测试
    void testGetProjectCount();
    void testGetStatusStatistics();
    void testGetBudgetStatistics();
};

#endif // TESTPROJECTLISTCONTROLLER_H
