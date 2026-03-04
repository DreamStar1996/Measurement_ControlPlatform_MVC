#include "TestAppDBBase.h"
#include <QDir>
#include <QFile>

void TestAppDBBase::initTestCase()
{
    // 测试套件开始前执行一次
    qDebug() << "=== 开始数据库基础类测试 ===";
    
    m_testDbPath = TEST_DB_PATH;
    QDir().mkpath(m_testDbPath);
    
    m_dbBase = new App_DBBase();
}

void TestAppDBBase::cleanupTestCase()
{
    // 测试套件结束后执行一次
    delete m_dbBase;
    
    // 清理测试数据库
    QString dbFile = m_testDbPath + "/test.db";
    QFile::remove(dbFile);
    
    qDebug() << "=== 数据库基础类测试完成 ===";
}

void TestAppDBBase::init()
{
    // 每个测试用例前执行
    createTestTable();
}

void TestAppDBBase::cleanup()
{
    // 每个测试用例后执行
    dropTestTable();
}

void TestAppDBBase::createTestTable()
{
    QSqlQuery query;
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS test_table (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            age INTEGER,
            email TEXT,
            create_time DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    
    if (!query.exec(sql)) {
        qWarning() << "创建测试表失败:" << query.lastError().text();
    }
}

void TestAppDBBase::dropTestTable()
{
    QSqlQuery query;
    query.exec("DROP TABLE IF EXISTS test_table");
}

void TestAppDBBase::testDatabaseConnection()
{
    QString dbPath = m_testDbPath + "/test.db";
    bool result = m_dbBase->openDatabase(dbPath);
    
    QVERIFY2(result, "数据库连接应该成功");
    QVERIFY2(QSqlDatabase::database().isOpen(), "数据库应该处于打开状态");
}

void TestAppDBBase::testDatabaseReconnection()
{
    QString dbPath = m_testDbPath + "/test.db";
    
    // 首次连接
    m_dbBase->openDatabase(dbPath);
    QVERIFY(QSqlDatabase::database().isOpen());
    
    // 关闭
    m_dbBase->closeDatabase();
    QVERIFY(!QSqlDatabase::database().isOpen());
    
    // 重新连接
    m_dbBase->openDatabase(dbPath);
    QVERIFY(QSqlDatabase::database().isOpen());
}

void TestAppDBBase::testInvalidConnection()
{
    // 测试连接到无效路径
    QString invalidPath = "/invalid/path/test.db";
    bool result = m_dbBase->openDatabase(invalidPath);
    
    // 根据实现，可能成功也可能失败（SQLite会创建文件）
    // 这里主要验证不会崩溃
    Q_UNUSED(result);
}

void TestAppDBBase::testTableExists()
{
    bool exists = m_dbBase->tableExists("test_table");
    QVERIFY2(exists, "test_table应该存在");
    
    bool notExists = m_dbBase->tableExists("non_existent_table");
    QVERIFY2(!notExists, "non_existent_table不应该存在");
}

void TestAppDBBase::testGetTableNames()
{
    QStringList tables = m_dbBase->getTableNames();
    
    QVERIFY2(!tables.isEmpty(), "应该有表存在");
    QVERIFY2(tables.contains("test_table"), "应该包含test_table");
}

void TestAppDBBase::testGetTableColumns()
{
    QStringList columns = m_dbBase->getTableColumns("test_table");
    
    QVERIFY2(!columns.isEmpty(), "应该有列存在");
    QVERIFY2(columns.contains("id"), "应该包含id列");
    QVERIFY2(columns.contains("name"), "应该包含name列");
    QVERIFY2(columns.contains("age"), "应该包含age列");
}

void TestAppDBBase::testGetTableRowCount()
{
    // 初始应该为空
    int count = m_dbBase->getTableRowCount("test_table");
    QCOMPARE(count, 0);
    
    // 插入数据
    QSqlQuery query;
    query.exec("INSERT INTO test_table (name, age) VALUES ('Test', 25)");
    
    count = m_dbBase->getTableRowCount("test_table");
    QCOMPARE(count, 1);
}

void TestAppDBBase::testInsertRecord()
{
    QMap<QString, QVariant> data;
    data["name"] = "张三";
    data["age"] = 30;
    data["email"] = "zhangsan@example.com";
    
    bool result = m_dbBase->insertRecord("test_table", data);
    QVERIFY2(result, "插入记录应该成功");
    
    // 验证插入
    int count = m_dbBase->getTableRowCount("test_table");
    QCOMPARE(count, 1);
}

void TestAppDBBase::testUpdateRecord()
{
    // 先插入
    QMap<QString, QVariant> data;
    data["name"] = "李四";
    data["age"] = 25;
    m_dbBase->insertRecord("test_table", data);
    
    // 更新
    QMap<QString, QVariant> updateData;
    updateData["age"] = 26;
    
    bool result = m_dbBase->updateRecord("test_table", updateData, "name='李四'");
    QVERIFY2(result, "更新记录应该成功");
    
    // 验证更新
    QSqlQuery query;
    query.exec("SELECT age FROM test_table WHERE name='李四'");
    if (query.next()) {
        QCOMPARE(query.value(0).toInt(), 26);
    } else {
        QFAIL("未找到更新的记录");
    }
}

void TestAppDBBase::testDeleteRecord()
{
    // 先插入
    QMap<QString, QVariant> data;
    data["name"] = "王五";
    data["age"] = 28;
    m_dbBase->insertRecord("test_table", data);
    
    // 删除
    bool result = m_dbBase->deleteRecord("test_table", "name='王五'");
    QVERIFY2(result, "删除记录应该成功");
    
    // 验证删除
    int count = m_dbBase->getTableRowCount("test_table");
    QCOMPARE(count, 0);
}

void TestAppDBBase::testSelectRecords()
{
    // 插入测试数据
    QMap<QString, QVariant> data1;
    data1["name"] = "用户1";
    data1["age"] = 20;
    m_dbBase->insertRecord("test_table", data1);
    
    QMap<QString, QVariant> data2;
    data2["name"] = "用户2";
    data2["age"] = 30;
    m_dbBase->insertRecord("test_table", data2);
    
    // 查询
    QList<QMap<QString, QVariant>> results = m_dbBase->selectRecords("test_table");
    
    QCOMPARE(results.size(), 2);
    QCOMPARE(results[0]["name"].toString(), QString("用户1"));
}

void TestAppDBBase::testBatchInsert()
{
    QList<QMap<QString, QVariant>> dataList;
    
    for (int i = 0; i < 10; i++) {
        QMap<QString, QVariant> data;
        data["name"] = QString("用户%1").arg(i);
        data["age"] = 20 + i;
        dataList.append(data);
    }
    
    bool result = m_dbBase->batchInsert("test_table", dataList);
    QVERIFY2(result, "批量插入应该成功");
    
    int count = m_dbBase->getTableRowCount("test_table");
    QCOMPARE(count, 10);
}

void TestAppDBBase::testQueryWithCondition()
{
    // 插入测试数据
    for (int i = 0; i < 5; i++) {
        QMap<QString, QVariant> data;
        data["name"] = QString("用户%1").arg(i);
        data["age"] = 20 + i * 5;
        m_dbBase->insertRecord("test_table", data);
    }
    
    // 条件查询
    QString condition = "age > 25";
    QList<QMap<QString, QVariant>> results = m_dbBase->selectRecords("test_table", condition);
    
    QVERIFY(results.size() > 0);
    for (const auto &row : results) {
        QVERIFY(row["age"].toInt() > 25);
    }
}

void TestAppDBBase::testQueryWithPagination()
{
    // 插入20条数据
    for (int i = 0; i < 20; i++) {
        QMap<QString, QVariant> data;
        data["name"] = QString("用户%1").arg(i);
        data["age"] = 20 + i;
        m_dbBase->insertRecord("test_table", data);
    }
    
    // 分页查询：第1页，每页5条
    QList<QMap<QString, QVariant>> page1 = m_dbBase->selectRecords("test_table", "", 0, 5);
    QCOMPARE(page1.size(), 5);
    
    // 第2页
    QList<QMap<QString, QVariant>> page2 = m_dbBase->selectRecords("test_table", "", 5, 5);
    QCOMPARE(page2.size(), 5);
    
    // 验证数据不重复
    QVERIFY(page1[0]["id"] != page2[0]["id"]);
}

void TestAppDBBase::testQueryWithSorting()
{
    // 插入无序数据
    QMap<QString, QVariant> data1;
    data1["name"] = "C";
    data1["age"] = 30;
    m_dbBase->insertRecord("test_table", data1);
    
    QMap<QString, QVariant> data2;
    data2["name"] = "A";
    data2["age"] = 20;
    m_dbBase->insertRecord("test_table", data2);
    
    QMap<QString, QVariant> data3;
    data3["name"] = "B";
    data3["age"] = 25;
    m_dbBase->insertRecord("test_table", data3);
    
    // 按年龄排序
    QList<QMap<QString, QVariant>> results = m_dbBase->selectRecords("test_table", "", "age ASC");
    
    QCOMPARE(results[0]["age"].toInt(), 20);
    QCOMPARE(results[1]["age"].toInt(), 25);
    QCOMPARE(results[2]["age"].toInt(), 30);
}

void TestAppDBBase::testTransactionCommit()
{
    m_dbBase->beginTransaction();
    
    QMap<QString, QVariant> data;
    data["name"] = "事务测试";
    data["age"] = 30;
    m_dbBase->insertRecord("test_table", data);
    
    m_dbBase->commitTransaction();
    
    // 验证提交成功
    int count = m_dbBase->getTableRowCount("test_table");
    QCOMPARE(count, 1);
}

void TestAppDBBase::testTransactionRollback()
{
    m_dbBase->beginTransaction();
    
    QMap<QString, QVariant> data;
    data["name"] = "回滚测试";
    data["age"] = 30;
    m_dbBase->insertRecord("test_table", data);
    
    m_dbBase->rollbackTransaction();
    
    // 验证回滚成功
    int count = m_dbBase->getTableRowCount("test_table");
    QCOMPARE(count, 0);
}

void TestAppDBBase::testSqlInjectionPrevention()
{
    // 测试SQL注入防护
    QMap<QString, QVariant> data;
    data["name"] = "'; DROP TABLE test_table; --";
    data["age"] = 30;
    
    bool result = m_dbBase->insertRecord("test_table", data);
    QVERIFY(result);
    
    // 验证表仍然存在
    QVERIFY(m_dbBase->tableExists("test_table"));
}

void TestAppDBBase::testInvalidTableName()
{
    QMap<QString, QVariant> data;
    data["name"] = "测试";
    
    bool result = m_dbBase->insertRecord("non_existent_table", data);
    QVERIFY2(!result, "不存在的表操作应该失败");
}

void TestAppDBBase::testInvalidColumnName()
{
    QMap<QString, QVariant> data;
    data["invalid_column"] = "测试";
    
    bool result = m_dbBase->insertRecord("test_table", data);
    QVERIFY2(!result, "无效列名操作应该失败");
}
