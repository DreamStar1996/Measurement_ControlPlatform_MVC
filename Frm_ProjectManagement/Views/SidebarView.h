#ifndef SIDEBARVIEW_H
#define SIDEBARVIEW_H

/**
 * @file SidebarView.h
 * @brief 侧边栏视图组件 - MVC架构中的View层
 * 
 * 职责：
 * 1. 显示模块统计数据
 * 2. 按分类分组显示
 * 3. 支持点击导航
 */

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QList>
#include <QMap>
#include "../Models/ModuleDataModel.h"

/**
 * @class SidebarItemView
 * @brief 侧边栏单项视图（含彩色圆点）
 */
class SidebarItemView : public QFrame
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param name 模块名称
     * @param value 数量值
     * @param color 彩色圆点颜色
     * @param parent 父控件
     */
    explicit SidebarItemView(const QString &name, int value, const QColor &color, QWidget *parent = nullptr);
    
    void setValue(int value);
    void setDotColor(const QColor &color);
    void updateTheme(bool isDark);
    QString name() const { return m_name; }

signals:
    void clicked(const QString &name);

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    QString m_name;
    QColor m_dotColor;
    QLabel *m_dotLabel;      // 彩色圆点
    QLabel *m_nameLabel;
    QLabel *m_valueLabel;
};

/**
 * @class SidebarView
 * @brief 侧边栏视图类
 * 
 * 显示模块统计信息，按分类分组：
 * - 板卡类（极光电子、凯瑞测控）
 * - 结构类（机柜、便携式工控机、一体机）
 * - 总体类（IPC、PIM等）
 */
class SidebarView : public QWidget
{
    Q_OBJECT

public:
    explicit SidebarView(QWidget *parent = nullptr);
    
    /**
     * @brief 设置模块数据
     * @param modules 模块信息列表
     */
    void setModuleData(const QList<ModuleInfo> &modules);
    
    /**
     * @brief 更新单个模块的数值
     * @param name 模块名称
     * @param value 新数值
     */
    void updateValue(const QString &name, int value);
    
    /**
     * @brief 更新主题
     * @param isDark 是否深色主题
     */
    void updateTheme(bool isDark);

signals:
    /**
     * @brief 模块项点击信号
     * @param moduleName 模块名称
     */
    void moduleClicked(const QString &moduleName);

private:
    /**
     * @brief 创建分组标题
     */
    QLabel* createGroupTitle(const QString &title);
    
    /**
     * @brief 创建模块项
     * @param name 模块名称
     * @param value 数量值
     * @param color 彩色圆点颜色
     */
    SidebarItemView* createItem(const QString &name, int value, const QColor &color);
    
    QVBoxLayout *m_layout;
    QList<QLabel*> m_groupTitles;
    QList<SidebarItemView*> m_items;
    QMap<QString, SidebarItemView*> m_itemMap;
    bool m_isDark;
};

#endif // SIDEBARVIEW_H
