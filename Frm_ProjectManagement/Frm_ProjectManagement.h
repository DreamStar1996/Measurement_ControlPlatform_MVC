#ifndef FRM_PROJECTMANAGEMENT_H
#define FRM_PROJECTMANAGEMENT_H

#include <QWidget>
#include <QSqlDatabase>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QTimer>
#include <QLabel>
#include <QFrame>

class ElaTableView;
class ElaLineEdit;
class ElaComboBox;
class ElaPushButton;
class ElaCalendarPicker;

// 项目信息结构
struct ProjectInfo {
    int id = 0;
    QString projectId;
    QString projectName;
    QString projectCode;
    QString projectDescription;
    QString customerName;
    QString customerContact;      // 项目客户名
    QString contactPhone;
    QString acceptanceUnit;
    QString projectLocation;
    QString startDate;
    QString endDate;
    QString status;
    int progress = 0;
    QString priority;
    double budget = 0.0;
    double actualCost = 0.0;
    double contractAmount = 0.0;
    double paymentReceived = 0.0;
    QString categoryName;
    QString projectManager;
    QString teamMembers;
    QString tags;
    QString remarks;
    QString dataSource;
};

// 时间线项目结构
struct ProjectTimelineItem {
    int id = 0;
    QString projectId;
    QString stepName;
    int stepOrder = 0;
    QString status;
    QString plannedDate;
    QString actualDate;
    QString description;
    QString operator_;
};

class Frm_ProjectManagement : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_ProjectManagement(QWidget *parent = nullptr);
    ~Frm_ProjectManagement();
    void showProjectTimeline(int row);
    void setDatabase(QSqlDatabase database);
    void refreshData();

private slots:
    void onSearchClicked();
    void onResetClicked();
    void onAddProjectClicked();
    void onEditProjectClicked();
    void onDeleteProjectClicked();
    void onRefreshClicked();
    void onTableDoubleClicked(const QModelIndex &index);
    void onTableRightClicked(const QPoint &pos);
    void onViewProjectDetail();
    void onUpdateProgress();
    void onUpdateStatus();
    void onAutoRefresh();
    void onExportClicked();
    void onExportExcelClicked();
    void onExportPDFClicked();
    void onImportExcelClicked();
    void onDownloadTemplateClicked();
    void onShowStatistics();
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
    void loadAllProjects();
    void addProjectToModel(const ProjectInfo &info, int rowNum);
    bool exportToExcel(const QString &fileName);
    bool exportToPDF(const QString &fileName);
    bool importFromExcel(const QString &fileName);
    void generateImportTemplate(const QString &fileName);
    void updateStatistics();
    bool insertProject(const ProjectInfo &project);
    bool updateProject(const ProjectInfo &project);
    bool deleteProject(int id);
    QString generateProjectId();
    ProjectInfo getProjectFromDatabase(int id);
    void showTimelineEditDialog(int row);
    QList<ProjectTimelineItem> getProjectTimeline(const QString &projectId);
    QList<ProjectTimelineItem> getDefaultTimeline(const QString &projectId);
    QString generateStatisticsHTML(bool isDark = false);

private:
    QSqlDatabase db;
    QString m_connName;
    QStandardItemModel *projectModel;
    QSortFilterProxyModel *proxyModel;
    ElaTableView *projectTableView;
    
    ElaLineEdit *searchEdit;
    ElaComboBox *statusFilterCombo;
    ElaComboBox *priorityFilterCombo;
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

#endif
