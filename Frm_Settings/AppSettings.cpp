#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file AppSettings.cpp
 * @brief 全局应用配置管理类实现
 */

#include "AppSettings.h"
#include <QCoreApplication>
#include <QDir>
#include <QDebug>

AppSettings* AppSettings::m_instance = nullptr;

AppSettings* AppSettings::instance()
{
    if (!m_instance) {
        m_instance = new AppSettings();
    }
    return m_instance;
}

AppSettings::AppSettings(QObject *parent)
    : QObject(parent)
    , m_settings(nullptr)
    , m_darkMode(false)
    , m_primaryColorIndex(0)
    , m_fontSize(10)
    , m_startMaximized(true)
    , m_showWelcome(true)
    , m_rememberWindowPos(true)
    , m_messageDuration(3)
    , m_autoRefresh(true)
    , m_refreshInterval(30)
    , m_autoSave(false)
    , m_autoSaveInterval(5)
{
    // 配置文件存放在应用程序目录下
    QString configPath = QCoreApplication::applicationDirPath() + "/config/settings.ini";
    
    // 确保目录存在
    QDir dir(QCoreApplication::applicationDirPath());
    if (!dir.exists("config")) {
        dir.mkdir("config");
    }
    
    m_settings = new QSettings(configPath, QSettings::IniFormat, this);
    m_settings->setIniCodec("UTF-8");
    
    qDebug() << "配置文件路径:" << configPath;
    
    load();
}

AppSettings::~AppSettings()
{
    save();
}

QString AppSettings::configFilePath() const
{
    return m_settings->fileName();
}

// ==================== 外观设置 ====================

bool AppSettings::isDarkMode() const { return m_darkMode; }
void AppSettings::setDarkMode(bool dark) { m_darkMode = dark; }

int AppSettings::primaryColorIndex() const { return m_primaryColorIndex; }
void AppSettings::setPrimaryColorIndex(int index) { m_primaryColorIndex = index; }

int AppSettings::fontSize() const { return m_fontSize; }
void AppSettings::setFontSize(int size) 
{ 
    if (m_fontSize != size) {
        m_fontSize = size;
        emit fontSizeChanged(size);
    }
}

// ==================== 常规设置 ====================

bool AppSettings::startMaximized() const { return m_startMaximized; }
void AppSettings::setStartMaximized(bool maximized) { m_startMaximized = maximized; }

bool AppSettings::showWelcome() const { return m_showWelcome; }
void AppSettings::setShowWelcome(bool show) { m_showWelcome = show; }

bool AppSettings::rememberWindowPos() const { return m_rememberWindowPos; }
void AppSettings::setRememberWindowPos(bool remember) { m_rememberWindowPos = remember; }

int AppSettings::messageDuration() const { return m_messageDuration; }
void AppSettings::setMessageDuration(int seconds) 
{ 
    if (m_messageDuration != seconds) {
        m_messageDuration = seconds;
        emit messageDurationChanged(seconds * 1000);
    }
}

QByteArray AppSettings::windowGeometry() const
{
    return m_settings->value("Window/Geometry").toByteArray();
}

void AppSettings::setWindowGeometry(const QByteArray &geometry)
{
    m_settings->setValue("Window/Geometry", geometry);
}

// ==================== 数据设置 ====================

bool AppSettings::autoRefresh() const { return m_autoRefresh; }
void AppSettings::setAutoRefresh(bool enable) 
{ 
    if (m_autoRefresh != enable) {
        m_autoRefresh = enable;
        emit autoRefreshChanged(enable);
    }
}

int AppSettings::refreshInterval() const { return m_refreshInterval; }
void AppSettings::setRefreshInterval(int seconds) 
{ 
    if (m_refreshInterval != seconds) {
        m_refreshInterval = seconds;
        emit refreshIntervalChanged(seconds * 1000);
    }
}

bool AppSettings::autoSave() const { return m_autoSave; }
void AppSettings::setAutoSave(bool enable) 
{ 
    if (m_autoSave != enable) {
        m_autoSave = enable;
        emit autoSaveChanged(enable);
    }
}

int AppSettings::autoSaveInterval() const { return m_autoSaveInterval; }
void AppSettings::setAutoSaveInterval(int minutes) { m_autoSaveInterval = minutes; }

// ==================== 保存/加载 ====================

void AppSettings::save()
{
    qDebug() << "保存配置到:" << m_settings->fileName();
    
    // 外观
    m_settings->setValue("Appearance/DarkMode", m_darkMode);
    m_settings->setValue("Appearance/PrimaryColorIndex", m_primaryColorIndex);
    m_settings->setValue("Appearance/FontSize", m_fontSize);
    
    // 常规
    m_settings->setValue("General/StartMaximized", m_startMaximized);
    m_settings->setValue("General/ShowWelcome", m_showWelcome);
    m_settings->setValue("General/RememberWindowPos", m_rememberWindowPos);
    m_settings->setValue("General/MessageDuration", m_messageDuration);
    
    // 数据
    m_settings->setValue("Data/AutoRefresh", m_autoRefresh);
    m_settings->setValue("Data/RefreshInterval", m_refreshInterval);
    m_settings->setValue("Data/AutoSave", m_autoSave);
    m_settings->setValue("Data/AutoSaveInterval", m_autoSaveInterval);
    
    m_settings->sync();
    
    emit settingsChanged();
    
    qDebug() << "配置已保存";
}

void AppSettings::load()
{
    qDebug() << "加载配置从:" << m_settings->fileName();
    
    // 外观
    m_darkMode = m_settings->value("Appearance/DarkMode", false).toBool();
    m_primaryColorIndex = m_settings->value("Appearance/PrimaryColorIndex", 0).toInt();
    m_fontSize = m_settings->value("Appearance/FontSize", 10).toInt();
    
    // 常规 - 默认启动最大化
    m_startMaximized = m_settings->value("General/StartMaximized", true).toBool();
    m_showWelcome = m_settings->value("General/ShowWelcome", true).toBool();
    m_rememberWindowPos = m_settings->value("General/RememberWindowPos", true).toBool();
    m_messageDuration = m_settings->value("General/MessageDuration", 3).toInt();
    
    // 数据
    m_autoRefresh = m_settings->value("Data/AutoRefresh", true).toBool();
    m_refreshInterval = m_settings->value("Data/RefreshInterval", 30).toInt();
    m_autoSave = m_settings->value("Data/AutoSave", false).toBool();
    m_autoSaveInterval = m_settings->value("Data/AutoSaveInterval", 5).toInt();
    
    qDebug() << "配置已加载 - 最大化:" << m_startMaximized 
             << "消息时长:" << m_messageDuration 
             << "刷新间隔:" << m_refreshInterval;
}

void AppSettings::resetToDefault()
{
    m_darkMode = false;
    m_primaryColorIndex = 0;
    m_fontSize = 10;
    m_startMaximized = true;
    m_showWelcome = true;
    m_rememberWindowPos = true;
    m_messageDuration = 3;
    m_autoRefresh = true;
    m_refreshInterval = 30;
    m_autoSave = false;
    m_autoSaveInterval = 5;
    
    save();
}
