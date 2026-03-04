#ifndef MALFUNCTION_EDIT_DIALOG_H
#define MALFUNCTION_EDIT_DIALOG_H

#include <QDialog>
#include <QSqlDatabase>
#include <QTabWidget>

class ElaLineEdit;
class ElaComboBox;
class ElaSpinBox;
class ElaPushButton;
class ElaCalendarPicker;
class ElaText;
class QTextEdit;

struct MalfunctionInfo;

class MalfunctionEditDialog : public QDialog
{
    Q_OBJECT

public:
    enum Mode { AddMode, EditMode };
    
    explicit MalfunctionEditDialog(Mode mode = AddMode, QWidget *parent = nullptr);
    ~MalfunctionEditDialog();
    
    void setIssueData(const MalfunctionInfo &issue);
    MalfunctionInfo getIssueData() const;
    void setDatabase(QSqlDatabase database);

private slots:
    void onSaveClicked();
    void onCancelClicked();
    void onStatusChanged(int index);

protected:
    void showEvent(QShowEvent *event) override;

private:
    void setupUI();
    void updateTheme();
    
    Mode m_mode;
    bool m_isDark;
    QSqlDatabase db;
    int m_issueDbId;
    
    QTabWidget *tabWidget;
    
    // ===== 基本信息 =====
    ElaLineEdit *editIssueId;
    ElaLineEdit *editTitle;
    ElaLineEdit *editProjectName;    // 故障项目
    ElaLineEdit *editLocation;       // 故障场地
    QTextEdit *editDescription;
    ElaComboBox *comboCategory;
    ElaLineEdit *editModule;
    ElaLineEdit *editLabels;
    
    // ===== 状态信息 =====
    ElaComboBox *comboPriority;
    ElaComboBox *comboSeverity;
    ElaComboBox *comboStatus;
    ElaSpinBox *spinProgress;
    
    // ===== 人员信息 =====
    ElaLineEdit *editReporter;
    ElaLineEdit *editAssignee;
    
    // ===== 时间信息 =====
    ElaCalendarPicker *dateReport;
    ElaCalendarPicker *dateDue;
    ElaCalendarPicker *dateResolved;
    
    // ===== 来源信息 =====
    ElaComboBox *comboSourceType;
    ElaLineEdit *editSourceId;
    
    // ===== 解决方案 =====
    QTextEdit *editSolution;
    QTextEdit *editImpactAssessment;
    
    // ===== 相关文档 =====
    QTextEdit *editRelatedDocs;
    
    // ===== 备注 =====
    QTextEdit *editRemarks;
    
    // ===== 按钮 =====
    ElaPushButton *btnSave;
    ElaPushButton *btnCancel;
};

#endif // MALFUNCTION_EDIT_DIALOG_H
