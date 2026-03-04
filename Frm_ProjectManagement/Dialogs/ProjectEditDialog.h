#ifndef PROJECTEDITDIALOG_H
#define PROJECTEDITDIALOG_H

#include <QDialog>
#include <QSqlDatabase>

class ElaLineEdit;
class ElaComboBox;
class ElaText;
class ElaPushButton;
class ElaSlider;
class ElaCalendarPicker;
class QTextEdit;
class QLabel;
class QTabWidget;
class QScrollArea;

struct ProjectInfo;

class ProjectEditDialog : public QDialog
{
    Q_OBJECT

public:
    enum Mode { AddMode, EditMode, ViewMode };

    explicit ProjectEditDialog(Mode mode = AddMode, QWidget *parent = nullptr);
    ~ProjectEditDialog();

    void setDatabase(QSqlDatabase database);
    void setProjectData(const ProjectInfo &project);
    ProjectInfo getProjectData() const;

private slots:
    void onSaveClicked();
    void onCancelClicked();
    void onProgressChanged(int value);
    void onStatusChanged(const QString &status);

protected:
    void showEvent(QShowEvent *event) override;

private:
    void initUI();
    QWidget* createBasicInfoTab();
    QWidget* createCustomerInfoTab();
    QWidget* createFinanceTab();
    QWidget* createProgressTab();
    QWidget* createRemarkTab();
    void updateTheme();
    bool validateInput();
    void showValidationError(const QString &message, int tabIndex = 0);

private:
    Mode m_mode;
    QSqlDatabase m_db;
    int m_projectId;
    QString m_projectIdStr;

    QTabWidget *m_tabWidget;

    // 基本信息
    ElaLineEdit *editProjectName;
    ElaLineEdit *editProjectCode;
    ElaComboBox *comboCategory;
    ElaComboBox *comboStatus;
    ElaComboBox *comboPriority;
    ElaCalendarPicker *dateStart;
    ElaCalendarPicker *dateEnd;
    ElaLineEdit *editLocation;

    // 客户信息
    ElaLineEdit *editCustomerName;
    ElaLineEdit *editCustomerContact;  // 项目客户名
    ElaLineEdit *editContactPhone;
    ElaLineEdit *editAcceptanceUnit;

    // 财务信息
    ElaLineEdit *editBudget;
    ElaLineEdit *editContractAmount;
    ElaLineEdit *editActualCost;
    ElaLineEdit *editPaymentReceived;

    // 进度信息
    ElaSlider *sliderProgress;
    QLabel *labelProgressValue;
    QLabel *labelProgressHint;
    ElaLineEdit *editProjectManager;
    ElaLineEdit *editTeamMembers;
    ElaLineEdit *editTags;

    // 备注
    QTextEdit *editDescription;
    QTextEdit *editRemarks;

    // 按钮
    ElaPushButton *btnSave;
    ElaPushButton *btnCancel;
    
    bool m_isDark;
};

#endif
