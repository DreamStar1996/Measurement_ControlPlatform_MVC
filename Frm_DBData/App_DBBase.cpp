#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "App_DBBase.h"
#include <QDebug>
#include <QApplication>

// 初始化静态成员变量
QSqlDatabase App_DBBase::database;
QString App_DBBase::lastError = "";

// 初始化静态配置变量
QString App_DBBase::ConfigFile = "Measurement_ControlPlatform.ini";
QString App_DBBase::LocalDbName = "Measurement_ControlManager";
int App_DBBase::LeftWidth = 150;
int App_DBBase::RightWidth = 220;
int App_DBBase::RecordsPerPage = 30;

App_DBBase::App_DBBase(QObject *parent) : QObject(parent)
{
}

void App_DBBase::readConfig()
{
    QSettings set(ConfigFile, QSettings::IniFormat);
    
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
    set.setIniCodec("utf-8");
#endif
    
    set.beginGroup("App_DBBase");
    LeftWidth = set.value("LeftWidth", LeftWidth).toInt();
    RightWidth = set.value("RightWidth", RightWidth).toInt();
    set.endGroup();
    
    set.beginGroup("SQLiteDbConfig");
    LocalDbName = set.value("LocalDbName", LocalDbName).toString();
    RecordsPerPage = set.value("RecordsPerPage", RecordsPerPage).toInt();
    set.endGroup();
    
    qInfo() << "App_DBBase: 配置文件读取完成";
}

void App_DBBase::writeConfig()
{
    QSettings set(ConfigFile, QSettings::IniFormat);
    
#if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
    set.setIniCodec("utf-8");
#endif
    
    set.beginGroup("App_DBBase");
    set.setValue("LeftWidth", LeftWidth);
    set.setValue("RightWidth", RightWidth);
    set.endGroup();
    
    set.beginGroup("SQLiteDbConfig");
    set.setValue("LocalDbName", LocalDbName);
    set.setValue("RecordsPerPage", RecordsPerPage);
    set.endGroup();
    
    qInfo() << "App_DBBase: 配置文件已保存";
}

QString App_DBBase::getDbPath()
{
    QDir currentDir(QDir::currentPath());
    return currentDir.absoluteFilePath("db/" + LocalDbName + ".db");
}

bool App_DBBase::startDatabase()
{
    QDir currentDir(QDir::currentPath());
    
    // 检查db目录是否存在
    if (!currentDir.exists("db")) {
        qWarning() << "App_DBBase: 未找到db文件夹，正在创建...";
        if (!currentDir.mkdir("db")) {
            lastError = "无法创建db文件夹";
            qCritical() << "App_DBBase:" << lastError;
            return false;
        }
    }
    
    QString dbPath = getDbPath();
    
    // 添加SQLite数据库驱动
    database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName(dbPath);
    
    if (!database.open()) {
        lastError = database.lastError().text();
        qCritical() << "App_DBBase: 无法打开数据库:" << lastError;
        return false;
    }
    
    qInfo() << "App_DBBase: SQLite数据库连接成功，路径:" << dbPath;
    return true;
}

QSqlDatabase App_DBBase::getDatabase()
{
    return database;
}

QSqlDatabase App_DBBase::getDatabase(const QString &connName)
{
    QString connectionName = connName.isEmpty() ? "default_connection" : connName;
    
    if (QSqlDatabase::contains(connectionName)) {
        QSqlDatabase db = QSqlDatabase::database(connectionName);
        // 确保已有连接是打开状态
        if (!db.isOpen()) {
            if (!db.open()) {
                lastError = db.lastError().text();
                qCritical() << "App_DBBase: 无法重新打开数据库连接" << connectionName << ":" << lastError;
            }
        }
        return db;
    } else {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connectionName);
        db.setDatabaseName(getDbPath());
        // 打开新创建的数据库连接
        if (!db.open()) {
            lastError = db.lastError().text();
            qCritical() << "App_DBBase: 无法打开数据库连接" << connectionName << ":" << lastError;
        } else {
            qInfo() << "App_DBBase: 数据库连接" << connectionName << "已成功打开";
        }
        return db;
    }
}

void App_DBBase::closeDatabase()
{
    if (database.isOpen()) {
        QString connectionName = database.connectionName();
        database.close();
        QSqlDatabase::removeDatabase(connectionName);
        qInfo() << "App_DBBase: 数据库连接已关闭";
    }
}

bool App_DBBase::executeQuery(const QString &sql)
{
    if (!database.isOpen()) {
        lastError = "数据库未连接";
        qCritical() << "App_DBBase:" << lastError;
        return false;
    }
    
    QSqlQuery query(database);
    if (!query.exec(sql)) {
        lastError = query.lastError().text();
        qCritical() << "App_DBBase: SQL执行错误:" << lastError;
        return false;
    }
    
    return true;
}

bool App_DBBase::executeQuery(const QString &sql, QSqlQuery &query)
{
    if (!database.isOpen()) {
        lastError = "数据库未连接";
        qCritical() << "App_DBBase:" << lastError;
        return false;
    }
    
    query = QSqlQuery(database);
    if (!query.exec(sql)) {
        lastError = query.lastError().text();
        qCritical() << "App_DBBase: SQL执行错误:" << lastError;
        return false;
    }
    
    return true;
}

QString App_DBBase::getLastError()
{
    return lastError;
}

bool App_DBBase::tableExists(const QString &tableName)
{
    if (!database.isOpen()) {
        return false;
    }
    return database.tables().contains(tableName);
}
