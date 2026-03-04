#ifndef FRM_INDEXPAGE_H
#define FRM_INDEXPAGE_H

/**
 * @file Frm_IndexPage.h
 * @brief 首页主界面 - MVC架构组装层
 * 
 * 职责：
 * 1. 创建并组装Model、View、Controller
 * 2. 管理整体布局
 * 3. 处理主题切换
 * 4. 转发导航信号
 * 
 * MVC组件关系：
 * ┌─────────────────────────────────────────────┐
 * │               Frm_IndexPage                  │
 * │  ┌─────────┐  ┌─────────┐  ┌─────────────┐  │
 * │  │ Models  │←→│Controller│←→│   Views     │  │
 * │  └─────────┘  └─────────┘  └─────────────┘  │
 * └─────────────────────────────────────────────┘
 */

#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QProgressBar>
#include <QTableWidget>
#include <QListWidget>
#include <QFrame>

// 前向声明 - Models
class ProjectDataModel;
class ModuleDataModel;
class RecentProjectModel;
class AttentionItemModel;

// 前向声明 - Views
class StatCardView;
class ChartCardView;
class SidebarView;

// 前向声明 - Controller
class IndexPageController;

/**
 * @class Frm_IndexPage
 * @brief 首页主界面类
 * 
 * 作为MVC架构的组装层，负责：
 * - 创建所有Model实例
 * - 创建所有View组件
 * - 创建Controller并建立绑定
 * - 处理界面布局
 */
class Frm_IndexPage : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_IndexPage(QWidget *parent = nullptr);
    ~Frm_IndexPage();

public slots:
    /**
     * @brief 更新主题
     * 
     * 响应全局主题切换，更新所有View组件的样式
     */
    void updateTheme();

signals:
    /**
     * @brief 导航信号
     * @param pageName 目标页面名称
     */
    void navigateToPage(const QString &pageName);

private slots:
    // ==================== 按钮点击响应 ====================
    void onNewProjectClicked();
    void onExportClicked();
    void onRefreshClicked();
    void onBackupClicked();
    
    // ==================== 导航响应 ====================
    void onNavButtonClicked();
    
    // ==================== 消息显示 ====================
    void onShowMessage(const QString &title, const QString &message, const QString &type);

private:
    // ==================== 初始化方法 ====================
    
    /**
     * @brief 创建Model实例
     */
    void createModels();
    
    /**
     * @brief 创建View组件
     */
    void createViews();
    
    /**
     * @brief 创建Controller并绑定
     */
    void createController();
    
    /**
     * @brief 设置整体布局
     */
    void setupLayout();
    
    /**
     * @brief 连接信号槽
     */
    void connectSignals();
    
    // ==================== 布局辅助方法 ====================
    
    /**
     * @brief 创建统计区域
     */
    QWidget* createStatisticsSection();
    
    /**
     * @brief 创建快速导航区域
     */
    QWidget* createQuickNavSection();
    
    /**
     * @brief 创建图表区域
     */
    QWidget* createChartsSection();
    
    /**
     * @brief 创建最近项目区域
     */
    QWidget* createRecentProjectsSection();
    
    /**
     * @brief 创建关注项目区域
     */
    QWidget* createAttentionSection();
    
    /**
     * @brief 创建操作按钮区域
     */
    QWidget* createActionsSection();
    
    /**
     * @brief 创建导航按钮
     */
    QPushButton* createNavButton(const QString &text, const QColor &color, const QString &targetPage);
    
    // ==================== Model实例 ====================
    ProjectDataModel *m_projectModel;
    ModuleDataModel *m_moduleModel;
    RecentProjectModel *m_recentProjectModel;
    AttentionItemModel *m_attentionModel;
    
    // ==================== View组件 ====================
    QList<StatCardView*> m_statCards;
    QList<ChartCardView*> m_chartViews;
    SidebarView *m_sidebarView;
    QTableWidget *m_projectTable;
    QListWidget *m_attentionList;
    QProgressBar *m_completionRateBar;
    QLabel *m_completionRateLabel;
    QLabel *m_lastUpdateLabel;
    
    // ==================== Controller ====================
    IndexPageController *m_controller;
    
    // ==================== 布局组件 ====================
    QScrollArea *m_scrollArea;
    QWidget *m_contentWidget;
    
    // ==================== 操作按钮 ====================
    QPushButton *m_btnNew;
    QPushButton *m_btnExport;
    QPushButton *m_btnRefresh;
    QPushButton *m_btnBackup;
    
    // ==================== 需要主题更新的组件列表 ====================
    QList<QLabel*> m_sectionTitles;
    QList<QFrame*> m_cardFrames;
    QList<QPushButton*> m_navButtons;
    
    bool m_isDark;
};

#endif // FRM_INDEXPAGE_H

