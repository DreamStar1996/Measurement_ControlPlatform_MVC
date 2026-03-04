#ifndef TESTPROJECTDATAMODEL_H
#define TESTPROJECTDATAMODEL_H

#include <QObject>
#include <QtTest>

/**
 * @brief 项目数据模型单元测试
 */
class TestProjectDataModel : public QObject
{
    Q_OBJECT
    
private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    // 数据验证测试
    void testProjectDataValidation();
    void testRequiredFields();
    void testDataTypeValidation();
    void testDateValidation();
    
    // 业务逻辑测试
    void testProgressCalculation();
    void testStatusTransition();
    void testBudgetCalculation();
    void testDeadlineCheck();
    
    // 数据关联测试
    void testCustomerRelation();
    void testCategoryRelation();
    void testTimelineRelation();
};

#endif // TESTPROJECTDATAMODEL_H
