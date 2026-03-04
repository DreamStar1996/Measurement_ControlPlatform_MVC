#include "TestProjectListController.h"
#include "ProjectListController.h"
#include "ProjectDataModel.h"

void TestProjectListController::initTestCase()
{
    qDebug() << "=== 开始项目列表控制器测试 ===";
    // 初始化测试数据库
}

void TestProjectListController::cleanupTestCase()
{
    qDebug() << "=== 项目列表控制器测试完成 ===";
}

void TestProjectListController::init()
{
    // 每个测试前清空数据
}

void TestProjectListController::cleanup()
{
    // 每个测试后清理
}

void TestProjectListController::testLoadProjectList()
{
    ProjectListController controller;
    
    bool success = controller.loadProjects();
    QVERIFY(success);
    
    QList<ProjectDataModel> projects = controller.getProjects();
    QVERIFY(projects.size() >= 0);
}

void TestProjectListController::testCreateProject()
{
    ProjectListController controller;
    
    ProjectDataModel newProject;
    newProject.setProjectId("TEST001");
    newProject.setProjectName("测试项目");
    newProject.setCustomerName("测试客户");
    newProject.setStatus("未开始");
    
    bool success = controller.createProject(newProject);
    QVERIFY(success);
    
    // 验证创建成功
    ProjectDataModel *created = controller.getProjectById("TEST001");
    QVERIFY(created != nullptr);
    QCOMPARE(created->getProjectName(), QString("测试项目"));
}

void TestProjectListController::testUpdateProject()
{
    ProjectListController controller;
    
    // 先创建项目
    ProjectDataModel project;
    project.setProjectId("TEST002");
    project.setProjectName("原始名称");
    controller.createProject(project);
    
    // 更新项目
    project.setProjectName("更新后名称");
    project.setProgress(50);
    
    bool success = controller.updateProject(project);
    QVERIFY(success);
    
    // 验证更新
    ProjectDataModel *updated = controller.getProjectById("TEST002");
    QCOMPARE(updated->getProjectName(), QString("更新后名称"));
    QCOMPARE(updated->getProgress(), 50);
}

void TestProjectListController::testDeleteProject()
{
    ProjectListController controller;
    
    // 创建项目
    ProjectDataModel project;
    project.setProjectId("TEST003");
    project.setProjectName("待删除项目");
    controller.createProject(project);
    
    // 删除项目
    bool success = controller.deleteProject("TEST003");
    QVERIFY(success);
    
    // 验证删除
    ProjectDataModel *deleted = controller.getProjectById("TEST003");
    QVERIFY(deleted == nullptr);
}

void TestProjectListController::testSearchProjects()
{
    ProjectListController controller;
    
    // 创建测试数据
    ProjectDataModel p1;
    p1.setProjectId("SEARCH001");
    p1.setProjectName("航天项目A");
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("SEARCH002");
    p2.setProjectName("航空项目B");
    controller.createProject(p2);
    
    ProjectDataModel p3;
    p3.setProjectId("SEARCH003");
    p3.setProjectName("电力项目C");
    controller.createProject(p3);
    
    // 搜索
    QList<ProjectDataModel> results = controller.searchProjects("航");
    QCOMPARE(results.size(), 2);
    
    results = controller.searchProjects("航天");
    QCOMPARE(results.size(), 1);
}

void TestProjectListController::testFilterByStatus()
{
    ProjectListController controller;
    
    // 创建不同状态的项目
    ProjectDataModel p1;
    p1.setProjectId("STATUS001");
    p1.setStatus("进行中");
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("STATUS002");
    p2.setStatus("已完成");
    controller.createProject(p2);
    
    ProjectDataModel p3;
    p3.setProjectId("STATUS003");
    p3.setStatus("进行中");
    controller.createProject(p3);
    
    // 过滤
    QList<ProjectDataModel> ongoing = controller.filterByStatus("进行中");
    QCOMPARE(ongoing.size(), 2);
    
    QList<ProjectDataModel> completed = controller.filterByStatus("已完成");
    QCOMPARE(completed.size(), 1);
}

void TestProjectListController::testFilterByCustomer()
{
    ProjectListController controller;
    
    ProjectDataModel p1;
    p1.setProjectId("CUST001");
    p1.setCustomerName("客户A");
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("CUST002");
    p2.setCustomerName("客户B");
    controller.createProject(p2);
    
    ProjectDataModel p3;
    p3.setProjectId("CUST003");
    p3.setCustomerName("客户A");
    controller.createProject(p3);
    
    QList<ProjectDataModel> results = controller.filterByCustomer("客户A");
    QCOMPARE(results.size(), 2);
}

void TestProjectListController::testFilterByDateRange()
{
    ProjectListController controller;
    
    ProjectDataModel p1;
    p1.setProjectId("DATE001");
    p1.setStartDate(QDate(2024, 1, 1));
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("DATE002");
    p2.setStartDate(QDate(2024, 6, 1));
    controller.createProject(p2);
    
    ProjectDataModel p3;
    p3.setProjectId("DATE003");
    p3.setStartDate(QDate(2024, 12, 1));
    controller.createProject(p3);
    
    QList<ProjectDataModel> results = controller.filterByDateRange(
        QDate(2024, 1, 1), QDate(2024, 6, 30));
    
    QCOMPARE(results.size(), 2);
}

void TestProjectListController::testSortByName()
{
    ProjectListController controller;
    
    ProjectDataModel p1;
    p1.setProjectId("SORT001");
    p1.setProjectName("C项目");
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("SORT002");
    p2.setProjectName("A项目");
    controller.createProject(p2);
    
    ProjectDataModel p3;
    p3.setProjectId("SORT003");
    p3.setProjectName("B项目");
    controller.createProject(p3);
    
    QList<ProjectDataModel> sorted = controller.sortByName(Qt::AscendingOrder);
    
    QCOMPARE(sorted[0].getProjectName(), QString("A项目"));
    QCOMPARE(sorted[1].getProjectName(), QString("B项目"));
    QCOMPARE(sorted[2].getProjectName(), QString("C项目"));
}

void TestProjectListController::testSortByDate()
{
    ProjectListController controller;
    
    ProjectDataModel p1;
    p1.setProjectId("DATESORT001");
    p1.setStartDate(QDate(2024, 6, 1));
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("DATESORT002");
    p2.setStartDate(QDate(2024, 1, 1));
    controller.createProject(p2);
    
    ProjectDataModel p3;
    p3.setProjectId("DATESORT003");
    p3.setStartDate(QDate(2024, 12, 1));
    controller.createProject(p3);
    
    QList<ProjectDataModel> sorted = controller.sortByDate(Qt::AscendingOrder);
    
    QVERIFY(sorted[0].getStartDate() <= sorted[1].getStartDate());
    QVERIFY(sorted[1].getStartDate() <= sorted[2].getStartDate());
}

void TestProjectListController::testSortByProgress()
{
    ProjectListController controller;
    
    ProjectDataModel p1;
    p1.setProjectId("PROG001");
    p1.setProgress(50);
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("PROG002");
    p2.setProgress(10);
    controller.createProject(p2);
    
    ProjectDataModel p3;
    p3.setProjectId("PROG003");
    p3.setProgress(90);
    controller.createProject(p3);
    
    QList<ProjectDataModel> sorted = controller.sortByProgress(Qt::DescendingOrder);
    
    QVERIFY(sorted[0].getProgress() >= sorted[1].getProgress());
    QVERIFY(sorted[1].getProgress() >= sorted[2].getProgress());
}

void TestProjectListController::testGetProjectCount()
{
    ProjectListController controller;
    
    int initialCount = controller.getProjectCount();
    
    // 添加项目
    ProjectDataModel p1;
    p1.setProjectId("COUNT001");
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("COUNT002");
    controller.createProject(p2);
    
    int newCount = controller.getProjectCount();
    QCOMPARE(newCount, initialCount + 2);
}

void TestProjectListController::testGetStatusStatistics()
{
    ProjectListController controller;
    
    // 创建不同状态的项目
    for (int i = 0; i < 3; i++) {
        ProjectDataModel p;
        p.setProjectId(QString("STAT001_%1").arg(i));
        p.setStatus("进行中");
        controller.createProject(p);
    }
    
    for (int i = 0; i < 2; i++) {
        ProjectDataModel p;
        p.setProjectId(QString("STAT002_%1").arg(i));
        p.setStatus("已完成");
        controller.createProject(p);
    }
    
    QMap<QString, int> stats = controller.getStatusStatistics();
    
    QCOMPARE(stats["进行中"], 3);
    QCOMPARE(stats["已完成"], 2);
}

void TestProjectListController::testGetBudgetStatistics()
{
    ProjectListController controller;
    
    ProjectDataModel p1;
    p1.setProjectId("BUDGET001");
    p1.setBudget(1000000);
    p1.setActualCost(800000);
    controller.createProject(p1);
    
    ProjectDataModel p2;
    p2.setProjectId("BUDGET002");
    p2.setBudget(500000);
    p2.setActualCost(600000);  // 超支
    controller.createProject(p2);
    
    BudgetStatistics stats = controller.getBudgetStatistics();
    
    QCOMPARE(stats.totalBudget, 1500000.0);
    QCOMPARE(stats.totalCost, 1400000.0);
    QVERIFY(stats.overBudgetCount >= 1);
}
