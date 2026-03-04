#ifndef INDEXPAGECONTROLLER_H
#define INDEXPAGECONTROLLER_H

/**
 * @file IndexPageController.h
 * @brief 首页控制器 - MVC架构中的Controller层
 * 
 * 职责：
 * 1. 协调Model和View之间的数据流动
 * 2. 处理用户交互事件
 * 3. 实现业务逻辑
 * 4. 管理数据刷新定时器
 * 
 * 设计原则：
 * - Controller不直接操作UI细节
 * - 通过信号槽与View通信
 * - 持有Model和View的引用
 */

#include <QObject>
#include <QTimer>
#include <QList>

// 前向声明
class ProjectDataModel;
class ModuleDataModel;
class RecentProjectModel;
class AttentionItemModel;
class StatCardView;
class ChartCardView;
class SidebarView;
class QTableWidget;
class QListWidget;
class QProgressBar;
class QLabel;

/**
 * @class IndexPageController
 * @brief 首页控制器类
 * 
 * 管理首页的所有业务逻辑：
 * - 数据加载和刷新
 * - 视图更新
 * - 用户交互响应
 * - 导航事件分发
 */
class IndexPageController : public QObject
{
    Q_OBJECT

public:
    explicit IndexPageController(QObject *parent = nullptr);
    ~IndexPageController();
    
    // ==================== Model绑定 ====================
    
    /**
     * @brief 设置项目数据模型
     * @param model 项目数据模型指针
     */
    void setProjectModel(ProjectDataModel *model);
    
    /**
     * @brief 设置模块数据模型
     * @param model 模块数据模型指针
     */
    void setModuleModel(ModuleDataModel *model);
    
    /**
     * @brief 设置最近项目数据模型
     * @param model 最近项目模型指针
     */
    void setRecentProjectModel(RecentProjectModel *model);
    
    /**
     * @brief 设置关注项目数据模型
     * @param model 关注项目模型指针
     */
    void setAttentionModel(AttentionItemModel *model);
    
    // ==================== View绑定 ====================
    
    /**
     * @brief 设置统计卡片视图列表
     * @param cards 统计卡片视图列表
     * 
     * 卡片顺序：
     * 0-项目总数, 1-进行中, 2-已完成, 3-已暂停,
     * 4-需关注, 5-总预算, 6-合同额, 7-已付款
     */
    void setStatCardViews(const QList<StatCardView*> &cards);
    
    /**
     * @brief 设置图表卡片视图列表
     * @param charts 图表卡片视图列表
     * 
     * 图表顺序：
     * 0-状态饼图, 1-趋势折线图, 2-来源柱状图, 3-模块分布饼图
     */
    void setChartViews(const QList<ChartCardView*> &charts);
    
    /**
     * @brief 设置侧边栏视图
     */
    void setSidebarView(SidebarView *sidebar);
    
    /**
     * @brief 设置项目表格
     */
    void setProjectTable(QTableWidget *table);
    
    /**
     * @brief 设置关注列表
     */
    void setAttentionList(QListWidget *list);
    
    /**
     * @brief 设置完成率进度条和标签
     */
    void setCompletionRateWidgets(QProgressBar *bar, QLabel *label);
    
    /**
     * @brief 设置最后更新时间标签
     */
    void setLastUpdateLabel(QLabel *label);
    
    /**
     * @brief 更新主题（深色/浅色模式）
     * @param isDark 是否深色模式
     */
    void updateTheme(bool isDark);

public slots:
    // ==================== 数据操作 ====================
    
    /**
     * @brief 加载所有数据
     * 
     * 调用所有Model的loadData方法
     */
    void loadAllData();
    
    /**
     * @brief 刷新所有数据
     * 
     * 重新加载数据并更新视图
     */
    void refreshData();
    
    /**
     * @brief 导出报表
     * 
     * TODO: 实现报表导出功能
     */
    void exportReport();
    
    // ==================== 用户交互响应 ====================
    
    /**
     * @brief 处理模块项点击
     * @param moduleName 模块名称
     */
    void onModuleClicked(const QString &moduleName);
    
    /**
     * @brief 处理表格行双击
     * @param row 行号
     * @param col 列号
     */
    void onTableRowDoubleClicked(int row, int col);
    
    /**
     * @brief 处理关注项点击
     * @param item 列表项
     */
    void onAttentionItemClicked(class QListWidgetItem *item);

signals:
    // ==================== 导航信号 ====================
    
    /**
     * @brief 导航到指定页面
     * @param pageName 页面名称
     */
    void navigateToPage(const QString &pageName);
    
    /**
     * @brief 数据刷新完成
     */
    void dataRefreshed();
    
    /**
     * @brief 显示消息
     * @param title 标题
     * @param message 消息内容
     * @param type 消息类型（info/success/warning/error）
     */
    void showMessage(const QString &title, const QString &message, const QString &type);

private slots:
    // ==================== Model数据变化响应 ====================
    
    /**
     * @brief 项目数据变化处理
     */
    void onProjectDataChanged();
    
    /**
     * @brief 模块数据变化处理
     */
    void onModuleDataChanged();
    
    /**
     * @brief 最近项目数据变化处理
     */
    void onRecentProjectDataChanged();
    
    /**
     * @brief 关注项目数据变化处理
     */
    void onAttentionDataChanged();
    
    /**
     * @brief 定时刷新处理
     */
    void onTimerTimeout();

private:
    // ==================== 视图更新方法 ====================
    
    /**
     * @brief 更新统计卡片
     */
    void updateStatCards();
    
    /**
     * @brief 更新图表
     */
    void updateCharts();
    
    /**
     * @brief 更新侧边栏
     */
    void updateSidebar();
    
    /**
     * @brief 更新项目表格
     */
    void updateProjectTable();
    
    /**
     * @brief 更新关注列表
     */
    void updateAttentionList();
    
    /**
     * @brief 更新完成率显示
     */
    void updateCompletionRate();
    
    /**
     * @brief 更新最后更新时间
     */
    void updateLastUpdateTime();
    
    // ==================== Model引用 ====================
    ProjectDataModel *m_projectModel;
    ModuleDataModel *m_moduleModel;
    RecentProjectModel *m_recentProjectModel;
    AttentionItemModel *m_attentionModel;
    
    // ==================== View引用 ====================
    QList<StatCardView*> m_statCards;
    QList<ChartCardView*> m_chartViews;
    SidebarView *m_sidebarView;
    QTableWidget *m_projectTable;
    QListWidget *m_attentionList;
    QProgressBar *m_completionRateBar;
    QLabel *m_completionRateLabel;
    QLabel *m_lastUpdateLabel;
    
    // ==================== 定时器 ====================
    QTimer *m_refreshTimer;
    static const int REFRESH_INTERVAL = 60000;  ///< 刷新间隔（毫秒）
    
    // ==================== 主题 ====================
    bool m_isDark;  ///< 当前是否深色模式
};

#endif // INDEXPAGECONTROLLER_H
