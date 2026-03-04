#ifndef PROJECTLISTCONTROLLER_H
#define PROJECTLISTCONTROLLER_H

/**
 * @file ProjectListController.h
 * @brief 项目清单控制器 - MVC架构中的Controller层
 * 
 * 职责：
 * 1. 协调Model和View之间的交互
 * 2. 处理用户操作（CRUD、搜索、筛选、导入导出）
 * 3. 管理界面状态（刷新、闪烁等）
 * 4. 处理业务逻辑
 */

#include <QObject>
#include <QTimer>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QDate>

// 前向声明
class ProjectListModel;
class ElaTableView;
class ElaLineEdit;
class ElaComboBox;
class ElaCalendarPicker;
struct ProjectInfo;

/**
 * @class ProjectListController
 * @brief 项目清单控制器类
 */
class ProjectListController : public QObject
{
    Q_OBJECT

public:
    explicit ProjectListController(QObject *parent = nullptr);
    ~ProjectListController();
    
    // ==================== Model绑定 ====================
    /**
     * @brief 设置项目数据模型
     * @param model 项目列表模型
     */
    void setModel(ProjectListModel *model);
    
    /**
     * @brief 获取用于表格显示的标准模型
     */
    QStandardItemModel* getTableModel() { return m_tableModel; }
    
    /**
     * @brief 获取代理模型（用于筛选排序）
     */
    QSortFilterProxyModel* getProxyModel() { return m_proxyModel; }
    
    // ==================== View绑定 ====================
    /**
     * @brief 设置表格视图
     */
    void setTableView(ElaTableView *view);
    
    /**
     * @brief 设置搜索框
     */
    void setSearchEdit(ElaLineEdit *edit);
    
    /**
     * @brief 设置筛选控件
     */
    void setFilterWidgets(ElaComboBox *statusCombo, ElaComboBox *priorityCombo,
                          ElaCalendarPicker *dateFrom, ElaCalendarPicker *dateTo);
    
    // ==================== 数据操作 ====================
    /**
     * @brief 加载所有数据
     */
    void loadAllData();
    
    /**
     * @brief 刷新数据
     */
    void refreshData();
    
    /**
     * @brief 获取当前选中的项目ID
     * @return 数据库ID，无选中返回-1
     */
    int getSelectedProjectId() const;
    
    /**
     * @brief 获取当前选中的项目
     */
    ProjectInfo getSelectedProject() const;
    
    // ==================== 定时器控制 ====================
    /**
     * @brief 启动自动刷新
     * @param interval 刷新间隔（毫秒）
     */
    void startAutoRefresh(int interval = 60000);
    
    /**
     * @brief 停止自动刷新
     */
    void stopAutoRefresh();
    
    /**
     * @brief 启动逾期闪烁
     * @param interval 闪烁间隔（毫秒）
     */
    void startOverdueFlash(int interval = 800);
    
    /**
     * @brief 停止逾期闪烁
     */
    void stopOverdueFlash();
    
    // ==================== 主题 ====================
    /**
     * @brief 更新主题
     * @param isDark 是否深色模式
     */
    void updateTheme(bool isDark);

public slots:
    // ==================== 搜索筛选 ====================
    /**
     * @brief 执行搜索
     */
    void onSearch();
    
    /**
     * @brief 重置筛选条件
     */
    void onReset();
    
    // ==================== CRUD操作 ====================
    /**
     * @brief 添加项目
     * @param project 项目信息
     * @return 是否成功
     */
    bool addProject(const ProjectInfo &project);
    
    /**
     * @brief 编辑项目
     * @param project 项目信息
     * @return 是否成功
     */
    bool editProject(const ProjectInfo &project);
    
    /**
     * @brief 删除当前选中的项目
     * @return 是否成功
     */
    bool deleteSelectedProject();
    
    /**
     * @brief 更新选中项目的进度
     * @param progress 进度值
     * @return 是否成功
     */
    bool updateSelectedProgress(int progress);
    
    /**
     * @brief 更新选中项目的状态
     * @param status 状态值
     * @return 是否成功
     */
    bool updateSelectedStatus(const QString &status);
    
    // ==================== 导入导出 ====================
    /**
     * @brief 导出到Excel
     * @param fileName 文件路径
     * @return 是否成功
     */
    bool exportToExcel(const QString &fileName);
    
    /**
     * @brief 导出到PDF
     * @param fileName 文件路径
     * @return 是否成功
     */
    bool exportToPDF(const QString &fileName);
    
    /**
     * @brief 从Excel导入
     * @param fileName 文件路径
     * @return 是否成功
     */
    bool importFromExcel(const QString &fileName);
    
    /**
     * @brief 生成导入模板
     * @param fileName 文件路径
     */
    void generateTemplate(const QString &fileName);

signals:
    /**
     * @brief 数据刷新完成信号
     */
    void dataRefreshed();
    
    /**
     * @brief 显示消息信号
     * @param title 标题
     * @param message 消息内容
     * @param type 类型（success/error/info/warning）
     */
    void showMessage(const QString &title, const QString &message, const QString &type);
    
    /**
     * @brief 记录数变化信号
     * @param count 记录数
     */
    void recordCountChanged(int count);
    
    /**
     * @brief 统计数据变化信号
     */
    void statisticsChanged();
    
    /**
     * @brief 闪烁状态变化信号（用于刷新表格）
     */
    void flashStateChanged();

private slots:
    /**
     * @brief Model数据变化处理
     */
    void onModelDataChanged();
    
    /**
     * @brief 自动刷新定时器触发
     */
    void onAutoRefreshTimeout();
    
    /**
     * @brief 闪烁定时器触发
     */
    void onFlashTimeout();

private:
    /**
     * @brief 更新表格显示
     */
    void updateTableDisplay();
    
    /**
     * @brief 添加项目到表格模型
     * @param project 项目信息
     * @param rowNum 行号
     */
    void addProjectToTableModel(const ProjectInfo &project, int rowNum);
    
    /**
     * @brief 应用筛选条件
     */
    void applyFilters();
    
    // ==================== 成员变量 ====================
    ProjectListModel *m_model;              ///< 数据模型
    QStandardItemModel *m_tableModel;       ///< 表格显示模型
    QSortFilterProxyModel *m_proxyModel;    ///< 代理模型
    
    ElaTableView *m_tableView;              ///< 表格视图
    ElaLineEdit *m_searchEdit;              ///< 搜索框
    ElaComboBox *m_statusCombo;             ///< 状态筛选
    ElaComboBox *m_priorityCombo;           ///< 优先级筛选
    ElaCalendarPicker *m_dateFromPicker;    ///< 开始日期
    ElaCalendarPicker *m_dateToPicker;      ///< 结束日期
    
    QTimer *m_refreshTimer;                 ///< 自动刷新定时器
    QTimer *m_flashTimer;                   ///< 闪烁定时器
    bool m_flashState;                      ///< 当前闪烁状态
    bool m_isDark;                          ///< 是否深色模式
};

#endif // PROJECTLISTCONTROLLER_H
