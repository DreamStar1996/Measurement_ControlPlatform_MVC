#ifndef APPSETTINGS_H
#define APPSETTINGS_H

/**
 * @file AppSettings.h
 * @brief 全局应用配置管理类（单例模式）
 * 
 * 负责：
 * 1. 读写ini配置文件
 * 2. 提供全局配置访问接口
 * 3. 发射配置变化信号
 */

#include <QObject>
#include <QSettings>
#include <QString>

class AppSettings : public QObject
{
    Q_OBJECT

public:
    static AppSettings* instance();
    
    // 配置文件路径
    QString configFilePath() const;
    
    // 外观设置
    bool isDarkMode() const;
    void setDarkMode(bool dark);
    int primaryColorIndex() const;
    void setPrimaryColorIndex(int index);
    int fontSize() const;
    void setFontSize(int size);
    
    // 常规设置
    bool startMaximized() const;
    void setStartMaximized(bool maximized);
    bool showWelcome() const;
    void setShowWelcome(bool show);
    bool rememberWindowPos() const;
    void setRememberWindowPos(bool remember);
    int messageDuration() const;  // 秒
    void setMessageDuration(int seconds);
    
    // 窗口位置
    QByteArray windowGeometry() const;
    void setWindowGeometry(const QByteArray &geometry);
    
    // 数据设置
    bool autoRefresh() const;
    void setAutoRefresh(bool enable);
    int refreshInterval() const;  // 秒
    void setRefreshInterval(int seconds);
    bool autoSave() const;
    void setAutoSave(bool enable);
    int autoSaveInterval() const;  // 分钟
    void setAutoSaveInterval(int minutes);
    
    // 保存/加载
    void save();
    void load();
    void resetToDefault();

signals:
    void settingsChanged();
    void fontSizeChanged(int size);
    void messageDurationChanged(int msec);
    void refreshIntervalChanged(int msec);
    void autoRefreshChanged(bool enabled);
    void autoSaveChanged(bool enabled);

private:
    explicit AppSettings(QObject *parent = nullptr);
    ~AppSettings();
    
    static AppSettings *m_instance;
    QSettings *m_settings;
    
    // 缓存值
    bool m_darkMode;
    int m_primaryColorIndex;
    int m_fontSize;
    bool m_startMaximized;
    bool m_showWelcome;
    bool m_rememberWindowPos;
    int m_messageDuration;
    bool m_autoRefresh;
    int m_refreshInterval;
    bool m_autoSave;
    int m_autoSaveInterval;
};

// 便捷宏
#define appSettings AppSettings::instance()

#endif // APPSETTINGS_H
