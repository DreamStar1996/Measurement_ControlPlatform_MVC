#ifndef APPLOGGER_H
#define APPLOGGER_H

#include <QObject>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QMutex>
#include <QDir>
#include <QDebug>

/**
 * @brief 应用程序日志系统
 * @details 提供统一的日志记录功能，支持多级别日志、文件轮转、线程安全
 * @version 1.0.0
 * 
 * 使用方法:
 * @code
 * // 初始化日志系统
 * AppLogger::instance()->init("logs", "CeKong");
 * 
 * // 记录日志
 * LOG_DEBUG("调试信息");
 * LOG_INFO("普通信息");
 * LOG_WARNING("警告信息");
 * LOG_ERROR("错误信息");
 * LOG_CRITICAL("严重错误");
 * @endcode
 */
class AppLogger : public QObject
{
    Q_OBJECT
    
public:
    /**
     * @brief 日志级别枚举
     */
    enum LogLevel {
        Debug = 0,      ///< 调试信息
        Info,           ///< 普通信息
        Warning,        ///< 警告信息
        Error,          ///< 错误信息
        Critical        ///< 严重错误
    };
    
    /**
     * @brief 获取单例实例
     */
    static AppLogger* instance();
    
    /**
     * @brief 初始化日志系统
     * @param logDir 日志文件目录
     * @param appName 应用程序名称
     * @param maxFileSize 单个日志文件最大大小（字节），默认10MB
     * @param maxFiles 保留的日志文件数量，默认30个
     */
    void init(const QString &logDir = "logs", 
              const QString &appName = "App",
              qint64 maxFileSize = 10 * 1024 * 1024,
              int maxFiles = 30);
    
    /**
     * @brief 设置日志级别
     * @param level 最低记录级别
     */
    void setLogLevel(LogLevel level);
    
    /**
     * @brief 写入日志
     * @param level 日志级别
     * @param message 日志消息
     * @param file 源文件名
     * @param line 行号
     * @param function 函数名
     */
    void log(LogLevel level, 
             const QString &message,
             const char *file = nullptr,
             int line = 0,
             const char *function = nullptr);
    
    /**
     * @brief 清理旧日志文件
     */
    void cleanOldLogs();
    
    /**
     * @brief 启用/禁用控制台输出
     */
    void setConsoleOutput(bool enabled) { m_consoleOutput = enabled; }
    
    /**
     * @brief 启用/禁用文件输出
     */
    void setFileOutput(bool enabled) { m_fileOutput = enabled; }
    
    /**
     * @brief 获取当前日志文件路径
     */
    QString currentLogFile() const { return m_currentLogFile; }
    
signals:
    /**
     * @brief 日志写入信号
     * @param level 日志级别
     * @param message 格式化后的日志消息
     */
    void logWritten(LogLevel level, const QString &message);
    
private:
    explicit AppLogger(QObject *parent = nullptr);
    ~AppLogger();
    
    // 禁用拷贝
    AppLogger(const AppLogger&) = delete;
    AppLogger& operator=(const AppLogger&) = delete;
    
    /**
     * @brief 检查并轮转日志文件
     */
    void rotateLogFile();
    
    /**
     * @brief 格式化日志消息
     */
    QString formatMessage(LogLevel level,
                         const QString &message,
                         const char *file,
                         int line,
                         const char *function);
    
    /**
     * @brief 获取日志级别字符串
     */
    QString levelToString(LogLevel level);
    
    /**
     * @brief 获取日志级别颜色（控制台）
     */
    QString levelToColor(LogLevel level);
    
    static AppLogger *m_instance;      ///< 单例实例
    static QMutex m_mutex;             ///< 线程互斥锁
    
    QString m_logDir;                  ///< 日志目录
    QString m_appName;                 ///< 应用名称
    QString m_currentLogFile;          ///< 当前日志文件
    QFile m_logFile;                   ///< 日志文件对象
    QTextStream m_logStream;           ///< 日志流
    
    LogLevel m_logLevel;               ///< 最低日志级别
    qint64 m_maxFileSize;              ///< 最大文件大小
    int m_maxFiles;                    ///< 最大文件数量
    
    bool m_consoleOutput;              ///< 是否输出到控制台
    bool m_fileOutput;                 ///< 是否输出到文件
    bool m_initialized;                ///< 是否已初始化
};

// 便捷宏定义
#define LOG_DEBUG(msg) \
    AppLogger::instance()->log(AppLogger::Debug, msg, __FILE__, __LINE__, Q_FUNC_INFO)

#define LOG_INFO(msg) \
    AppLogger::instance()->log(AppLogger::Info, msg, __FILE__, __LINE__, Q_FUNC_INFO)

#define LOG_WARNING(msg) \
    AppLogger::instance()->log(AppLogger::Warning, msg, __FILE__, __LINE__, Q_FUNC_INFO)

#define LOG_ERROR(msg) \
    AppLogger::instance()->log(AppLogger::Error, msg, __FILE__, __LINE__, Q_FUNC_INFO)

#define LOG_CRITICAL(msg) \
    AppLogger::instance()->log(AppLogger::Critical, msg, __FILE__, __LINE__, Q_FUNC_INFO)

// 格式化日志宏
#define LOG_DEBUG_F(fmt, ...) \
    LOG_DEBUG(QString::asprintf(fmt, ##__VA_ARGS__))

#define LOG_INFO_F(fmt, ...) \
    LOG_INFO(QString::asprintf(fmt, ##__VA_ARGS__))

#define LOG_WARNING_F(fmt, ...) \
    LOG_WARNING(QString::asprintf(fmt, ##__VA_ARGS__))

#define LOG_ERROR_F(fmt, ...) \
    LOG_ERROR(QString::asprintf(fmt, ##__VA_ARGS__))

#define LOG_CRITICAL_F(fmt, ...) \
    LOG_CRITICAL(QString::asprintf(fmt, ##__VA_ARGS__))

#endif // APPLOGGER_H
