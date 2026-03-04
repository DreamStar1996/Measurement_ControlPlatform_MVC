#ifndef FRM_SETTINGS_H
#define FRM_SETTINGS_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QFrame>
#include <QTabWidget>
#include "ElaTheme.h"
#include "ElaWidgets.h"

class Frm_Settings : public QDialog
{
    Q_OBJECT

public:
    explicit Frm_Settings(QWidget *parent = nullptr);
    ~Frm_Settings();

private slots:
    void onThemeChanged(int index);
    void onPrimaryColorChanged(int index);
    void onFontSizeChanged(int value);
    void onAutoRefreshChanged(bool checked);
    void onRefreshIntervalChanged(int value);
    void onApplyClicked();
    void onCancelClicked();
    void onResetClicked();

private:
    void setupUI();
    void setupAppearancePage(QWidget *page);
    void setupGeneralPage(QWidget *page);
    void setupDataPage(QWidget *page);
    void loadSettings();
    void saveSettings();
    void updateTheme();

    QTabWidget *m_tabWidget;
    
    // 外观设置
    ElaComboBox *m_themeCombo;
    ElaComboBox *m_primaryColorCombo;
    ElaSlider *m_fontSizeSlider;
    QLabel *m_fontSizeLabel;
    
    // 常规设置
    ElaCheckBox *m_startMaximizedCheck;
    ElaCheckBox *m_showWelcomeCheck;
    ElaCheckBox *m_rememberWindowPosCheck;
    ElaSpinBox *m_messageDurationSpin;  ///< 消息显示时间
    QLabel *m_messageDurationLabel;
    
    // 数据设置
    ElaCheckBox *m_autoRefreshCheck;
    ElaSpinBox *m_refreshIntervalSpin;
    ElaCheckBox *m_autoSaveCheck;
    ElaSpinBox *m_autoSaveIntervalSpin;
    
    // 按钮
    ElaPushButton *m_applyBtn;
    ElaPushButton *m_cancelBtn;
    ElaPushButton *m_resetBtn;
};

#endif // FRM_SETTINGS_H
