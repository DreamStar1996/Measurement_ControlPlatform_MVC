#ifndef FRM_MALFUNCTION_H
#define FRM_MALFUNCTION_H

#include <QWidget>
#include <QSqlDatabase>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QTimer>
#include <QLabel>
#include <QFrame>
#include <QDate>

class ElaTableView;
class ElaLineEdit;
class ElaComboBox;
class ElaPushButton;
class ElaCalendarPicker;
class ElaMenu;

// 前向声明 - MalfunctionFilterModel 在cpp中内联定义
class MalfunctionFilterModel;

// 问题信息结构体
struct MalfunctionInfo {
    int id = 0;
    QString issueId;              // 问题ID (如 ISSUE-2024-0001)
    QString title;                // 问题标题
    QString description;          // 问题描述
    QString projectName;          // 故障项目
    QString location;             // 故障场地
    
    QString priority;             // 优先级：紧急/高/普通/低
    QString severity;             // 严重程度：致命/严重/一般/轻微
    QString status;               // 状态：待处理/处理中/待验证/已解决/已关闭/已拒绝
    
    QString reporter;             // 报告人
    QString assignee;             // 责任人/指派人
    QString reportDate;           // 报告日期
    QString dueDate;              // 预期解决日期
    QString resolvedDate;         // 实际解决日期
    
    QString category;             // 问题分类：Bug/需求/优化/咨询
    QString module;               // 所属模块
    QString sourceType;           // 来源类型
    QString sourceId;             // 来源ID
    
    QString solution;             // 解决方案
    QString impactAssessment;     // 影响评估
    QString relatedDocs;          // 相关文档
    
    int progress = 0;             // 处理进度
    QString labels;               // 标签
    QString remarks;              // 备注
    
    QString createTime;           // 创建时间
    QString updateTime;           // 更新时间
};

class Frm_Malfunction : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Malfunction(QWidget *parent = nullptr);
    ~Frm_Malfunction();
    void setDatabase(QSqlDatabase database);
    void refreshData();

signals:
    void navigateToSource(const QString &sourceType, const QString &sourceId);

private slots:
    // 搜索筛选
    void onSearchClicked();
    void onResetClicked();
    
    // CRUD操作
    void onAddIssueClicked();
    void onEditIssueClicked();
    void onDeleteIssueClicked();
    void onRefreshClicked();
    
    // 导出导入功能
    void onExportExcelClicked();
    void onExportPDFClicked();
    void onImportExcelClicked();
    void onDownloadTemplateClicked();
    void onShowStatistics();
    
    // 表格操作
    void onTableDoubleClicked(const QModelIndex &index);
    void onTableRightClicked(const QPoint &pos);
    
    // 右键菜单操作
    void onViewIssueDetail();
    void onUpdateProgress();
    void onUpdateStatus();
    void onAssignTo();
    
    // 定时刷新
    void onAutoRefresh();
    void onOverdueFlash();

private:
    void initDatabase();
    void initForm();
    void initConnections();
    void updateTheme();
    void ensureTableExists();
    
    QWidget* createHeaderSection();
    QWidget* createStatisticsSection();
    QWidget* createFilterSection();
    QWidget* createTableSection();
    QWidget* createFooterSection();
    
    void loadAllIssues();
    void addIssueToModel(const MalfunctionInfo &issue, int rowNum);
    void updateStatistics();
    int calculateDaysOverdue(const QString &dueDate);
    
    bool insertIssue(const MalfunctionInfo &issue);
    bool updateIssue(const MalfunctionInfo &issue);
    bool deleteIssue(int id);
    QString generateIssueId();
    MalfunctionInfo getIssueFromDatabase(int id);
    
    bool exportToExcel(const QString &fileName);
    bool exportToPDF(const QString &fileName);
    bool importFromExcel(const QString &fileName);
    void generateImportTemplate(const QString &fileName);
    QString generateStatisticsHTML(bool isDark = false);

private:
    QSqlDatabase db;
    QString m_connName;
    QStandardItemModel *issueModel;
    MalfunctionFilterModel *proxyModel;
    ElaTableView *issueTableView;
    ElaMenu *contextMenu;
    
    ElaLineEdit *searchEdit;
    ElaComboBox *statusFilterCombo;
    ElaComboBox *priorityFilterCombo;
    ElaComboBox *categoryFilterCombo;
    ElaCalendarPicker *dateFromEdit;
    ElaCalendarPicker *dateToEdit;
    
    QLabel *countLabel;
    QLabel *lastUpdateLabel;
    
    QTimer *refreshTimer;
    QTimer *flashTimer;
    bool flashState;
    
    bool m_isDark;
    QList<QLabel*> m_statValueLabels;
    QList<QFrame*> m_statCards;
    QWidget *m_contentWidget;
};

#endif // FRM_MALFUNCTION_H
