#ifndef TESTAPPLOGGER_H
#define TESTAPPLOGGER_H

#include <QObject>
#include <QtTest>
#include "AppLogger.h"

/**
 * @brief 日志系统单元测试
 */
class TestAppLogger : public QObject
{
    Q_OBJECT
    
private slots:
    void initTestCase();
    void cleanupTestCase();
    
    // 基本功能测试
    void testLoggerInitialization();
    void testLogLevels();
    void testLogFormatting();
    
    // 文件操作测试
    void testFileCreation();
    void testFileRotation();
    void testOldLogCleanup();
    
    // 多线程测试
    void testThreadSafety();
    
    // 输出控制测试
    void testConsoleOutputToggle();
    void testFileOutputToggle();
    
private:
    QString m_testLogDir;
};

#endif // TESTAPPLOGGER_H
