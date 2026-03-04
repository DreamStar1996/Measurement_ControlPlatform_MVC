#include "TestProjectDataModel.h"
#include "ProjectDataModel.h"
#include <QDate>

void TestProjectDataModel::initTestCase()
{
    qDebug() << "=== 开始项目数据模型测试 ===";
}

void TestProjectDataModel::cleanupTestCase()
{
    qDebug() << "=== 项目数据模型测试完成 ===";
}

void TestProjectDataModel::init()
{
    // 每个测试前执行
}

void TestProjectDataModel::cleanup()
{
    // 每个测试后执行
}

void TestProjectDataModel::testProjectDataValidation()
{
    ProjectDataModel project;
    
    // 测试有效数据
    project.setProjectId("PRJ2024001");
    project.setProjectName("测试项目");
    project.setCustomerName("测试客户");
    
    QVERIFY(project.isValid());
}

void TestProjectDataModel::testRequiredFields()
{
    ProjectDataModel project;
    
    // 缺少必填字段应该无效
    QVERIFY(!project.isValid());
    
    // 设置项目ID
    project.setProjectId("PRJ2024001");
    QVERIFY(!project.isValid());  // 仍然缺少项目名称
    
    // 设置项目名称
    project.setProjectName("测试项目");
    QVERIFY(project.isValid());  // 现在应该有效
}

void TestProjectDataModel::testDataTypeValidation()
{
    ProjectDataModel project;
    
    // 测试进度范围 (0-100)
    project.setProgress(-10);
    QVERIFY(project.getProgress() == 0);  // 应该被修正为0
    
    project.setProgress(150);
    QVERIFY(project.getProgress() == 100);  // 应该被修正为100
    
    project.setProgress(50);
    QCOMPARE(project.getProgress(), 50);
    
    // 测试预算金额（应该非负）
    project.setBudget(-1000);
    QVERIFY(project.getBudget() >= 0);
}

void TestProjectDataModel::testDateValidation()
{
    ProjectDataModel project;
    
    QDate startDate(2024, 1, 1);
    QDate endDate(2024, 12, 31);
    
    project.setStartDate(startDate);
    project.setEndDate(endDate);
    
    QCOMPARE(project.getStartDate(), startDate);
    QCOMPARE(project.getEndDate(), endDate);
    
    // 测试开始日期晚于结束日期的情况
    QDate invalidEndDate(2023, 12, 31);
    project.setEndDate(invalidEndDate);
    
    // 根据实现，应该拒绝或交换日期
    QVERIFY(project.getEndDate() >= project.getStartDate());
}

void TestProjectDataModel::testProgressCalculation()
{
    ProjectDataModel project;
    
    // 设置项目数据
    project.setStartDate(QDate(2024, 1, 1));
    project.setEndDate(QDate(2024, 12, 31));
    
    // 测试自动计算进度（基于当前日期）
    int calculatedProgress = project.calculateProgress();
    QVERIFY(calculatedProgress >= 0 && calculatedProgress <= 100);
}

void TestProjectDataModel::testStatusTransition()
{
    ProjectDataModel project;
    
    // 测试状态转换
    project.setStatus("未开始");
    QCOMPARE(project.getStatus(), QString("未开始"));
    
    project.setStatus("进行中");
    QCOMPARE(project.getStatus(), QString("进行中"));
    
    project.setStatus("已完成");
    QCOMPARE(project.getStatus(), QString("已完成"));
    
    // 测试无效状态
    project.setStatus("无效状态");
    // 应该保持上一个有效状态或设为默认状态
}

void TestProjectDataModel::testBudgetCalculation()
{
    ProjectDataModel project;
    
    project.setBudget(1000000);
    project.setActualCost(800000);
    
    // 计算预算使用率
    double usageRate = project.calculateBudgetUsage();
    QCOMPARE(usageRate, 80.0);
    
    // 计算剩余预算
    double remaining = project.calculateRemainingBudget();
    QCOMPARE(remaining, 200000.0);
    
    // 测试超预算情况
    project.setActualCost(1200000);
    usageRate = project.calculateBudgetUsage();
    QVERIFY(usageRate > 100.0);
}

void TestProjectDataModel::testDeadlineCheck()
{
    ProjectDataModel project;
    
    // 设置已过期的项目
    project.setEndDate(QDate(2020, 12, 31));
    QVERIFY(project.isOverdue());
    
    // 设置未来的项目
    project.setEndDate(QDate(2030, 12, 31));
    QVERIFY(!project.isOverdue());
    
    // 计算剩余天数
    project.setEndDate(QDate::currentDate().addDays(30));
    int daysRemaining = project.getDaysRemaining();
    QCOMPARE(daysRemaining, 30);
}

void TestProjectDataModel::testCustomerRelation()
{
    ProjectDataModel project;
    
    project.setCustomerId(1);
    project.setCustomerName("客户A");
    
    QCOMPARE(project.getCustomerId(), 1);
    QCOMPARE(project.getCustomerName(), QString("客户A"));
    
    // 测试客户信息关联
    project.setContactPerson("张三");
    project.setContactPhone("13800138000");
    
    QCOMPARE(project.getContactPerson(), QString("张三"));
    QCOMPARE(project.getContactPhone(), QString("13800138000"));
}

void TestProjectDataModel::testCategoryRelation()
{
    ProjectDataModel project;
    
    project.setCategoryId(1);
    project.setCategoryName("数据采集系统");
    
    QCOMPARE(project.getCategoryId(), 1);
    QCOMPARE(project.getCategoryName(), QString("数据采集系统"));
}

void TestProjectDataModel::testTimelineRelation()
{
    ProjectDataModel project;
    
    // 添加时间线节点
    project.addTimelineStep("项目立项", QDate(2024, 1, 1));
    project.addTimelineStep("需求分析", QDate(2024, 1, 15));
    project.addTimelineStep("方案设计", QDate(2024, 2, 1));
    
    QList<TimelineStep> timeline = project.getTimeline();
    QCOMPARE(timeline.size(), 3);
    
    // 验证时间线顺序
    QVERIFY(timeline[0].date <= timeline[1].date);
    QVERIFY(timeline[1].date <= timeline[2].date);
    
    // 获取当前阶段
    QString currentStep = project.getCurrentStep();
    QVERIFY(!currentStep.isEmpty());
}
