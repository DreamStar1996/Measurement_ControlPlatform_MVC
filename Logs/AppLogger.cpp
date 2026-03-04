#include "AppLogger.h"
#include <QFileInfo>
#include <QCoreApplication>
#include <iostream>

AppLogger* AppLogger::m_instance = nullptr;
QMutex AppLogger::m_mutex;

AppLogger::AppLogger(QObject *parent)
    : QObject(parent)
    , m_logLevel(Info)
    , m_maxFileSize(10 * 1024 * 1024)  // 10MB
    , m_maxFiles(30)
    , m_consoleOutput(true)
    , m_fileOutput(true)
    , m_initialized(false)
{
}

AppLogger::~AppLogger()
{
    if (m_logFile.isOpen()) {
        m_logStream.flush();
        m_logFile.close();
    }
}

AppLogger* AppLogger::instance()
{
    if (m_instance == nullptr) {
        QMutexLocker locker(&m_mutex);
        if (m_instance == nullptr) {
            m_instance = new AppLogger();
        }
    }
    return m_instance;
}

void AppLogger::init(const QString &logDir, const QString &appName, qint64 maxFileSize, int maxFiles)
{
    QMutexLocker locker(&m_mutex);
    
    m_logDir = logDir;
    m_appName = appName;
    m_maxFileSize = maxFileSize;
    m_maxFiles = maxFiles;
    
    // 创建日志目录
    QDir dir;
    if (!dir.exists(m_logDir)) {
        dir.mkpath(m_logDir);
    }
    
    // 生成日志文件名
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    m_currentLogFile = QString("%1/%2_%3.log").arg(m_logDir).arg(m_appName).arg(timestamp);
    
    // 打开日志文件
    m_logFile.setFileName(m_currentLogFile);
    if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        m_logStream.setDevice(&m_logFile);
        m_logStream.setCodec("UTF-8");
        m_initialized = true;
        
        // 写入日志头
        QString header = QString("=").repeated(80);
        m_logStream << header << "\n";
        m_logStream << QString("%1 日志系统启动").arg(m_appName) << "\n";
        m_logStream << "时间: " << QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss") << "\n";
        m_logStream << "版本: " << QCoreApplication::applicationVersion() << "\n";
        m_logStream << header << "\n\n";
        m_logStream.flush();
        
        qDebug() << "[AppLogger] 日志系统初始化成功:" << m_currentLogFile;
    } else {
        qWarning() << "[AppLogger] 无法打开日志文件:" << m_currentLogFile;
    }
    
    // 清理旧日志
    cleanOldLogs();
}

void AppLogger::setLogLevel(LogLevel level)
{
    m_logLevel = level;
}

void AppLogger::log(LogLevel level, const QString &message, const char *file, int line, const char *function)
{
    // 检查日志级别
    if (level < m_logLevel) {
        return;
    }
    
    QMutexLocker locker(&m_mutex);
    
    // 格式化消息
    QString formattedMsg = formatMessage(level, message, file, line, function);
    
    // 输出到控制台
    if (m_consoleOutput) {
        QString colorMsg = QString("%1%2\033[0m")
            .arg(levelToColor(level))
            .arg(formattedMsg);
        std::cout << colorMsg.toStdString() << std::endl;
    }
    
    // 输出到文件
    if (m_fileOutput && m_initialized) {
        // 检查文件大小，必要时轮转
        rotateLogFile();
        
        m_logStream << formattedMsg << "\n";
        m_logStream.flush();
    }
    
    // 发送信号
    emit logWritten(level, formattedMsg);
}

void AppLogger::rotateLogFile()
{
    if (!m_logFile.isOpen()) {
        return;
    }
    
    QFileInfo fileInfo(m_logFile);
    if (fileInfo.size() >= m_maxFileSize) {
        // 关闭当前文件
        m_logStream.flush();
        m_logFile.close();
        
        // 生成新文件名
        QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
        m_currentLogFile = QString("%1/%2_%3.log").arg(m_logDir).arg(m_appName).arg(timestamp);
        
        // 打开新文件
        m_logFile.setFileName(m_currentLogFile);
        if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            m_logStream.setDevice(&m_logFile);
            qDebug() << "[AppLogger] 日志文件轮转:" << m_currentLogFile;
        }
    }
}

void AppLogger::cleanOldLogs()
{
    QDir dir(m_logDir);
    QStringList filters;
    filters << QString("%1_*.log").arg(m_appName);
    
    QFileInfoList fileList = dir.entryInfoList(filters, QDir::Files, QDir::Time);
    
    // 删除超过数量限制的旧文件
    while (fileList.size() > m_maxFiles) {
        QFileInfo oldestFile = fileList.takeLast();
        if (QFile::remove(oldestFile.absoluteFilePath())) {
            qDebug() << "[AppLogger] 删除旧日志:" << oldestFile.fileName();
        }
    }
}

QString AppLogger::formatMessage(LogLevel level, const QString &message, 
                                 const char *file, int line, const char *function)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    QString levelStr = levelToString(level);
    
    // 提取文件名（去除路径）
    QString fileName;
    if (file) {
        fileName = QFileInfo(file).fileName();
    }
    
    // 提取函数名（简化）
    QString funcName;
    if (function) {
        funcName = QString(function);
        // 简化Qt函数名: "void MainWindow::onButtonClicked()" -> "onButtonClicked"
        int idx1 = funcName.indexOf("::");
        int idx2 = funcName.indexOf("(");
        if (idx1 > 0 && idx2 > idx1) {
            funcName = funcName.mid(idx1 + 2, idx2 - idx1 - 2);
        }
    }
    
    // 格式化消息
    QString result = QString("[%1] [%2] %3")
        .arg(timestamp)
        .arg(levelStr, -8)  // 左对齐，宽度8
        .arg(message);
    
    // 添加位置信息（Debug级别时）
    if (level == Debug && !fileName.isEmpty()) {
        result += QString(" [%1:%2 %3]").arg(fileName).arg(line).arg(funcName);
    }
    
    return result;
}

QString AppLogger::levelToString(LogLevel level)
{
    switch (level) {
        case Debug:    return "DEBUG";
        case Info:     return "INFO";
        case Warning:  return "WARNING";
        case Error:    return "ERROR";
        case Critical: return "CRITICAL";
        default:       return "UNKNOWN";
    }
}

QString AppLogger::levelToColor(LogLevel level)
{
    switch (level) {
        case Debug:    return "\033[36m";  // 青色
        case Info:     return "\033[32m";  // 绿色
        case Warning:  return "\033[33m";  // 黄色
        case Error:    return "\033[31m";  // 红色
        case Critical: return "\033[35m";  // 紫色
        default:       return "\033[0m";   // 默认
    }
}
