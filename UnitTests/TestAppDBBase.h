#ifndef TESTAPPDBBASE_H
#define TESTAPPDBBASE_H

#include <QObject>
#include <QtTest>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include "App_DBBase.h"

/**
 * @brief 数据库基础类单元测试
 * @details 测试数据库连接、表操作、CRUD等基本功能
 */
class TestAppDBBase : public QObject
{
    Q_OBJECT
    
private slots:
    // 测试初始化和清理
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    // 数据库连接测试
    void testDatabaseConnection();
    void testDatabaseReconnection();
    void testInvalidConnection();
    
    // 表操作测试
    void testTableExists();
    void testGetTableNames();
    void testGetTableColumns();
    void testGetTableRowCount();
    
    // CRUD操作测试
    void testInsertRecord();
    void testUpdateRecord();
    void testDeleteRecord();
    void testSelectRecords();
    void testBatchInsert();
    
    // 查询测试
    void testQueryWithCondition();
    void testQueryWithPagination();
    void testQueryWithSorting();
    
    // 事务测试
    void testTransactionCommit();
    void testTransactionRollback();
    
    // 错误处理测试
    void testSqlInjectionPrevention();
    void testInvalidTableName();
    void testInvalidColumnName();
    
private:
    App_DBBase *m_dbBase;
    QString m_testDbPath;
    
    void createTestTable();
    void dropTestTable();
};

#endif // TESTAPPDBBASE_H
