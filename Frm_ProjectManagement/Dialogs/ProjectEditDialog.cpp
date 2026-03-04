#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "ProjectEditDialog.h"
#include "../Frm_ProjectManagement.h"
#include "ElaWidgets.h"
#include "ElaTheme.h"
#include "ElaMessageBar.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QTabWidget>
#include <QLabel>
#include <QTextEdit>
#include <QFrame>
#include <QDate>
#include <QScrollArea>
#include <QGraphicsDropShadowEffect>
#include <QPalette>
#include <QShowEvent>

ProjectEditDialog::ProjectEditDialog(Mode mode, QWidget *parent)
    : QDialog(parent), m_mode(mode), m_projectId(0), m_tabWidget(nullptr),
      editProjectName(nullptr), editProjectCode(nullptr), comboCategory(nullptr),
      comboStatus(nullptr), comboPriority(nullptr), dateStart(nullptr), dateEnd(nullptr),
      editLocation(nullptr), editCustomerName(nullptr), editCustomerContact(nullptr),
      editContactPhone(nullptr), editAcceptanceUnit(nullptr), editBudget(nullptr),
      editContractAmount(nullptr), editActualCost(nullptr), editPaymentReceived(nullptr),
      sliderProgress(nullptr), labelProgressValue(nullptr), labelProgressHint(nullptr),
      editProjectManager(nullptr), editTeamMembers(nullptr), editTags(nullptr),
      editDescription(nullptr), editRemarks(nullptr), btnSave(nullptr), btnCancel(nullptr), m_isDark(false)
{
    initUI();
    updateTheme();
    connect(eTheme, &ElaTheme::themeModeChanged, this, [this]() { updateTheme(); });
}

ProjectEditDialog::~ProjectEditDialog() {}

void ProjectEditDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    // 确保对话框显示时应用正确的主题
    updateTheme();
}

void ProjectEditDialog::initUI() {
    QString title;
    switch (m_mode) {
        case AddMode: title = QString::fromUtf8("新增项目"); break;
        case EditMode: title = QString::fromUtf8("编辑项目"); break;
        case ViewMode: title = QString::fromUtf8("查看项目"); break;
    }
    setWindowTitle(title);
    setMinimumSize(780, 680);
    resize(860, 750);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(24);
    mainLayout->setContentsMargins(28, 28, 28, 28);

    // 标题
    ElaText *titleLabel = new ElaText(title, this);
    titleLabel->setTextPixelSize(22);
    mainLayout->addWidget(titleLabel);

    // Tab Widget
    m_tabWidget = new QTabWidget(this);
    m_tabWidget->addTab(createBasicInfoTab(), QString::fromUtf8("基本信息"));
    m_tabWidget->addTab(createCustomerInfoTab(), QString::fromUtf8("客户信息"));
    m_tabWidget->addTab(createFinanceTab(), QString::fromUtf8("财务信息"));
    m_tabWidget->addTab(createProgressTab(), QString::fromUtf8("进度与团队"));
    m_tabWidget->addTab(createRemarkTab(), QString::fromUtf8("描述与备注"));
    mainLayout->addWidget(m_tabWidget, 1);

    // 底部按钮
    QFrame *buttonFrame = new QFrame(this);
    QHBoxLayout *btnLayout = new QHBoxLayout(buttonFrame);
    btnLayout->setContentsMargins(0, 16, 0, 0);
    
    ElaText *hintLabel = new ElaText(QString::fromUtf8("* 为必填项"), this);
    hintLabel->setTextPixelSize(12);
    btnLayout->addWidget(hintLabel);
    btnLayout->addStretch();

    btnSave = new ElaPushButton(m_mode == ViewMode ? QString::fromUtf8("确定") : QString::fromUtf8("保存"), this);
    btnSave->setMinimumWidth(120);
    btnSave->setFixedHeight(40);
    connect(btnSave, &ElaPushButton::clicked, this, &ProjectEditDialog::onSaveClicked);
    btnLayout->addWidget(btnSave);

    if (m_mode != ViewMode) {
        btnCancel = new ElaPushButton(QString::fromUtf8("取消"), this);
        btnCancel->setMinimumWidth(100);
        btnCancel->setFixedHeight(40);
        connect(btnCancel, &ElaPushButton::clicked, this, &ProjectEditDialog::onCancelClicked);
        btnLayout->addWidget(btnCancel);
    }
    mainLayout->addWidget(buttonFrame);
}

QWidget* ProjectEditDialog::createBasicInfoTab() {
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setSpacing(24);
    layout->setContentsMargins(24, 28, 24, 28);

    // 项目名称
    QVBoxLayout *nameGroup = new QVBoxLayout();
    nameGroup->setSpacing(10);
    ElaText *nameLabel = new ElaText(QString::fromUtf8("项目名称 *"), tab);
    nameLabel->setTextPixelSize(14);
    nameGroup->addWidget(nameLabel);
    editProjectName = new ElaLineEdit(tab);
    editProjectName->setPlaceholderText(QString::fromUtf8("请输入项目名称"));
    editProjectName->setFixedHeight(40);
    nameGroup->addWidget(editProjectName);
    layout->addLayout(nameGroup);

    // 项目编号和类别
    QHBoxLayout *codeRow = new QHBoxLayout();
    codeRow->setSpacing(24);
    
    QVBoxLayout *codeGroup = new QVBoxLayout();
    codeGroup->setSpacing(10);
    ElaText *codeLabel = new ElaText(QString::fromUtf8("项目编号"), tab);
    codeLabel->setTextPixelSize(14);
    codeGroup->addWidget(codeLabel);
    editProjectCode = new ElaLineEdit(tab);
    editProjectCode->setPlaceholderText(QString::fromUtf8("如：XM-2024-001"));
    editProjectCode->setFixedHeight(40);
    codeGroup->addWidget(editProjectCode);
    codeRow->addLayout(codeGroup);
    
    QVBoxLayout *catGroup = new QVBoxLayout();
    catGroup->setSpacing(10);
    ElaText *catLabel = new ElaText(QString::fromUtf8("项目类别"), tab);
    catLabel->setTextPixelSize(14);
    catGroup->addWidget(catLabel);
    comboCategory = new ElaComboBox(tab);
    comboCategory->addItems({QString::fromUtf8("请选择类别"), QString::fromUtf8("测控系统"), QString::fromUtf8("试验台"), QString::fromUtf8("检测设备"), QString::fromUtf8("维修维护"), QString::fromUtf8("软件开发"), QString::fromUtf8("技术服务"), QString::fromUtf8("其他")});
    comboCategory->setFixedWidth(220);
    comboCategory->setFixedHeight(40);
    catGroup->addWidget(comboCategory);
    codeRow->addLayout(catGroup);
    layout->addLayout(codeRow);

    // 状态和优先级
    QHBoxLayout *statusRow = new QHBoxLayout();
    statusRow->setSpacing(24);
    
    QVBoxLayout *statusGroup = new QVBoxLayout();
    statusGroup->setSpacing(10);
    ElaText *statusLabel = new ElaText(QString::fromUtf8("项目状态 *"), tab);
    statusLabel->setTextPixelSize(14);
    statusGroup->addWidget(statusLabel);
    comboStatus = new ElaComboBox(tab);
    comboStatus->addItems({QString::fromUtf8("未开始"), QString::fromUtf8("进行中"), QString::fromUtf8("已完成"), QString::fromUtf8("已暂停"), QString::fromUtf8("已逾期"), QString::fromUtf8("推迟中"), QString::fromUtf8("已取消")});
    comboStatus->setFixedWidth(180);
    comboStatus->setFixedHeight(40);
    connect(comboStatus, QOverload<const QString&>::of(&QComboBox::currentTextChanged), this, &ProjectEditDialog::onStatusChanged);
    statusGroup->addWidget(comboStatus);
    statusRow->addLayout(statusGroup);
    
    QVBoxLayout *priGroup = new QVBoxLayout();
    priGroup->setSpacing(10);
    ElaText *priLabel = new ElaText(QString::fromUtf8("优先级 *"), tab);
    priLabel->setTextPixelSize(14);
    priGroup->addWidget(priLabel);
    comboPriority = new ElaComboBox(tab);
    comboPriority->addItems({QString::fromUtf8("低"), QString::fromUtf8("普通"), QString::fromUtf8("高"), QString::fromUtf8("紧急")});
    comboPriority->setCurrentIndex(1);
    comboPriority->setFixedWidth(160);
    comboPriority->setFixedHeight(40);
    priGroup->addWidget(comboPriority);
    statusRow->addLayout(priGroup);
    statusRow->addStretch();
    layout->addLayout(statusRow);

    // 日期范围
    QHBoxLayout *dateRow = new QHBoxLayout();
    dateRow->setSpacing(24);
    
    QVBoxLayout *startGroup = new QVBoxLayout();
    startGroup->setSpacing(10);
    ElaText *startLabel = new ElaText(QString::fromUtf8("开始日期 *"), tab);
    startLabel->setTextPixelSize(14);
    startGroup->addWidget(startLabel);
    dateStart = new ElaCalendarPicker(tab);
    dateStart->setSelectedDate(QDate::currentDate());
    dateStart->setFixedHeight(40);
    dateStart->setFixedWidth(170);
    startGroup->addWidget(dateStart);
    dateRow->addLayout(startGroup);
    
    QVBoxLayout *endGroup = new QVBoxLayout();
    endGroup->setSpacing(10);
    ElaText *endLabel = new ElaText(QString::fromUtf8("结束日期 *"), tab);
    endLabel->setTextPixelSize(14);
    endGroup->addWidget(endLabel);
    dateEnd = new ElaCalendarPicker(tab);
    dateEnd->setSelectedDate(QDate::currentDate().addMonths(3));
    dateEnd->setFixedHeight(40);
    dateEnd->setFixedWidth(170);
    endGroup->addWidget(dateEnd);
    dateRow->addLayout(endGroup);
    dateRow->addStretch();
    layout->addLayout(dateRow);

    // 项目地点
    QVBoxLayout *locGroup = new QVBoxLayout();
    locGroup->setSpacing(10);
    ElaText *locLabel = new ElaText(QString::fromUtf8("项目地点"), tab);
    locLabel->setTextPixelSize(14);
    locGroup->addWidget(locLabel);
    editLocation = new ElaLineEdit(tab);
    editLocation->setPlaceholderText(QString::fromUtf8("项目实施地点"));
    editLocation->setFixedHeight(40);
    locGroup->addWidget(editLocation);
    layout->addLayout(locGroup);
    
    layout->addStretch();
    scrollArea->setWidget(tab);
    return scrollArea;
}

QWidget* ProjectEditDialog::createCustomerInfoTab() {
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setSpacing(24);
    layout->setContentsMargins(24, 28, 24, 28);

    // 客户名称
    QVBoxLayout *nameGroup = new QVBoxLayout();
    nameGroup->setSpacing(10);
    ElaText *nameLabel = new ElaText(QString::fromUtf8("客户名称 *"), tab);
    nameLabel->setTextPixelSize(14);
    nameGroup->addWidget(nameLabel);
    editCustomerName = new ElaLineEdit(tab);
    editCustomerName->setPlaceholderText(QString::fromUtf8("请输入客户单位全称"));
    editCustomerName->setFixedHeight(40);
    nameGroup->addWidget(editCustomerName);
    layout->addLayout(nameGroup);

    // 项目客户名和联系电话
    QHBoxLayout *contactRow = new QHBoxLayout();
    contactRow->setSpacing(24);
    
    QVBoxLayout *contactGroup = new QVBoxLayout();
    contactGroup->setSpacing(10);
    ElaText *contactLabel = new ElaText(QString::fromUtf8("项目客户名"), tab);
    contactLabel->setTextPixelSize(14);
    contactGroup->addWidget(contactLabel);
    editCustomerContact = new ElaLineEdit(tab);
    editCustomerContact->setPlaceholderText(QString::fromUtf8("客户方项目负责人姓名"));
    editCustomerContact->setFixedHeight(40);
    contactGroup->addWidget(editCustomerContact);
    contactRow->addLayout(contactGroup);
    
    QVBoxLayout *phoneGroup = new QVBoxLayout();
    phoneGroup->setSpacing(10);
    ElaText *phoneLabel = new ElaText(QString::fromUtf8("联系电话"), tab);
    phoneLabel->setTextPixelSize(14);
    phoneGroup->addWidget(phoneLabel);
    editContactPhone = new ElaLineEdit(tab);
    editContactPhone->setPlaceholderText(QString::fromUtf8("手机或座机号码"));
    editContactPhone->setFixedHeight(40);
    editContactPhone->setFixedWidth(220);
    phoneGroup->addWidget(editContactPhone);
    contactRow->addLayout(phoneGroup);
    layout->addLayout(contactRow);

    // 验收单位
    QVBoxLayout *acceptGroup = new QVBoxLayout();
    acceptGroup->setSpacing(10);
    ElaText *acceptLabel = new ElaText(QString::fromUtf8("验收单位"), tab);
    acceptLabel->setTextPixelSize(14);
    acceptGroup->addWidget(acceptLabel);
    editAcceptanceUnit = new ElaLineEdit(tab);
    editAcceptanceUnit->setPlaceholderText(QString::fromUtf8("项目验收单位名称"));
    editAcceptanceUnit->setFixedHeight(40);
    acceptGroup->addWidget(editAcceptanceUnit);
    layout->addLayout(acceptGroup);

    // 提示卡片 - 淡蓝色
    QFrame *tipCard = new QFrame(tab);
    tipCard->setObjectName("TipCard");
    tipCard->setStyleSheet(
        "QFrame#TipCard {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #eff6ff, stop:1 #dbeafe);"
        "  border: 1px solid #93c5fd;"
        "  border-radius: 12px;"
        "  border-left: 4px solid #3b82f6;"
        "}"
    );
    QHBoxLayout *tipLayout = new QHBoxLayout(tipCard);
    tipLayout->setContentsMargins(16, 14, 16, 14);
    tipLayout->setSpacing(12);
    
    // 图标容器
    QFrame *iconFrame = new QFrame(tipCard);
    iconFrame->setFixedSize(36, 36);
    iconFrame->setStyleSheet(
        "QFrame { background: #3b82f6; border-radius: 18px; }"
    );
    QVBoxLayout *iconLayout = new QVBoxLayout(iconFrame);
    iconLayout->setContentsMargins(0, 0, 0, 0);
    QLabel *tipIcon = new QLabel(QString::fromUtf8("i"), iconFrame);
    tipIcon->setAlignment(Qt::AlignCenter);
    tipIcon->setStyleSheet("font-size: 16px; font-weight: bold; color: white; background: transparent;");
    iconLayout->addWidget(tipIcon);
    tipLayout->addWidget(iconFrame);
    
    // 文字内容
    QVBoxLayout *textLayout = new QVBoxLayout();
    textLayout->setSpacing(4);
    QLabel *tipTitle = new QLabel(QString::fromUtf8("提示"), tipCard);
    tipTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #1e40af; background: transparent;");
    textLayout->addWidget(tipTitle);
    QLabel *tipText = new QLabel(QString::fromUtf8("项目客户名是指客户方项目负责人，用于日常项目对接联系。"), tipCard);
    tipText->setStyleSheet("font-size: 13px; color: #3b82f6; background: transparent;");
    tipText->setWordWrap(true);
    textLayout->addWidget(tipText);
    tipLayout->addLayout(textLayout, 1);
    
    layout->addWidget(tipCard);
    
    layout->addStretch();
    scrollArea->setWidget(tab);
    return scrollArea;
}

QWidget* ProjectEditDialog::createFinanceTab() {
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setSpacing(24);
    layout->setContentsMargins(24, 28, 24, 28);

    // 预算和合同金额
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->setSpacing(24);
    
    QVBoxLayout *budgetGroup = new QVBoxLayout();
    budgetGroup->setSpacing(10);
    ElaText *budgetLabel = new ElaText(QString::fromUtf8("项目预算（元）"), tab);
    budgetLabel->setTextPixelSize(14);
    budgetGroup->addWidget(budgetLabel);
    editBudget = new ElaLineEdit(tab);
    editBudget->setPlaceholderText(QString::fromUtf8("请输入金额"));
    editBudget->setFixedHeight(40);
    budgetGroup->addWidget(editBudget);
    row1->addLayout(budgetGroup);
    
    QVBoxLayout *contractGroup = new QVBoxLayout();
    contractGroup->setSpacing(10);
    ElaText *contractLabel = new ElaText(QString::fromUtf8("合同金额（元）"), tab);
    contractLabel->setTextPixelSize(14);
    contractGroup->addWidget(contractLabel);
    editContractAmount = new ElaLineEdit(tab);
    editContractAmount->setPlaceholderText(QString::fromUtf8("请输入金额"));
    editContractAmount->setFixedHeight(40);
    contractGroup->addWidget(editContractAmount);
    row1->addLayout(contractGroup);
    layout->addLayout(row1);

    // 实际成本和已收款
    QHBoxLayout *row2 = new QHBoxLayout();
    row2->setSpacing(24);
    
    QVBoxLayout *costGroup = new QVBoxLayout();
    costGroup->setSpacing(10);
    ElaText *costLabel = new ElaText(QString::fromUtf8("实际成本（元）"), tab);
    costLabel->setTextPixelSize(14);
    costGroup->addWidget(costLabel);
    editActualCost = new ElaLineEdit(tab);
    editActualCost->setPlaceholderText(QString::fromUtf8("请输入金额"));
    editActualCost->setFixedHeight(40);
    costGroup->addWidget(editActualCost);
    row2->addLayout(costGroup);
    
    QVBoxLayout *paymentGroup = new QVBoxLayout();
    paymentGroup->setSpacing(10);
    ElaText *paymentLabel = new ElaText(QString::fromUtf8("已收款项（元）"), tab);
    paymentLabel->setTextPixelSize(14);
    paymentGroup->addWidget(paymentLabel);
    editPaymentReceived = new ElaLineEdit(tab);
    editPaymentReceived->setPlaceholderText(QString::fromUtf8("请输入金额"));
    editPaymentReceived->setFixedHeight(40);
    paymentGroup->addWidget(editPaymentReceived);
    row2->addLayout(paymentGroup);
    layout->addLayout(row2);

    // 提示卡片 - 淡蓝色
    QFrame *tipCard = new QFrame(tab);
    tipCard->setObjectName("TipCard");
    tipCard->setStyleSheet(
        "QFrame#TipCard {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #eff6ff, stop:1 #dbeafe);"
        "  border: 1px solid #93c5fd;"
        "  border-radius: 12px;"
        "  border-left: 4px solid #3b82f6;"
        "}"
    );
    QHBoxLayout *tipLayout = new QHBoxLayout(tipCard);
    tipLayout->setContentsMargins(16, 14, 16, 14);
    tipLayout->setSpacing(12);
    
    // 图标容器
    QFrame *iconFrame = new QFrame(tipCard);
    iconFrame->setFixedSize(36, 36);
    iconFrame->setStyleSheet(
        "QFrame { background: #3b82f6; border-radius: 18px; }"
    );
    QVBoxLayout *iconLayout = new QVBoxLayout(iconFrame);
    iconLayout->setContentsMargins(0, 0, 0, 0);
    QLabel *tipIcon = new QLabel(QString::fromUtf8("$"), iconFrame);
    tipIcon->setAlignment(Qt::AlignCenter);
    tipIcon->setStyleSheet("font-size: 16px; font-weight: bold; color: white; background: transparent;");
    iconLayout->addWidget(tipIcon);
    tipLayout->addWidget(iconFrame);
    
    // 文字内容
    QVBoxLayout *textLayout = new QVBoxLayout();
    textLayout->setSpacing(4);
    QLabel *tipTitle = new QLabel(QString::fromUtf8("说明"), tipCard);
    tipTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #1e40af; background: transparent;");
    textLayout->addWidget(tipTitle);
    QLabel *tipText = new QLabel(QString::fromUtf8("所有金额单位为人民币元，系统会自动在表格中以万元显示。"), tipCard);
    tipText->setStyleSheet("font-size: 13px; color: #3b82f6; background: transparent;");
    tipText->setWordWrap(true);
    textLayout->addWidget(tipText);
    tipLayout->addLayout(textLayout, 1);
    
    layout->addWidget(tipCard);
    
    layout->addStretch();
    scrollArea->setWidget(tab);
    return scrollArea;
}

QWidget* ProjectEditDialog::createProgressTab() {
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setSpacing(24);
    layout->setContentsMargins(24, 28, 24, 28);

    // 进度滑块
    QVBoxLayout *progressGroup = new QVBoxLayout();
    progressGroup->setSpacing(14);
    
    QHBoxLayout *progressHeader = new QHBoxLayout();
    ElaText *progressLabel = new ElaText(QString::fromUtf8("项目进度"), tab);
    progressLabel->setTextPixelSize(14);
    progressHeader->addWidget(progressLabel);
    progressHeader->addStretch();
    labelProgressValue = new QLabel("0%", tab);
    labelProgressValue->setStyleSheet("font-size: 28px; font-weight: bold; color: #ef4444;");
    progressHeader->addWidget(labelProgressValue);
    progressGroup->addLayout(progressHeader);
    
    sliderProgress = new ElaSlider(Qt::Horizontal, tab);
    sliderProgress->setRange(0, 100);
    sliderProgress->setValue(0);
    sliderProgress->setFixedHeight(36);
    connect(sliderProgress, &ElaSlider::valueChanged, this, &ProjectEditDialog::onProgressChanged);
    progressGroup->addWidget(sliderProgress);
    
    labelProgressHint = new QLabel(QString::fromUtf8("拖动滑块调整项目进度"), tab);
    labelProgressHint->setObjectName("HintLabel");
    progressGroup->addWidget(labelProgressHint);
    layout->addLayout(progressGroup);

    // 项目经理
    QVBoxLayout *managerGroup = new QVBoxLayout();
    managerGroup->setSpacing(10);
    ElaText *managerLabel = new ElaText(QString::fromUtf8("项目经理"), tab);
    managerLabel->setTextPixelSize(14);
    managerGroup->addWidget(managerLabel);
    editProjectManager = new ElaLineEdit(tab);
    editProjectManager->setPlaceholderText(QString::fromUtf8("我方项目负责人姓名"));
    editProjectManager->setFixedHeight(40);
    managerGroup->addWidget(editProjectManager);
    layout->addLayout(managerGroup);

    // 团队成员
    QVBoxLayout *teamGroup = new QVBoxLayout();
    teamGroup->setSpacing(10);
    ElaText *teamLabel = new ElaText(QString::fromUtf8("团队成员"), tab);
    teamLabel->setTextPixelSize(14);
    teamGroup->addWidget(teamLabel);
    editTeamMembers = new ElaLineEdit(tab);
    editTeamMembers->setPlaceholderText(QString::fromUtf8("多人用逗号分隔，如：张三, 李四, 王五"));
    editTeamMembers->setFixedHeight(40);
    teamGroup->addWidget(editTeamMembers);
    layout->addLayout(teamGroup);

    // 项目标签
    QVBoxLayout *tagGroup = new QVBoxLayout();
    tagGroup->setSpacing(10);
    ElaText *tagLabel = new ElaText(QString::fromUtf8("项目标签"), tab);
    tagLabel->setTextPixelSize(14);
    tagGroup->addWidget(tagLabel);
    editTags = new ElaLineEdit(tab);
    editTags->setPlaceholderText(QString::fromUtf8("用逗号分隔，如：航空, 测控, 重点项目"));
    editTags->setFixedHeight(40);
    tagGroup->addWidget(editTags);
    layout->addLayout(tagGroup);
    
    layout->addStretch();
    scrollArea->setWidget(tab);
    return scrollArea;
}

QWidget* ProjectEditDialog::createRemarkTab() {
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);
    layout->setSpacing(24);
    layout->setContentsMargins(24, 28, 24, 28);

    // 项目描述
    QVBoxLayout *descGroup = new QVBoxLayout();
    descGroup->setSpacing(10);
    ElaText *descLabel = new ElaText(QString::fromUtf8("项目描述"), tab);
    descLabel->setTextPixelSize(14);
    descGroup->addWidget(descLabel);
    editDescription = new QTextEdit(tab);
    editDescription->setObjectName("ElaTextEdit");
    editDescription->setPlaceholderText(QString::fromUtf8("详细描述项目的目标、范围、主要工作内容..."));
    editDescription->setMinimumHeight(160);
    descGroup->addWidget(editDescription);
    layout->addLayout(descGroup);

    // 备注信息
    QVBoxLayout *remarkGroup = new QVBoxLayout();
    remarkGroup->setSpacing(10);
    ElaText *remarkLabel = new ElaText(QString::fromUtf8("备注信息"), tab);
    remarkLabel->setTextPixelSize(14);
    remarkGroup->addWidget(remarkLabel);
    editRemarks = new QTextEdit(tab);
    editRemarks->setObjectName("ElaTextEdit");
    editRemarks->setPlaceholderText(QString::fromUtf8("其他需要记录的信息..."));
    editRemarks->setMinimumHeight(140);
    remarkGroup->addWidget(editRemarks);
    layout->addLayout(remarkGroup);
    
    layout->addStretch();
    scrollArea->setWidget(tab);
    return scrollArea;
}

void ProjectEditDialog::updateTheme() {
    // 获取当前主题模式
    m_isDark = eTheme->isDarkMode();
    
    // 淡黄色背景 - 其他样式与Cabinet_EditDialog一致
    QString bgColor = m_isDark ? "#1f1f1f" : "#fdf8e8";
    QString surfaceColor = eTheme->surfaceColor().name();
    QString textColor = eTheme->textColor().name();
    QString borderColor = eTheme->borderColor().name();
    QString primaryColor = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QDialog { background: %1; }"
        "QLabel { color: %2; }"
        "QLineEdit { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QTextEdit { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QTextEdit#ElaTextEdit { background: %3; color: %2; border: 1px solid %4; border-radius: 8px; padding: 10px; }"
        "QPlainTextEdit { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QComboBox { background: %3; color: %2; border: 1px solid %4; border-radius: 4px; padding: 6px; }"
        "QTabWidget::pane { background: %3; border: 1px solid %4; border-radius: 8px; }"
        "QTabBar::tab { background: %3; color: %2; padding: 10px 24px; margin-right: 2px; border-top-left-radius: 6px; border-top-right-radius: 6px; font-size: 13px; }"
        "QTabBar::tab:selected { background: %5; color: white; font-weight: bold; }"
        "QTabBar::tab:hover:!selected { background: %4; }"
        "QTableView { background: %3; alternate-background-color: %1; color: %2; gridline-color: %4; }"
        "QHeaderView::section { background: %3; color: %2; border: 1px solid %4; padding: 6px; font-weight: bold; }"
        "QScrollArea { background: transparent; border: none; }"
        "QFrame { background: transparent; border: none; }"
    ).arg(bgColor, textColor, surfaceColor, borderColor, primaryColor));
    
    // 单独设置项目描述和备注的TextEdit样式（因为在ScrollArea内可能不会继承）
    QString textEditStyle = QString(
        "background: %1; color: %2; border: 1px solid %3; border-radius: 8px; padding: 10px;"
    ).arg(surfaceColor, textColor, borderColor);
    
    if (editDescription) {
        editDescription->setStyleSheet(textEditStyle);
    }
    if (editRemarks) {
        editRemarks->setStyleSheet(textEditStyle);
    }
    
    // 更新提示卡片(TipCard)样式
    QString tipCardStyle = m_isDark ?
        "QFrame#TipCard {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #1e3a5f, stop:1 #1e3a5f);"
        "  border: 1px solid #3b82f6;"
        "  border-radius: 12px;"
        "  border-left: 4px solid #60a5fa;"
        "}" :
        "QFrame#TipCard {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #eff6ff, stop:1 #dbeafe);"
        "  border: 1px solid #93c5fd;"
        "  border-radius: 12px;"
        "  border-left: 4px solid #3b82f6;"
        "}";
    
    QList<QFrame*> tipCards = findChildren<QFrame*>("TipCard");
    for (QFrame *card : tipCards) {
        card->setStyleSheet(tipCardStyle);
        // 更新卡片内的iconFrame（圆形图标背景）
        QList<QFrame*> iconFrames = card->findChildren<QFrame*>();
        for (QFrame *frame : iconFrames) {
            if (frame->objectName() != "TipCard") {
                frame->setStyleSheet("QFrame { background: #3b82f6; border-radius: 18px; }");
            }
        }
        // 更新卡片内的标签颜色
        QList<QLabel*> cardLabels = card->findChildren<QLabel*>();
        for (QLabel *label : cardLabels) {
            QString text = label->text();
            if (text == "i" || text == "$") {
                // 图标保持白色
                label->setStyleSheet("font-size: 16px; font-weight: bold; color: white; background: transparent;");
            } else if (text == QString::fromUtf8("提示") || text == QString::fromUtf8("说明")) {
                // 标题
                label->setStyleSheet(QString("font-size: 14px; font-weight: bold; color: %1; background: transparent;")
                    .arg(m_isDark ? "#93c5fd" : "#1e40af"));
            } else {
                // 内容文字
                label->setStyleSheet(QString("font-size: 13px; color: %1; background: transparent;")
                    .arg(m_isDark ? "#60a5fa" : "#3b82f6"));
            }
        }
    }
    
    // 更新所有ElaText标签的颜色
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent;").arg(textColor));
    }
    
    // 更新所有QLabel标签的颜色 - 只让*符号标红（跳过TipCard内的标签）
    QString subTextColor = m_isDark ? "#9ca3af" : "#6b7280";
    QList<QLabel*> labels = findChildren<QLabel*>();
    for (QLabel *label : labels) {
        // 跳过TipCard内部的标签（已在上面单独处理）
        QWidget *parent = label->parentWidget();
        bool isInTipCard = false;
        while (parent) {
            if (parent->objectName() == "TipCard") {
                isInTipCard = true;
                break;
            }
            parent = parent->parentWidget();
        }
        if (isInTipCard) continue;
        
        QString labelText = label->text();
        QString objName = label->objectName();
        
        // HintLabel使用次要文字颜色
        if (objName == "HintLabel") {
            label->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent;").arg(subTextColor));
            continue;
        }
        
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

void ProjectEditDialog::setDatabase(QSqlDatabase database) { m_db = database; }

void ProjectEditDialog::setProjectData(const ProjectInfo &project) {
    m_projectId = project.id;
    m_projectIdStr = project.projectId;
    editProjectName->setText(project.projectName);
    editProjectCode->setText(project.projectCode);
    int catIndex = comboCategory->findText(project.categoryName);
    if (catIndex >= 0) comboCategory->setCurrentIndex(catIndex);
    int statusIndex = comboStatus->findText(project.status);
    if (statusIndex >= 0) comboStatus->setCurrentIndex(statusIndex);
    int priIndex = comboPriority->findText(project.priority);
    if (priIndex >= 0) comboPriority->setCurrentIndex(priIndex);
    if (!project.startDate.isEmpty()) dateStart->setSelectedDate(QDate::fromString(project.startDate, "yyyy-MM-dd"));
    if (!project.endDate.isEmpty()) dateEnd->setSelectedDate(QDate::fromString(project.endDate, "yyyy-MM-dd"));
    editLocation->setText(project.projectLocation);
    editCustomerName->setText(project.customerName);
    editCustomerContact->setText(project.customerContact);
    editContactPhone->setText(project.contactPhone);
    editAcceptanceUnit->setText(project.acceptanceUnit);
    editBudget->setText(project.budget > 0 ? QString::number(project.budget, 'f', 2) : "");
    editContractAmount->setText(project.contractAmount > 0 ? QString::number(project.contractAmount, 'f', 2) : "");
    editActualCost->setText(project.actualCost > 0 ? QString::number(project.actualCost, 'f', 2) : "");
    editPaymentReceived->setText(project.paymentReceived > 0 ? QString::number(project.paymentReceived, 'f', 2) : "");
    sliderProgress->setValue(project.progress);
    editProjectManager->setText(project.projectManager);
    editTeamMembers->setText(project.teamMembers);
    editTags->setText(project.tags);
    editDescription->setPlainText(project.projectDescription);
    editRemarks->setPlainText(project.remarks);
}

ProjectInfo ProjectEditDialog::getProjectData() const {
    ProjectInfo project;
    project.id = m_projectId;
    project.projectId = m_projectIdStr;
    project.projectName = editProjectName->text().trimmed();
    project.projectCode = editProjectCode->text().trimmed();
    project.categoryName = comboCategory->currentIndex() > 0 ? comboCategory->currentText() : "";
    project.status = comboStatus->currentText();
    project.priority = comboPriority->currentText();
    project.startDate = dateStart->selectedDate().toString("yyyy-MM-dd");
    project.endDate = dateEnd->selectedDate().toString("yyyy-MM-dd");
    project.projectLocation = editLocation->text().trimmed();
    project.customerName = editCustomerName->text().trimmed();
    project.customerContact = editCustomerContact->text().trimmed();
    project.contactPhone = editContactPhone->text().trimmed();
    project.acceptanceUnit = editAcceptanceUnit->text().trimmed();
    project.budget = editBudget->text().toDouble();
    project.contractAmount = editContractAmount->text().toDouble();
    project.actualCost = editActualCost->text().toDouble();
    project.paymentReceived = editPaymentReceived->text().toDouble();
    project.progress = sliderProgress->value();
    project.projectManager = editProjectManager->text().trimmed();
    project.teamMembers = editTeamMembers->text().trimmed();
    project.tags = editTags->text().trimmed();
    project.projectDescription = editDescription->toPlainText().trimmed();
    project.remarks = editRemarks->toPlainText().trimmed();
    return project;
}

bool ProjectEditDialog::validateInput() {
    if (editProjectName->text().trimmed().isEmpty()) {
        showValidationError(QString::fromUtf8("请输入项目名称"), 0);
        editProjectName->setFocus();
        return false;
    }
    if (editCustomerName->text().trimmed().isEmpty()) {
        showValidationError(QString::fromUtf8("请输入客户名称"), 1);
        editCustomerName->setFocus();
        return false;
    }
    if (dateEnd->selectedDate() < dateStart->selectedDate()) {
        showValidationError(QString::fromUtf8("结束日期不能早于开始日期"), 0);
        return false;
    }
    return true;
}

void ProjectEditDialog::showValidationError(const QString &message, int tabIndex) {
    m_tabWidget->setCurrentIndex(tabIndex);
    ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("验证失败"), message, 3000, this);
}

void ProjectEditDialog::onSaveClicked() {
    if (m_mode == ViewMode) { accept(); return; }
    if (validateInput()) accept();
}

void ProjectEditDialog::onCancelClicked() { reject(); }

void ProjectEditDialog::onProgressChanged(int value) {
    labelProgressValue->setText(QString("%1%").arg(value));
    QString color, hint;
    if (value >= 100) { color = "#22c55e"; hint = QString::fromUtf8("项目已完成！"); }
    else if (value >= 80) { color = "#22c55e"; hint = QString::fromUtf8("即将完成，继续加油！"); }
    else if (value >= 60) { color = "#3b82f6"; hint = QString::fromUtf8("进展顺利，保持节奏"); }
    else if (value >= 30) { color = "#f59e0b"; hint = QString::fromUtf8("项目进行中"); }
    else { color = "#ef4444"; hint = QString::fromUtf8("项目刚启动"); }
    labelProgressValue->setStyleSheet(QString("font-size: 28px; font-weight: bold; color: %1;").arg(color));
    labelProgressHint->setText(hint);
}

void ProjectEditDialog::onStatusChanged(const QString &status) {
    if (status == QString::fromUtf8("已完成")) sliderProgress->setValue(100);
    else if (status == QString::fromUtf8("未开始")) sliderProgress->setValue(0);
}
