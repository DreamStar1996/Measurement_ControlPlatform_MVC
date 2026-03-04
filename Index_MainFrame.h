#ifndef INDEX_MAINFRAME_H
#define INDEX_MAINFRAME_H

#include <QMainWindow>
#include <QLabel>
#include <QTimer>
#include <QMap>
#include "ElaTheme.h"

class Frm_MenuBar;
class ElaTabWidget;

namespace Ui { class Index_MainFrame; }

/**
 * @brief 主窗口框架类
 * @details 负责应用程序的主界面布局、导航、标签页管理等核心功能
 * @version 1.0.2 - 修复ElaMessageBar调用错误
 */
class Index_MainFrame : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit Index_MainFrame(QWidget *parent = nullptr);
    ~Index_MainFrame();

    /**
     * @brief 初始化界面布局
     * @details 创建菜单栏和标签页控件，建立信号连接
     */
    void initLayout();
    
    /**
     * @brief 初始化状态栏
     * @details 设置状态栏标签和定时器
     */
    void initStatusBar();
    
    /**
     * @brief 更新主题
     * @details 根据当前主题模式更新所有UI元素的样式
     */
    void updateTheme();
    
    /**
     * @brief 获取或创建页面实例
     * @param menuText 菜单文本标识
     * @return 页面控件指针，失败返回nullptr
     * @details 使用缓存机制，避免重复创建页面
     */
    QWidget* getOrCreatePage(const QString &menuText);

public slots:
    /**
     * @brief 更新日期时间显示
     * @details 由定时器定期调用，更新状态栏的时间显示
     */
    void updateDateTime();
    
    /**
     * @brief 菜单项点击处理
     * @param menuText 菜单文本
     * @param page 关联的页面（可为nullptr）
     * @details 在标签页中打开或切换到指定页面
     */
    void onMenuItemClicked(const QString &menuText, QWidget *page);
    
    /**
     * @brief 标签页关闭请求处理
     * @param index 要关闭的标签页索引
     * @details 关闭指定的标签页并清理资源（首页不可关闭）
     */
    void onTabCloseRequested(int index);
    
    /**
     * @brief 主题变化处理
     * @param themeMode 新的主题模式
     * @details 响应主题切换，更新界面样式
     */
    void onThemeChanged(ElaThemeType::ThemeMode themeMode);
    
    /**
     * @brief 设置变化响应
     * @details 当应用设置发生变化时调用
     */
    void onSettingsChanged();
    
    /**
     * @brief 字体大小变化响应
     * @param size 新的字体大小
     */
    void onFontSizeChanged(int size);
    
    /**
     * @brief 刷新间隔变化响应
     * @param msec 新的刷新间隔（毫秒）
     */
    void onRefreshIntervalChanged(int msec);

private:
    /**
     * @brief 应用用户设置
     * @details 加载并应用所有用户配置项
     */
    void applySettings();
    
    /**
     * @brief 创建占位符页面
     * @param menuText 菜单文本
     * @return 占位符页面控件
     * @details 为未实现的功能创建提示页面
     */
    QWidget* createPlaceholderPage(const QString &menuText);
    
    /**
     * @brief 更新单个页面的主题
     * @param page 要更新的页面
     * @param isDark 是否为深色主题
     * @details 递归更新页面及其子控件的样式
     */
    void updatePageTheme(QWidget *page, bool isDark);
    
    // UI组件
    Ui::Index_MainFrame *ui;              ///< UI界面
    QWidget *m_centralWidget;             ///< 中心控件
    Frm_MenuBar *m_menuBar;               ///< 侧边栏菜单
    ElaTabWidget *m_tabWidget;            ///< 标签页控件
    QLabel *m_labelStatusInfo;            ///< 状态栏信息标签
    QTimer *m_timer;                      ///< 时间更新定时器
    
    // 页面管理
    QMap<QString, QWidget*> m_pageMap;    ///< 页面映射表：菜单文本 -> 页面实例
    QMap<QWidget*, QString> m_pageReverseMap;  ///< 反向映射：页面实例 -> 菜单文本
};

#endif // INDEX_MAINFRAME_H
