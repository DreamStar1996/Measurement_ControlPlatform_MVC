#ifndef MALFUNCTIONCONTROLLER_H
#define MALFUNCTIONCONTROLLER_H

/**
 * @file MalfunctionController.h
 * @brief 故障清单控制器 - MVC架构中的Controller层
 * 
 * 职责：
 * 1. 协调Model和View之间的交互
 * 2. 处理用户操作（CRUD、搜索、筛选、导入导出）
 * 3. 管理界面状态
 * 4. 处理业务逻辑
 * 
 * 注意：MalfunctionFilterModel 定义在 Frm_Malfunction.cpp 中
 */

#include <QObject>
#include <QTimer>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QDate>

// 前向声明
class MalfunctionListModel;
class MalfunctionFilterModel;  // 定义在Frm_Malfunction.cpp中
class ElaTableView;
class ElaLineEdit;
class ElaComboBox;
class ElaCalendarPicker;
struct MalfunctionInfo;

/**
 * @class MalfunctionController
 * @brief 故障清单控制器类
 */
class MalfunctionController : public QObject
{
    Q_OBJECT

public:
    explicit MalfunctionController(QObject *parent = nullptr);
    ~MalfunctionController();
    
    // ==================== Model绑定 ====================
    /**
     * @brief 设置故障数据模型
     */
    void setModel(MalfunctionListModel *model);
    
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
                          ElaComboBox *categoryCombo,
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
     * @brief 获取当前选中的故障ID
     */
    int getSelectedIssueId() const;
    
    /**
     * @brief 获取当前选中的故障
     */
    MalfunctionInfo getSelectedIssue() const;
    
    // ==================== 定时器控制 ====================
    void startAutoRefresh(int interval = 60000);
    void stopAutoRefresh();
    
    // ==================== 主题 ====================
    void updateTheme(bool isDark);

public slots:
    // ==================== 搜索筛选 ====================
    void onSearch();
    void onReset();
    
    // ==================== CRUD操作 ====================
    bool addIssue(const MalfunctionInfo &issue);
    bool editIssue(const MalfunctionInfo &issue);
    bool deleteSelectedIssue();
    bool updateSelectedProgress(int progress);
    bool updateSelectedStatus(const QString &status);
    bool assignSelectedTo(const QString &assignee);
    
    // ==================== 导入导出 ====================
    bool exportToExcel(const QString &fileName);
    bool exportToPDF(const QString &fileName);
    bool importFromExcel(const QString &fileName);
    void generateTemplate(const QString &fileName);

signals:
    void dataRefreshed();
    void showMessage(const QString &title, const QString &message, const QString &type);
    void recordCountChanged(int count);
    void statisticsChanged();

private slots:
    void onModelDataChanged();
    void onAutoRefreshTimeout();

private:
    void updateTableDisplay();
    void addIssueToTableModel(const MalfunctionInfo &issue, int rowNum);
    void applyFilters();
    
    // ==================== 成员变量 ====================
    MalfunctionListModel *m_model;
    QStandardItemModel *m_tableModel;
    QSortFilterProxyModel *m_proxyModel;  // 使用基类指针
    
    ElaTableView *m_tableView;
    ElaLineEdit *m_searchEdit;
    ElaComboBox *m_statusCombo;
    ElaComboBox *m_priorityCombo;
    ElaComboBox *m_categoryCombo;
    ElaCalendarPicker *m_dateFromPicker;
    ElaCalendarPicker *m_dateToPicker;
    
    QTimer *m_refreshTimer;
    bool m_isDark;
};

#endif // MALFUNCTIONCONTROLLER_H
