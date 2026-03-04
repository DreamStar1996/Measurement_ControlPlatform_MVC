#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file Frm_Settings.cpp
 * @brief 设置对话框实现 - 使用AppSettings管理配置
 */

#include "Frm_Settings.h"
#include "AppSettings.h"
#include "ElaMessageBar.h"
#include <QApplication>
#include <QFont>

Frm_Settings::Frm_Settings(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("设置"));
    setFixedSize(540, 560);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    
    setupUI();
    loadSettings();
    updateTheme();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Frm_Settings::updateTheme);
}

Frm_Settings::~Frm_Settings()
{
}

void Frm_Settings::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(16);
    
    // 标签页
    m_tabWidget = new QTabWidget();
    
    QWidget *appearancePage = new QWidget();
    setupAppearancePage(appearancePage);
    m_tabWidget->addTab(appearancePage, QStringLiteral("外观"));
    
    QWidget *generalPage = new QWidget();
    setupGeneralPage(generalPage);
    m_tabWidget->addTab(generalPage, QStringLiteral("常规"));
    
    QWidget *dataPage = new QWidget();
    setupDataPage(dataPage);
    m_tabWidget->addTab(dataPage, QStringLiteral("数据"));
    
    mainLayout->addWidget(m_tabWidget);
    
    // 按钮区域
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    
    m_resetBtn = new ElaPushButton(QStringLiteral("恢复默认"));
    m_resetBtn->setFixedSize(90, 36);
    m_resetBtn->setLightStyle("#64748b", "#475569");
    connect(m_resetBtn, &ElaPushButton::clicked, this, &Frm_Settings::onResetClicked);
    btnLayout->addWidget(m_resetBtn);
    
    btnLayout->addSpacing(10);
    
    m_cancelBtn = new ElaPushButton(QStringLiteral("取消"));
    m_cancelBtn->setFixedSize(80, 36);
    m_cancelBtn->setLightStyle("#64748b", "#475569");
    connect(m_cancelBtn, &ElaPushButton::clicked, this, &Frm_Settings::onCancelClicked);
    btnLayout->addWidget(m_cancelBtn);
    
    m_applyBtn = new ElaPushButton(QStringLiteral("应用"));
    m_applyBtn->setFixedSize(80, 36);
    m_applyBtn->setLightStyle(eTheme->primaryColor().name(), eTheme->primaryColor().darker(110).name());
    connect(m_applyBtn, &ElaPushButton::clicked, this, &Frm_Settings::onApplyClicked);
    btnLayout->addWidget(m_applyBtn);
    
    mainLayout->addLayout(btnLayout);
}

void Frm_Settings::setupAppearancePage(QWidget *page)
{
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(16, 24, 16, 16);
    layout->setSpacing(28);
    
    // 主题设置
    QGroupBox *themeGroup = new QGroupBox(QStringLiteral("主题设置"));
    QVBoxLayout *themeLayout = new QVBoxLayout(themeGroup);
    themeLayout->setSpacing(20);
    themeLayout->setContentsMargins(20, 24, 20, 20);
    
    QHBoxLayout *themeRow = new QHBoxLayout();
    QLabel *themeLabel = new QLabel(QStringLiteral("界面主题:"));
    themeLabel->setFixedWidth(80);
    m_themeCombo = new ElaComboBox();
    m_themeCombo->addItem(QStringLiteral("浅色模式"));
    m_themeCombo->addItem(QStringLiteral("深色模式"));
    m_themeCombo->setFixedWidth(160);
    connect(m_themeCombo, QOverload<int>::of(&ElaComboBox::currentIndexChanged), this, &Frm_Settings::onThemeChanged);
    themeRow->addWidget(themeLabel);
    themeRow->addWidget(m_themeCombo);
    themeRow->addStretch();
    themeLayout->addLayout(themeRow);
    
    QHBoxLayout *colorRow = new QHBoxLayout();
    QLabel *colorLabel = new QLabel(QStringLiteral("主题色:"));
    colorLabel->setFixedWidth(80);
    m_primaryColorCombo = new ElaComboBox();
    m_primaryColorCombo->addItem(QStringLiteral("靛蓝色"));
    m_primaryColorCombo->addItem(QStringLiteral("蓝色"));
    m_primaryColorCombo->addItem(QStringLiteral("绿色"));
    m_primaryColorCombo->addItem(QStringLiteral("紫色"));
    m_primaryColorCombo->addItem(QStringLiteral("橙色"));
    m_primaryColorCombo->setFixedWidth(160);
    connect(m_primaryColorCombo, QOverload<int>::of(&ElaComboBox::currentIndexChanged), this, &Frm_Settings::onPrimaryColorChanged);
    colorRow->addWidget(colorLabel);
    colorRow->addWidget(m_primaryColorCombo);
    colorRow->addStretch();
    themeLayout->addLayout(colorRow);
    
    layout->addWidget(themeGroup);
    
    // 字体设置
    QGroupBox *fontGroup = new QGroupBox(QStringLiteral("字体设置"));
    QVBoxLayout *fontLayout = new QVBoxLayout(fontGroup);
    fontLayout->setContentsMargins(20, 24, 20, 20);
    
    QHBoxLayout *fontRow = new QHBoxLayout();
    QLabel *fontLabel = new QLabel(QStringLiteral("字体大小:"));
    fontLabel->setFixedWidth(80);
    m_fontSizeSlider = new ElaSlider(Qt::Horizontal);
    m_fontSizeSlider->setRange(8, 16);
    m_fontSizeSlider->setValue(10);
    m_fontSizeSlider->setFixedWidth(160);
    connect(m_fontSizeSlider, &ElaSlider::valueChanged, this, &Frm_Settings::onFontSizeChanged);
    m_fontSizeLabel = new QLabel("10");
    m_fontSizeLabel->setFixedWidth(30);
    fontRow->addWidget(fontLabel);
    fontRow->addWidget(m_fontSizeSlider);
    fontRow->addWidget(m_fontSizeLabel);
    fontRow->addStretch();
    fontLayout->addLayout(fontRow);
    
    layout->addWidget(fontGroup);
    layout->addStretch();
}

void Frm_Settings::setupGeneralPage(QWidget *page)
{
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(16, 24, 16, 16);
    layout->setSpacing(28);
    
    // 启动设置
    QGroupBox *startGroup = new QGroupBox(QStringLiteral("启动设置"));
    QVBoxLayout *startLayout = new QVBoxLayout(startGroup);
    startLayout->setSpacing(20);
    startLayout->setContentsMargins(20, 24, 20, 20);
    
    m_startMaximizedCheck = new ElaCheckBox(QStringLiteral("启动时最大化窗口"));
    startLayout->addWidget(m_startMaximizedCheck);
    
    m_showWelcomeCheck = new ElaCheckBox(QStringLiteral("显示欢迎页面"));
    m_showWelcomeCheck->setChecked(true);
    startLayout->addWidget(m_showWelcomeCheck);
    
    m_rememberWindowPosCheck = new ElaCheckBox(QStringLiteral("记住窗口位置和大小"));
    m_rememberWindowPosCheck->setChecked(true);
    startLayout->addWidget(m_rememberWindowPosCheck);
    
    layout->addWidget(startGroup);
    
    // 消息设置
    QGroupBox *messageGroup = new QGroupBox(QStringLiteral("消息设置"));
    QVBoxLayout *messageLayout = new QVBoxLayout(messageGroup);
    messageLayout->setSpacing(20);
    messageLayout->setContentsMargins(20, 24, 20, 20);
    
    QHBoxLayout *msgDurationRow = new QHBoxLayout();
    QLabel *msgLabel = new QLabel(QStringLiteral("消息显示时间(秒):"));
    msgLabel->setFixedWidth(120);
    m_messageDurationSpin = new ElaSpinBox();
    m_messageDurationSpin->setRange(1, 30);
    m_messageDurationSpin->setValue(3);
    m_messageDurationSpin->setFixedWidth(110);
    msgDurationRow->addWidget(msgLabel);
    msgDurationRow->addWidget(m_messageDurationSpin);
    msgDurationRow->addStretch();
    messageLayout->addLayout(msgDurationRow);
    
    QLabel *hintLabel = new QLabel(QStringLiteral("提示：消息框底部会显示倒计时进度条"));
    hintLabel->setStyleSheet("color: #9CA3AF; font-size: 12px;");
    messageLayout->addWidget(hintLabel);
    
    layout->addWidget(messageGroup);
    layout->addStretch();
}

void Frm_Settings::setupDataPage(QWidget *page)
{
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(16, 24, 16, 16);
    layout->setSpacing(28);
    
    // 自动刷新
    QGroupBox *refreshGroup = new QGroupBox(QStringLiteral("数据刷新"));
    QVBoxLayout *refreshLayout = new QVBoxLayout(refreshGroup);
    refreshLayout->setSpacing(20);
    refreshLayout->setContentsMargins(20, 24, 20, 20);
    
    m_autoRefreshCheck = new ElaCheckBox(QStringLiteral("自动刷新数据"));
    m_autoRefreshCheck->setChecked(true);
    connect(m_autoRefreshCheck, &ElaCheckBox::toggled, this, &Frm_Settings::onAutoRefreshChanged);
    refreshLayout->addWidget(m_autoRefreshCheck);
    
    QHBoxLayout *intervalRow = new QHBoxLayout();
    QLabel *intervalLabel = new QLabel(QStringLiteral("刷新间隔(秒):"));
    intervalLabel->setFixedWidth(100);
    m_refreshIntervalSpin = new ElaSpinBox();
    m_refreshIntervalSpin->setRange(5, 300);
    m_refreshIntervalSpin->setValue(30);
    m_refreshIntervalSpin->setFixedWidth(110);
    intervalRow->addWidget(intervalLabel);
    intervalRow->addWidget(m_refreshIntervalSpin);
    intervalRow->addStretch();
    refreshLayout->addLayout(intervalRow);
    
    layout->addWidget(refreshGroup);
    
    // 自动保存
    QGroupBox *saveGroup = new QGroupBox(QStringLiteral("自动保存"));
    QVBoxLayout *saveLayout = new QVBoxLayout(saveGroup);
    saveLayout->setSpacing(20);
    saveLayout->setContentsMargins(20, 24, 20, 20);
    
    m_autoSaveCheck = new ElaCheckBox(QStringLiteral("启用自动保存"));
    saveLayout->addWidget(m_autoSaveCheck);
    
    QHBoxLayout *saveIntervalRow = new QHBoxLayout();
    QLabel *saveIntervalLabel = new QLabel(QStringLiteral("保存间隔(分钟):"));
    saveIntervalLabel->setFixedWidth(100);
    m_autoSaveIntervalSpin = new ElaSpinBox();
    m_autoSaveIntervalSpin->setRange(1, 60);
    m_autoSaveIntervalSpin->setValue(5);
    m_autoSaveIntervalSpin->setFixedWidth(110);
    saveIntervalRow->addWidget(saveIntervalLabel);
    saveIntervalRow->addWidget(m_autoSaveIntervalSpin);
    saveIntervalRow->addStretch();
    saveLayout->addLayout(saveIntervalRow);
    
    layout->addWidget(saveGroup);
    layout->addStretch();
}

void Frm_Settings::onThemeChanged(int index)
{
    eTheme->setThemeMode(index == 0 ? ElaThemeType::Light : ElaThemeType::Dark);
}

void Frm_Settings::onPrimaryColorChanged(int index)
{
    QList<QColor> colors = {
        QColor("#6366f1"),  // 靛蓝
        QColor("#3b82f6"),  // 蓝色
        QColor("#10b981"),  // 绿色
        QColor("#8b5cf6"),  // 紫色
        QColor("#f59e0b")   // 橙色
    };
    if (index >= 0 && index < colors.size()) {
        eTheme->setThemeColor(ElaThemeType::Light, ElaThemeType::PrimaryNormal, colors[index]);
        eTheme->setThemeColor(ElaThemeType::Dark, ElaThemeType::PrimaryNormal, colors[index]);
        eTheme->setThemeColor(ElaThemeType::Light, ElaThemeType::PrimaryHover, colors[index].lighter(110));
        eTheme->setThemeColor(ElaThemeType::Dark, ElaThemeType::PrimaryHover, colors[index].lighter(110));
        eTheme->setThemeColor(ElaThemeType::Light, ElaThemeType::PrimaryPress, colors[index].darker(110));
        eTheme->setThemeColor(ElaThemeType::Dark, ElaThemeType::PrimaryPress, colors[index].darker(110));
        
        m_applyBtn->setLightStyle(colors[index].name(), colors[index].darker(110).name());
        m_applyBtn->update();
    }
}

void Frm_Settings::onFontSizeChanged(int value)
{
    m_fontSizeLabel->setText(QString::number(value));
    
    // 实时应用字体大小
    QFont font = qApp->font();
    font.setPointSize(value);
    qApp->setFont(font);
}

void Frm_Settings::onAutoRefreshChanged(bool checked)
{
    m_refreshIntervalSpin->setEnabled(checked);
}

void Frm_Settings::onRefreshIntervalChanged(int value)
{
    Q_UNUSED(value)
}

void Frm_Settings::onApplyClicked()
{
    saveSettings();
    
    ElaMessageBar::success(ElaMessageBarType::TopRight,
        QStringLiteral("设置"),
        QStringLiteral("设置已保存到: config/settings.ini"),
        3000, this);
    
    accept();
}

void Frm_Settings::onCancelClicked()
{
    reject();
}

void Frm_Settings::onResetClicked()
{
    m_themeCombo->setCurrentIndex(0);
    m_primaryColorCombo->setCurrentIndex(0);
    m_fontSizeSlider->setValue(10);
    m_startMaximizedCheck->setChecked(true);
    m_showWelcomeCheck->setChecked(true);
    m_rememberWindowPosCheck->setChecked(true);
    m_messageDurationSpin->setValue(3);
    m_autoRefreshCheck->setChecked(true);
    m_refreshIntervalSpin->setValue(30);
    m_autoSaveCheck->setChecked(false);
    m_autoSaveIntervalSpin->setValue(5);
    
    // 应用默认字体
    QFont font = qApp->font();
    font.setPointSize(10);
    qApp->setFont(font);
    
    ElaMessageBar::information(ElaMessageBarType::TopRight,
        QStringLiteral("设置"),
        QStringLiteral("已恢复默认设置"),
        2000, this);
}

void Frm_Settings::loadSettings()
{
    // 从AppSettings加载
    m_themeCombo->setCurrentIndex(appSettings->isDarkMode() ? 1 : 0);
    m_primaryColorCombo->setCurrentIndex(appSettings->primaryColorIndex());
    m_fontSizeSlider->setValue(appSettings->fontSize());
    m_fontSizeLabel->setText(QString::number(appSettings->fontSize()));
    
    m_startMaximizedCheck->setChecked(appSettings->startMaximized());
    m_showWelcomeCheck->setChecked(appSettings->showWelcome());
    m_rememberWindowPosCheck->setChecked(appSettings->rememberWindowPos());
    m_messageDurationSpin->setValue(appSettings->messageDuration());
    
    m_autoRefreshCheck->setChecked(appSettings->autoRefresh());
    m_refreshIntervalSpin->setValue(appSettings->refreshInterval());
    m_refreshIntervalSpin->setEnabled(m_autoRefreshCheck->isChecked());
    m_autoSaveCheck->setChecked(appSettings->autoSave());
    m_autoSaveIntervalSpin->setValue(appSettings->autoSaveInterval());
}

void Frm_Settings::saveSettings()
{
    // 保存到AppSettings
    appSettings->setDarkMode(m_themeCombo->currentIndex() == 1);
    appSettings->setPrimaryColorIndex(m_primaryColorCombo->currentIndex());
    appSettings->setFontSize(m_fontSizeSlider->value());
    
    appSettings->setStartMaximized(m_startMaximizedCheck->isChecked());
    appSettings->setShowWelcome(m_showWelcomeCheck->isChecked());
    appSettings->setRememberWindowPos(m_rememberWindowPosCheck->isChecked());
    appSettings->setMessageDuration(m_messageDurationSpin->value());
    
    appSettings->setAutoRefresh(m_autoRefreshCheck->isChecked());
    appSettings->setRefreshInterval(m_refreshIntervalSpin->value());
    appSettings->setAutoSave(m_autoSaveCheck->isChecked());
    appSettings->setAutoSaveInterval(m_autoSaveIntervalSpin->value());
    
    // 保存到文件
    appSettings->save();
}

void Frm_Settings::updateTheme()
{
    bool isDark = eTheme->isDarkMode();
    QString primaryColor = eTheme->primaryColor().name();
    
    setStyleSheet(QString("QDialog { background: %1; }").arg(isDark ? "#1A1A1A" : "#FFFFFF"));
    
    QString groupStyle = QString(
        "QGroupBox { font-weight: bold; font-size: 14px; border: 1px solid %1; border-radius: 8px; margin-top: 16px; padding-top: 12px; background: %2; color: %3; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 16px; padding: 0 8px; color: %3; }"
    ).arg(isDark ? "#3A3A3A" : "#E5E7EB")
     .arg(isDark ? "#252525" : "#F9FAFB")
     .arg(isDark ? "#E5E7EB" : "#1F2937");
    
    for (QGroupBox *group : findChildren<QGroupBox*>()) {
        group->setStyleSheet(groupStyle);
    }
    
    QString labelStyle = QString("color: %1; background: transparent;").arg(isDark ? "#D1D5DB" : "#374151");
    for (QLabel *label : findChildren<QLabel*>()) {
        label->setStyleSheet(labelStyle);
    }
    
    m_tabWidget->setStyleSheet(QString(
        "QTabWidget::pane { border: 1px solid %1; border-radius: 8px; background: %2; margin-top: -1px; }"
        "QTabBar::tab { background: %3; border: 1px solid %1; padding: 10px 28px; margin-right: 2px; border-top-left-radius: 6px; border-top-right-radius: 6px; color: %4; }"
        "QTabBar::tab:selected { background: %2; border-bottom-color: %2; color: %5; font-weight: bold; }"
        "QTabBar::tab:hover:!selected { background: %6; }"
    ).arg(isDark ? "#3A3A3A" : "#E5E7EB")
     .arg(isDark ? "#252525" : "#F9FAFB")
     .arg(isDark ? "#2D2D2D" : "#FFFFFF")
     .arg(isDark ? "#9CA3AF" : "#6B7280")
     .arg(primaryColor)
     .arg(isDark ? "#353535" : "#F3F4F6"));
    
    m_applyBtn->setLightStyle(primaryColor, eTheme->primaryColor().darker(110).name());
    
    for (ElaComboBox *combo : findChildren<ElaComboBox*>()) combo->update();
    for (ElaCheckBox *check : findChildren<ElaCheckBox*>()) check->update();
    for (ElaSlider *slider : findChildren<ElaSlider*>()) slider->update();
    for (ElaSpinBox *spin : findChildren<ElaSpinBox*>()) spin->update();
    for (ElaPushButton *btn : findChildren<ElaPushButton*>()) btn->update();
}
