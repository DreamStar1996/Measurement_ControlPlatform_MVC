#ifndef CABINET_EDITDIALOG_H
#define CABINET_EDITDIALOG_H

#include <QDialog>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTabWidget>
#include <QGroupBox>

#include "ElaTheme.h"
#include "ElaWidgets.h"
#include "ElaWidgetsPlus.h"

/**
 * 机柜编辑对话框
 * 包含多个Tab：
 * - 基本信息
 * - 产品组成 (序号,产品配件,生产厂家,产品编号,备注)
 * - 应用项目 (序号,项目,项目编号,项目描述,备注)
 * - 产品详情 (序号,组成部分,规格型号,数量,单位,备注说明)
 * - 更改记录 (序号,版本,修改时间,修改内容,修改人,审核状态)
 */
class Cabinet_EditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit Cabinet_EditDialog(QWidget *parent = nullptr);
    ~Cabinet_EditDialog();
    
    void setDatabase(QSqlDatabase database);
    void loadProduct(const QString &productId);
    void setNewProduct(bool isNew);

private slots:
    void onSaveButtonClicked();
    void onCancelButtonClicked();
    void onBrowseImageClicked();
    void onThemeChanged(ElaThemeType::ThemeMode mode);
    
    // 产品组成
    void onAddCompositionClicked();
    void onDeleteCompositionClicked();
    
    // 应用项目
    void onAddProjectClicked();
    void onDeleteProjectClicked();
    
    // 产品详情
    void onAddDetailClicked();
    void onDeleteDetailClicked();
    
    // 更改记录
    void onAddChangeClicked();
    void onDeleteChangeClicked();

private:
    QVBoxLayout *mainLayout;
    QTabWidget *tabWidget;
    
    // ===== 基本信息Tab =====
    QWidget *basicInfoTab;
    QGridLayout *basicInfoLayout;
    ElaText *productIdLabel;
    ElaLineEdit *productIdEdit;
    ElaText *cabinetNameLabel;
    ElaLineEdit *cabinetNameEdit;
    ElaText *authorLabel;
    ElaLineEdit *authorEdit;
    ElaText *customCompanyLabel;
    ElaLineEdit *customCompanyEdit;
    ElaText *cabinetTypeLabel;
    ElaComboBox *cabinetTypeCombo;
    ElaText *createTimeLabel;
    ElaLineEdit *createTimeEdit;
    ElaText *imagePathLabel;
    ElaLineEdit *imagePathEdit;
    ElaPushButton *browseImageButton;
    ElaText *descriptionLabel;
    ElaPlainTextEdit *descriptionEdit;
    
    // ===== 产品组成Tab (序号,产品配件,生产厂家,产品编号,备注) =====
    QWidget *compositionTab;
    QVBoxLayout *compositionLayout;
    ElaTableView *compositionTable;
    QStandardItemModel *compositionModel;
    QHBoxLayout *compositionBtnLayout;
    ElaPushButton *addCompositionBtn;
    ElaPushButton *deleteCompositionBtn;
    
    // ===== 应用项目Tab (序号,项目,项目编号,项目描述,备注) =====
    QWidget *projectTab;
    QVBoxLayout *projectLayout;
    ElaTableView *projectTable;
    QStandardItemModel *projectModel;
    QHBoxLayout *projectBtnLayout;
    ElaPushButton *addProjectBtn;
    ElaPushButton *deleteProjectBtn;
    
    // ===== 产品详情Tab (序号,组成部分,规格型号,数量,单位,备注说明) =====
    QWidget *detailTab;
    QVBoxLayout *detailLayout;
    ElaTableView *detailTable;
    QStandardItemModel *detailModel;
    QHBoxLayout *detailBtnLayout;
    ElaPushButton *addDetailBtn;
    ElaPushButton *deleteDetailBtn;
    
    // ===== 更改记录Tab (序号,版本,修改时间,修改内容,修改人,审核状态) =====
    QWidget *changeTab;
    QVBoxLayout *changeLayout;
    ElaTableView *changeTable;
    QStandardItemModel *changeModel;
    QHBoxLayout *changeBtnLayout;
    ElaPushButton *addChangeBtn;
    ElaPushButton *deleteChangeBtn;
    
    // 底部按钮
    QHBoxLayout *buttonLayout;
    ElaPushButton *saveButton;
    ElaPushButton *cancelButton;
    
    // 数据
    QSqlDatabase db;
    QString currentProductId;
    bool isNewProduct;
    
    // 方法
    void setupUI();
    void setupBasicInfoTab();
    void setupCompositionTab();
    void setupProjectTab();
    void setupDetailTab();
    void setupChangeTab();
    void setupButtons();
    void applyElaStyle();
    
    void loadBasicInfo();
    void loadCompositionData();
    void loadProjectData();
    void loadDetailData();
    void loadChangeData();
    
    bool saveBasicInfo();
    bool saveCompositionData();
    bool saveProjectData();
    bool saveDetailData();
    bool saveChangeData();
    
    QString generateNewProductId();
    void updateSequenceNumbers(QStandardItemModel *model);
};

#endif // CABINET_EDITDIALOG_H
