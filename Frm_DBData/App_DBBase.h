#ifndef APP_DBBASE_H
#define APP_DBBASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDir>
#include <QSettings>

/**
 * @class App_DBBase
 * @brief 数据库基础配置类
 * 
 * 功能：
 * - 数据库配置参数管理
 * - SQLite数据库连接
 * - 配置文件读写
 */
class App_DBBase : public QObject
{
    Q_OBJECT

public:
    explicit App_DBBase(QObject *parent = nullptr);
    
    // 配置参数
    static QString ConfigFile;      // 配置文件名
    static QString LocalDbName;     // 本地数据库名称
    static int LeftWidth;           // 左侧宽度
    static int RightWidth;          // 右侧宽度
    static int RecordsPerPage;      // 每页记录数
    
    // 配置文件读写
    static void readConfig();
    static void writeConfig();
    
    // 数据库操作
    static bool startDatabase();
    static void closeDatabase();
    static QSqlDatabase getDatabase();
    static QSqlDatabase getDatabase(const QString &connName);
    
    // 辅助方法
    static QString getDbPath();
    static QString getLastError();
    static bool tableExists(const QString &tableName);
    static bool executeQuery(const QString &sql);
    static bool executeQuery(const QString &sql, QSqlQuery &query);

private:
    static QSqlDatabase database;
    static QString lastError;
};

#endif // APP_DBBASE_H
