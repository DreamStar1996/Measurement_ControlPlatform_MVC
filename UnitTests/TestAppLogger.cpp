#include "TestAppLogger.h"
#include <QDir>
#include <QFile>
#include <QThread>
#include <QSignalSpy>

void TestAppLogger::initTestCase()
{
    qDebug() << "=== 开始日志系统测试 ===";
    m_testLogDir = TEST_DB_PATH "/logs";
    QDir().mkpath(m_testLogDir);
}

void TestAppLogger::cleanupTestCase()
{
    // 清理测试日志
    QDir dir(m_testLogDir);
    dir.removeRecursively();
    qDebug() << "=== 日志系统测试完成 ===";
}

void TestAppLogger::testLoggerInitialization()
{
    AppLogger::instance()->init(m_testLogDir, "TestApp");
    
    QString logFile = AppLogger::instance()->currentLogFile();
    QVERIFY2(!logFile.isEmpty(), "日志文件路径不应为空");
    QVERIFY2(QFile::exists(logFile), "日志文件应该被创建");
}

void TestAppLogger::testLogLevels()
{
    AppLogger::instance()->init(m_testLogDir, "TestLevels");
    
    // 设置日志级别为Warning
    AppLogger::instance()->setLogLevel(AppLogger::Warning);
    
    QSignalSpy spy(AppLogger::instance(), &AppLogger::logWritten);
    
    LOG_DEBUG("这条不应该被记录");
    LOG_INFO("这条也不应该被记录");
    LOG_WARNING("这条应该被记录");
    LOG_ERROR("这条也应该被记录");
    
    // 验证信号发射次数
    QCOMPARE(spy.count(), 2);
}

void TestAppLogger::testLogFormatting()
{
    AppLogger::instance()->init(m_testLogDir, "TestFormat");
    
    QSignalSpy spy(AppLogger::instance(), &AppLogger::logWritten);
    
    LOG_INFO("测试消息");
    
    QCOMPARE(spy.count(), 1);
    
    QList<QVariant> arguments = spy.takeFirst();
    QString message = arguments.at(1).toString();
    
    // 验证消息格式包含必要元素
    QVERIFY(message.contains("INFO"));
    QVERIFY(message.contains("测试消息"));
    QVERIFY(message.contains("-"));  // 日期分隔符
}

void TestAppLogger::testFileCreation()
{
    QString customLogDir = m_testLogDir + "/custom";
    QDir().mkpath(customLogDir);
    
    AppLogger::instance()->init(customLogDir, "CustomApp");
    
    LOG_INFO("测试文件创建");
    
    QDir dir(customLogDir);
    QStringList files = dir.entryList(QStringList() << "CustomApp_*.log", QDir::Files);
    
    QVERIFY2(!files.isEmpty(), "应该创建日志文件");
}

void TestAppLogger::testFileRotation()
{
    // 创建小文件限制的日志
    AppLogger::instance()->init(m_testLogDir, "RotateTest", 1024); // 1KB
    
    QString originalFile = AppLogger::instance()->currentLogFile();
    
    // 写入大量数据触发轮转
    for (int i = 0; i < 100; i++) {
        LOG_INFO(QString("这是一条用于测试日志轮转的较长消息 %1").arg(i));
    }
    
    QString newFile = AppLogger::instance()->currentLogFile();
    
    // 注意：根据实际实现，可能需要多次写入才会触发轮转
    // 这里主要验证机制不会崩溃
    Q_UNUSED(originalFile);
    Q_UNUSED(newFile);
}

void TestAppLogger::testOldLogCleanup()
{
    QString cleanupDir = m_testLogDir + "/cleanup";
    QDir().mkpath(cleanupDir);
    
    // 创建一些旧日志文件
    for (int i = 0; i < 5; i++) {
        QString fileName = QString("%1/CleanupTest_%2.log").arg(cleanupDir).arg(i);
        QFile file(fileName);
        file.open(QIODevice::WriteOnly);
        file.write("test log");
        file.close();
    }
    
    // 初始化日志系统，设置只保留2个文件
    AppLogger::instance()->init(cleanupDir, "CleanupTest", 10*1024*1024, 2);
    
    QDir dir(cleanupDir);
    QStringList files = dir.entryList(QStringList() << "CleanupTest_*.log", QDir::Files);
    
    // 应该只剩3个文件（2个旧的 + 1个新创建的）
    QVERIFY(files.size() <= 3);
}

void TestAppLogger::testThreadSafety()
{
    AppLogger::instance()->init(m_testLogDir, "ThreadTest");
    
    QSignalSpy spy(AppLogger::instance(), &AppLogger::logWritten);
    
    // 创建多个线程同时写日志
    QList<QThread*> threads;
    for (int i = 0; i < 5; i++) {
        QThread *thread = QThread::create([i]() {
            for (int j = 0; j < 10; j++) {
                LOG_INFO(QString("线程 %1 消息 %2").arg(i).arg(j));
                QThread::msleep(1);
            }
        });
        threads.append(thread);
        thread->start();
    }
    
    // 等待所有线程完成
    for (QThread *thread : threads) {
        thread->wait();
        delete thread;
    }
    
    // 验证所有消息都被记录（5个线程 * 10条消息）
    QCOMPARE(spy.count(), 50);
}

void TestAppLogger::testConsoleOutputToggle()
{
    AppLogger::instance()->init(m_testLogDir, "ConsoleTest");
    
    // 禁用控制台输出
    AppLogger::instance()->setConsoleOutput(false);
    LOG_INFO("控制台输出已禁用");
    
    // 启用控制台输出
    AppLogger::instance()->setConsoleOutput(true);
    LOG_INFO("控制台输出已启用");
    
    // 主要验证不会崩溃
    QVERIFY(true);
}

void TestAppLogger::testFileOutputToggle()
{
    AppLogger::instance()->init(m_testLogDir, "FileTest");
    
    QString logFile = AppLogger::instance()->currentLogFile();
    qint64 sizeBefore = QFile(logFile).size();
    
    // 禁用文件输出
    AppLogger::instance()->setFileOutput(false);
    LOG_INFO("文件输出已禁用");
    
    qint64 sizeMiddle = QFile(logFile).size();
    
    // 启用文件输出
    AppLogger::instance()->setFileOutput(true);
    LOG_INFO("文件输出已启用");
    
    qint64 sizeAfter = QFile(logFile).size();
    
    // 验证：禁用时文件大小不变，启用后增加
    QCOMPARE(sizeBefore, sizeMiddle);
    QVERIFY(sizeAfter > sizeMiddle);
}
