#include "MalfunctionEditDialog.h"
#include "../Frm_Malfunction.h"
#include "../../Frm_Theme/ElaWidgets.h"
#include "../../Frm_Theme/ElaTheme.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QTextEdit>
#include <QMessageBox>
#include <QScrollArea>
#include <QDate>
#include <QPalette>
#include <QColor>
#include <QShowEvent>

MalfunctionEditDialog::MalfunctionEditDialog(Mode mode, QWidget *parent)
    : QDialog(parent), m_mode(mode), m_issueDbId(0)
{
    setWindowTitle(mode == AddMode ? QString::fromUtf8("新建问题") : QString::fromUtf8("编辑问题"));
    setMinimumSize(800, 700);
    resize(900, 750);
    setModal(true);
    
    ElaTheme *themeInstance = ElaTheme::getInstance();
    m_isDark = themeInstance->isDarkMode();
    
    setupUI();
    updateTheme();
    
    connect(themeInstance, &ElaTheme::themeModeChanged, this, [this](ElaThemeType::ThemeMode mode) {
        m_isDark = (mode == ElaThemeType::Dark);
        updateTheme();
    });
}

MalfunctionEditDialog::~MalfunctionEditDialog()
{
}

void MalfunctionEditDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    // 确保对话框显示时应用正确的主题
    updateTheme();
}

void MalfunctionEditDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 标题
    ElaText *titleLabel = new ElaText(m_mode == AddMode ? QString::fromUtf8("新建问题") : QString::fromUtf8("编辑问题"), this);
    titleLabel->setTextPixelSize(22);
    mainLayout->addWidget(titleLabel);
    
    // Tab页
    tabWidget = new QTabWidget(this);
    
    // ==================== Tab 1: 基本信息 ====================
    QWidget *basicTab = new QWidget();
    QVBoxLayout *basicLayout = new QVBoxLayout(basicTab);
    basicLayout->setSpacing(12);
    basicLayout->setContentsMargins(16, 16, 16, 16);
    
    QGridLayout *basicGrid = new QGridLayout();
    basicGrid->setSpacing(12);
    
    // 问题ID
    basicGrid->addWidget(new QLabel(QString::fromUtf8("问题ID:")), 0, 0);
    editIssueId = new ElaLineEdit(this);
    editIssueId->setReadOnly(true);
    editIssueId->setPlaceholderText(QString::fromUtf8("系统自动生成"));
    basicGrid->addWidget(editIssueId, 0, 1);
    
    // 问题分类
    basicGrid->addWidget(new QLabel(QString::fromUtf8("问题分类:")), 0, 2);
    comboCategory = new ElaComboBox(this);
    comboCategory->addItems({QString::fromUtf8("Bug"), QString::fromUtf8("需求"), QString::fromUtf8("优化"), QString::fromUtf8("咨询")});
    comboCategory->setMinimumWidth(120);
    basicGrid->addWidget(comboCategory, 0, 3);
    
    // 问题标题
    basicGrid->addWidget(new QLabel(QString::fromUtf8("问题标题*:")), 1, 0);
    editTitle = new ElaLineEdit(this);
    editTitle->setPlaceholderText(QString::fromUtf8("请输入问题标题"));
    basicGrid->addWidget(editTitle, 1, 1, 1, 3);
    
    // 故障项目
    basicGrid->addWidget(new QLabel(QString::fromUtf8("故障项目:")), 2, 0);
    editProjectName = new ElaLineEdit(this);
    editProjectName->setPlaceholderText(QString::fromUtf8("输入故障项目名称"));
    basicGrid->addWidget(editProjectName, 2, 1);
    
    // 故障场地
    basicGrid->addWidget(new QLabel(QString::fromUtf8("故障场地:")), 2, 2);
    editLocation = new ElaLineEdit(this);
    editLocation->setPlaceholderText(QString::fromUtf8("输入故障发生场地"));
    basicGrid->addWidget(editLocation, 2, 3);
    
    // 所属模块
    basicGrid->addWidget(new QLabel(QString::fromUtf8("所属模块:")), 3, 0);
    editModule = new ElaLineEdit(this);
    editModule->setPlaceholderText(QString::fromUtf8("输入所属模块"));
    basicGrid->addWidget(editModule, 3, 1);
    
    // 标签
    basicGrid->addWidget(new QLabel(QString::fromUtf8("标签:")), 3, 2);
    editLabels = new ElaLineEdit(this);
    editLabels->setPlaceholderText(QString::fromUtf8("多个标签用逗号分隔"));
    basicGrid->addWidget(editLabels, 3, 3);
    
    basicLayout->addLayout(basicGrid);
    
    // 问题描述
    QLabel *descLabel = new QLabel(QString::fromUtf8("问题描述:"));
    basicLayout->addWidget(descLabel);
    editDescription = new QTextEdit(this);
    editDescription->setPlaceholderText(QString::fromUtf8("详细描述问题的现象、复现步骤等..."));
    editDescription->setMinimumHeight(150);
    basicLayout->addWidget(editDescription);
    
    basicLayout->addStretch();
    tabWidget->addTab(basicTab, QString::fromUtf8("基本信息"));
    
    // ==================== Tab 2: 状态信息 ====================
    QWidget *statusTab = new QWidget();
    QVBoxLayout *statusLayout = new QVBoxLayout(statusTab);
    statusLayout->setSpacing(12);
    statusLayout->setContentsMargins(16, 16, 16, 16);
    
    QGridLayout *statusGrid = new QGridLayout();
    statusGrid->setSpacing(12);
    
    // 优先级
    statusGrid->addWidget(new QLabel(QString::fromUtf8("优先级:")), 0, 0);
    comboPriority = new ElaComboBox(this);
    comboPriority->addItems({QString::fromUtf8("紧急"), QString::fromUtf8("高"), QString::fromUtf8("普通"), QString::fromUtf8("低")});
    comboPriority->setCurrentText(QString::fromUtf8("普通"));
    comboPriority->setMinimumWidth(120);
    statusGrid->addWidget(comboPriority, 0, 1);
    
    // 严重程度
    statusGrid->addWidget(new QLabel(QString::fromUtf8("严重程度:")), 0, 2);
    comboSeverity = new ElaComboBox(this);
    comboSeverity->addItems({QString::fromUtf8("致命"), QString::fromUtf8("严重"), QString::fromUtf8("一般"), QString::fromUtf8("轻微")});
    comboSeverity->setCurrentText(QString::fromUtf8("一般"));
    comboSeverity->setMinimumWidth(120);
    statusGrid->addWidget(comboSeverity, 0, 3);
    
    // 状态
    statusGrid->addWidget(new QLabel(QString::fromUtf8("状态:")), 1, 0);
    comboStatus = new ElaComboBox(this);
    comboStatus->addItems({QString::fromUtf8("待处理"), QString::fromUtf8("处理中"), QString::fromUtf8("待验证"), 
                          QString::fromUtf8("已解决"), QString::fromUtf8("已关闭"), QString::fromUtf8("已拒绝")});
    comboStatus->setMinimumWidth(120);
    connect(comboStatus, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MalfunctionEditDialog::onStatusChanged);
    statusGrid->addWidget(comboStatus, 1, 1);
    
    // 处理进度
    statusGrid->addWidget(new QLabel(QString::fromUtf8("处理进度(%):")), 1, 2);
    spinProgress = new ElaSpinBox(this);
    spinProgress->setRange(0, 100);
    spinProgress->setSingleStep(5);
    spinProgress->setMinimumWidth(120);
    statusGrid->addWidget(spinProgress, 1, 3);
    
    statusLayout->addLayout(statusGrid);
    statusLayout->addStretch();
    tabWidget->addTab(statusTab, QString::fromUtf8("状态信息"));
    
    // ==================== Tab 3: 人员时间 ====================
    QWidget *personTab = new QWidget();
    QVBoxLayout *personLayout = new QVBoxLayout(personTab);
    personLayout->setSpacing(12);
    personLayout->setContentsMargins(16, 16, 16, 16);
    
    QGridLayout *personGrid = new QGridLayout();
    personGrid->setSpacing(12);
    
    // 报告人
    personGrid->addWidget(new QLabel(QString::fromUtf8("报告人:")), 0, 0);
    editReporter = new ElaLineEdit(this);
    editReporter->setPlaceholderText(QString::fromUtf8("输入报告人"));
    personGrid->addWidget(editReporter, 0, 1);
    
    // 责任人
    personGrid->addWidget(new QLabel(QString::fromUtf8("责任人:")), 0, 2);
    editAssignee = new ElaLineEdit(this);
    editAssignee->setPlaceholderText(QString::fromUtf8("输入责任人"));
    personGrid->addWidget(editAssignee, 0, 3);
    
    // 报告日期
    personGrid->addWidget(new QLabel(QString::fromUtf8("报告日期:")), 1, 0);
    dateReport = new ElaCalendarPicker(this);
    dateReport->setSelectedDate(QDate::currentDate());
    personGrid->addWidget(dateReport, 1, 1);
    
    // 预期解决日期
    personGrid->addWidget(new QLabel(QString::fromUtf8("预期解决日期:")), 1, 2);
    dateDue = new ElaCalendarPicker(this);
    dateDue->setSelectedDate(QDate::currentDate().addDays(7));
    personGrid->addWidget(dateDue, 1, 3);
    
    // 实际解决日期
    personGrid->addWidget(new QLabel(QString::fromUtf8("实际解决日期:")), 2, 0);
    dateResolved = new ElaCalendarPicker(this);
    personGrid->addWidget(dateResolved, 2, 1);
    
    personLayout->addLayout(personGrid);
    
    // 来源信息
    QGroupBox *sourceGroup = new QGroupBox(QString::fromUtf8("来源信息"));
    QGridLayout *sourceGrid = new QGridLayout(sourceGroup);
    sourceGrid->setSpacing(12);
    
    sourceGrid->addWidget(new QLabel(QString::fromUtf8("来源类型:")), 0, 0);
    comboSourceType = new ElaComboBox(this);
    comboSourceType->addItems({QString::fromUtf8("项目"), QString::fromUtf8("设备"), QString::fromUtf8("测试"), QString::fromUtf8("其他")});
    comboSourceType->setMinimumWidth(120);
    sourceGrid->addWidget(comboSourceType, 0, 1);
    
    sourceGrid->addWidget(new QLabel(QString::fromUtf8("来源ID:")), 0, 2);
    editSourceId = new ElaLineEdit(this);
    editSourceId->setPlaceholderText(QString::fromUtf8("关联的项目/设备ID"));
    sourceGrid->addWidget(editSourceId, 0, 3);
    
    personLayout->addWidget(sourceGroup);
    personLayout->addStretch();
    tabWidget->addTab(personTab, QString::fromUtf8("人员时间"));
    
    // ==================== Tab 4: 解决方案 ====================
    QWidget *solutionTab = new QWidget();
    QVBoxLayout *solutionLayout = new QVBoxLayout(solutionTab);
    solutionLayout->setSpacing(12);
    solutionLayout->setContentsMargins(16, 16, 16, 16);
    
    QLabel *solLabel = new QLabel(QString::fromUtf8("解决方案:"));
    solutionLayout->addWidget(solLabel);
    editSolution = new QTextEdit(this);
    editSolution->setPlaceholderText(QString::fromUtf8("描述解决方案和处理措施..."));
    editSolution->setMinimumHeight(120);
    solutionLayout->addWidget(editSolution);
    
    QLabel *impactLabel = new QLabel(QString::fromUtf8("影响评估:"));
    solutionLayout->addWidget(impactLabel);
    editImpactAssessment = new QTextEdit(this);
    editImpactAssessment->setPlaceholderText(QString::fromUtf8("评估问题的影响范围和程度..."));
    editImpactAssessment->setMinimumHeight(100);
    solutionLayout->addWidget(editImpactAssessment);
    
    solutionLayout->addStretch();
    tabWidget->addTab(solutionTab, QString::fromUtf8("解决方案"));
    
    // ==================== Tab 5: 备注文档 ====================
    QWidget *remarkTab = new QWidget();
    QVBoxLayout *remarkLayout = new QVBoxLayout(remarkTab);
    remarkLayout->setSpacing(12);
    remarkLayout->setContentsMargins(16, 16, 16, 16);
    
    QLabel *docsLabel = new QLabel(QString::fromUtf8("相关文档:"));
    remarkLayout->addWidget(docsLabel);
    editRelatedDocs = new QTextEdit(this);
    editRelatedDocs->setPlaceholderText(QString::fromUtf8("相关文档路径或链接..."));
    editRelatedDocs->setMinimumHeight(80);
    remarkLayout->addWidget(editRelatedDocs);
    
    QLabel *remLabel = new QLabel(QString::fromUtf8("备注:"));
    remarkLayout->addWidget(remLabel);
    editRemarks = new QTextEdit(this);
    editRemarks->setPlaceholderText(QString::fromUtf8("其他备注信息..."));
    editRemarks->setMinimumHeight(100);
    remarkLayout->addWidget(editRemarks);
    
    remarkLayout->addStretch();
    tabWidget->addTab(remarkTab, QString::fromUtf8("备注文档"));
    
    mainLayout->addWidget(tabWidget, 1);
    
    // ==================== 底部按钮 ====================
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    
    btnSave = new ElaPushButton(QString::fromUtf8("保存"), this);
    btnSave->setFixedSize(100, 36);
    btnSave->setLightStyle("#3b82f6", "#2563eb");
    connect(btnSave, &ElaPushButton::clicked, this, &MalfunctionEditDialog::onSaveClicked);
    btnLayout->addWidget(btnSave);
    
    btnCancel = new ElaPushButton(QString::fromUtf8("取消"), this);
    btnCancel->setFixedSize(100, 36);
    connect(btnCancel, &ElaPushButton::clicked, this, &MalfunctionEditDialog::onCancelClicked);
    btnLayout->addWidget(btnCancel);
    
    mainLayout->addLayout(btnLayout);
}

void MalfunctionEditDialog::updateTheme()
{
    ElaTheme *themeInstance = ElaTheme::getInstance();
    m_isDark = themeInstance->isDarkMode();
    
    // 淡黄色背景 - 其他样式与Cabinet_EditDialog一致
    QString bgColor = m_isDark ? "#1f1f1f" : "#fdf8e8";
    QString surfaceColor = themeInstance->surfaceColor().name();
    QString textColor = themeInstance->textColor().name();
    QString borderColor = themeInstance->borderColor().name();
    QString primaryColor = themeInstance->primaryColor().name();
    
    setStyleSheet(QString(
        "QDialog { background: %1; }"
        "QLabel { color: %2; }"
        "QLineEdit { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QTextEdit { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QPlainTextEdit { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QComboBox { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QSpinBox { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QTabWidget::pane { background: %3; border: 1px solid %4; border-radius: 8px; }"
        "QTabBar::tab { background: %3; color: %2; padding: 10px 24px; margin-right: 2px; border-top-left-radius: 6px; border-top-right-radius: 6px; font-size: 13px; }"
        "QTabBar::tab:selected { background: %5; color: white; font-weight: bold; }"
        "QTabBar::tab:hover:!selected { background: %4; }"
        "QGroupBox { color: %2; border: 1px solid %4; border-radius: 8px; margin-top: 12px; padding-top: 12px; font-weight: bold; background: %3; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; }"
        "QTableView { background: %3; alternate-background-color: %1; color: %2; gridline-color: %4; }"
        "QHeaderView::section { background: %3; color: %2; border: 1px solid %4; padding: 6px; font-weight: bold; }"
        "QScrollArea { background: transparent; border: none; }"
        "QFrame { background: transparent; border: none; }"
    ).arg(bgColor, textColor, surfaceColor, borderColor, primaryColor));
    
    // 单独设置所有TextEdit的样式（确保应用主题）
    QString textEditStyle = QString(
        "background: %1; color: %2; border: 1px solid %3; border-radius: 8px; padding: 10px;"
    ).arg(surfaceColor, textColor, borderColor);
    
    if (editDescription) editDescription->setStyleSheet(textEditStyle);
    if (editSolution) editSolution->setStyleSheet(textEditStyle);
    if (editImpactAssessment) editImpactAssessment->setStyleSheet(textEditStyle);
    if (editRelatedDocs) editRelatedDocs->setStyleSheet(textEditStyle);
    if (editRemarks) editRemarks->setStyleSheet(textEditStyle);
    
    // 更新所有ElaText标签的颜色
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent;").arg(textColor));
    }
    
    // 更新所有QLabel标签的颜色 - 只让*符号标红
    QList<QLabel*> labels = findChildren<QLabel*>();
    for (QLabel *label : labels) {
        QString labelText = label->text();
        
        // 如果已经是HTML格式（之前处理过），提取纯文本
        if (labelText.contains("<font color='#e74c3c'>")) {
            labelText.replace(QString("<font color='#e74c3c'><b>*</b></font>"), "*");
        }
        
        if (labelText.contains("*") && !labelText.contains("<")) {
            // 带*的必填项，用HTML让*变红，其他文字保持主题色
            QString htmlText = labelText;
            htmlText.replace("*", QString("<font color='#e74c3c'><b>*</b></font>"));
            label->setTextFormat(Qt::RichText);
            label->setText(htmlText);
            label->setStyleSheet(QString("color: %1; background: transparent;").arg(textColor));
        } else if (!labelText.contains("<")) {
            label->setStyleSheet(QString("color: %1; background: transparent;").arg(textColor));
        }
    }
}

void MalfunctionEditDialog::setDatabase(QSqlDatabase database)
{
    db = database;
}

void MalfunctionEditDialog::setIssueData(const MalfunctionInfo &issue)
{
    m_issueDbId = issue.id;
    editIssueId->setText(issue.issueId);
    editTitle->setText(issue.title);
    editProjectName->setText(issue.projectName);
    editLocation->setText(issue.location);
    editDescription->setPlainText(issue.description);
    
    comboCategory->setCurrentText(issue.category.isEmpty() ? QString::fromUtf8("Bug") : issue.category);
    editModule->setText(issue.module);
    editLabels->setText(issue.labels);
    
    comboPriority->setCurrentText(issue.priority.isEmpty() ? QString::fromUtf8("普通") : issue.priority);
    comboSeverity->setCurrentText(issue.severity.isEmpty() ? QString::fromUtf8("一般") : issue.severity);
    comboStatus->setCurrentText(issue.status.isEmpty() ? QString::fromUtf8("待处理") : issue.status);
    spinProgress->setValue(issue.progress);
    
    editReporter->setText(issue.reporter);
    editAssignee->setText(issue.assignee);
    
    if (!issue.reportDate.isEmpty()) {
        dateReport->setSelectedDate(QDate::fromString(issue.reportDate, "yyyy-MM-dd"));
    }
    if (!issue.dueDate.isEmpty()) {
        dateDue->setSelectedDate(QDate::fromString(issue.dueDate, "yyyy-MM-dd"));
    }
    if (!issue.resolvedDate.isEmpty()) {
        dateResolved->setSelectedDate(QDate::fromString(issue.resolvedDate, "yyyy-MM-dd"));
    }
    
    comboSourceType->setCurrentText(issue.sourceType.isEmpty() ? QString::fromUtf8("其他") : issue.sourceType);
    editSourceId->setText(issue.sourceId);
    
    editSolution->setPlainText(issue.solution);
    editImpactAssessment->setPlainText(issue.impactAssessment);
    editRelatedDocs->setPlainText(issue.relatedDocs);
    editRemarks->setPlainText(issue.remarks);
}

MalfunctionInfo MalfunctionEditDialog::getIssueData() const
{
    MalfunctionInfo issue;
    issue.id = m_issueDbId;
    issue.issueId = editIssueId->text();
    issue.title = editTitle->text();
    issue.projectName = editProjectName->text();
    issue.location = editLocation->text();
    issue.description = editDescription->toPlainText();
    
    issue.category = comboCategory->currentText();
    issue.module = editModule->text();
    issue.labels = editLabels->text();
    
    issue.priority = comboPriority->currentText();
    issue.severity = comboSeverity->currentText();
    issue.status = comboStatus->currentText();
    issue.progress = spinProgress->value();
    
    issue.reporter = editReporter->text();
    issue.assignee = editAssignee->text();
    
    issue.reportDate = dateReport->selectedDate().toString("yyyy-MM-dd");
    issue.dueDate = dateDue->selectedDate().toString("yyyy-MM-dd");
    issue.resolvedDate = dateResolved->selectedDate().toString("yyyy-MM-dd");
    
    issue.sourceType = comboSourceType->currentText();
    issue.sourceId = editSourceId->text();
    
    issue.solution = editSolution->toPlainText();
    issue.impactAssessment = editImpactAssessment->toPlainText();
    issue.relatedDocs = editRelatedDocs->toPlainText();
    issue.remarks = editRemarks->toPlainText();
    
    return issue;
}

void MalfunctionEditDialog::onSaveClicked()
{
    if (editTitle->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请输入问题标题"));
        tabWidget->setCurrentIndex(0);
        editTitle->setFocus();
        return;
    }
    
    accept();
}

void MalfunctionEditDialog::onCancelClicked()
{
    reject();
}

void MalfunctionEditDialog::onStatusChanged(int index)
{
    QString status = comboStatus->currentText();
    if (status == QString::fromUtf8("已解决") || status == QString::fromUtf8("已关闭")) {
        spinProgress->setValue(100);
        dateResolved->setSelectedDate(QDate::currentDate());
    } else if (status == QString::fromUtf8("已拒绝")) {
        spinProgress->setValue(0);
    }
}
