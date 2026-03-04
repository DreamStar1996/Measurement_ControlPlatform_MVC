#ifndef FRM_MENUBAR_H
#define FRM_MENUBAR_H

#include <QWidget>
#include "ElaNavigationBar.h"

/**
 * @brief 侧边栏菜单类
 * @details 封装ElaNavigationBar，提供应用程序的导航菜单功能
 */
class Frm_MenuBar : public QWidget
{
    Q_OBJECT
    
public:
    explicit Frm_MenuBar(QWidget *parent = nullptr);
    ~Frm_MenuBar();

    /**
     * @brief 初始化菜单结构
     * @details 创建所有菜单项和子菜单
     */
    void initMenu();
    
    /**
     * @brief 获取导航栏实例
     * @return ElaNavigationBar指针
     */
    ElaNavigationBar* navigationBar() const { return m_navBar; }
    
    /**
     * @brief 根据key获取关联的页面
     * @param key 菜单项的key
     * @return 关联的页面控件指针
     */
    QWidget* getPageByKey(const QString &key) const;

signals:
    /**
     * @brief 菜单项点击信号
     * @param nodeKey 菜单项key
     * @param page 关联的页面
     */
    void menuItemClicked(const QString &nodeKey, QWidget *page);
    
    /**
     * @brief 主题变化信号
     * @param themeMode 新的主题模式
     */
    void themeChanged(ElaThemeType::ThemeMode themeMode);

private slots:
    /**
     * @brief 导航节点点击处理
     * @param nodeType 节点类型
     * @param nodeKey 节点key
     * @param isRouteBack 是否是后退操作
     */
    void onNavigationNodeClicked(ElaNavigationType::NavigationNodeType nodeType,
                                 QString nodeKey, bool isRouteBack);

private:
    /**
     * @brief 初始化UI
     * @details 创建并配置ElaNavigationBar
     */
    void setupUI();
    
    ElaNavigationBar *m_navBar;           ///< 导航栏控件
    QMap<QString, QString> m_keyTitleMap; ///< key到标题的映射表
};

#endif // FRM_MENUBAR_H
