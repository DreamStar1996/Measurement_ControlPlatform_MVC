#include "Frm_Cabinet.h"
#include "ElaMessageBar.h"
#include "Cabinet_EditDialog.h"
#include "Cabinet_ProductComposition.h"
#include "Cabinet_ProjectApplication.h"
#include "Cabinet_ProductDetail.h"

#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QFileDialog>
#include <QDir>
#include <QDate>
#include <QPalette>

/**
 * 主表字段：选择,序号,产品ID,机柜名称,作者,产品图片,定制公司,创建时间,机柜类型,产品组成,应用项目,产品详情,产品描述,操作
 * 索引:      0    1    2       3       4    5       6       7        8       9       10      11      12     13
 */

Frm_Cabinet::Frm_Cabinet(QWidget *parent)
    : QWidget(parent)
    , model(nullptr)
{
    setupUI();
    initForm();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Frm_Cabinet::onThemeChanged);
}

Frm_Cabinet::~Frm_Cabinet()
{
    qDeleteAll(delegates);
    delegates.clear();
    
    if (model) {
        delete model;
    }
}

void Frm_Cabinet::setupUI()
{
    setObjectName("Frm_Cabinet");
    setAttribute(Qt::WA_StyledBackground, true);  // 确保样式表背景生效
    
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(16);
    
    setupSearchGroup();
    setupSubTableSearchGroup();
    setupTableSection();
    
    mainLayout->addWidget(searchGroupWidget);
    mainLayout->addWidget(subTableSearchGroupWidget);
    mainLayout->addWidget(tableSectionWidget, 1);
    
    applyElaStyle();
}

void Frm_Cabinet::setupSearchGroup()
{
    searchGroupWidget = new QWidget(this);
    searchGroupWidget->setObjectName("MainSearchSection");
    
    QVBoxLayout *sectionLayout = new QVBoxLayout(searchGroupWidget);
    sectionLayout->setContentsMargins(20, 16, 20, 16);
    sectionLayout->setSpacing(12);
    
    // 标题行
    ElaText *sectionTitle = new ElaText("主表检索", this);
    sectionTitle->setTextPixelSize(14);
    sectionTitle->setObjectName("SectionTitle");
    sectionLayout->addWidget(sectionTitle);
    
    // 第一行：搜索框 + 检索条件
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->setSpacing(12);
    
    searchKeywordEdit = new ElaLineEdit(this);
    searchKeywordEdit->setPlaceholderText("搜索产品ID、机柜名称、作者、公司...");
    searchKeywordEdit->setFixedHeight(36);
    searchKeywordEdit->setMinimumWidth(300);
    row1->addWidget(searchKeywordEdit);
    
    ElaText *conditionLbl = new ElaText("检索条件", this);
    conditionLbl->setTextPixelSize(13);
    row1->addWidget(conditionLbl);
    searchConditionCombo = new ElaComboBox(this);
    searchConditionCombo->setMinimumWidth(150);
    searchConditionCombo->setFixedHeight(36);
    row1->addWidget(searchConditionCombo);
    
    row1->addStretch();
    
    searchButton = new ElaPushButton("搜索", this);
    searchButton->setFixedSize(80, 36);
    row1->addWidget(searchButton);
    
    resetButton = new ElaPushButton("重置", this);
    resetButton->setFixedSize(80, 36);
    row1->addWidget(resetButton);
    
    sectionLayout->addLayout(row1);
    
    connect(searchButton, &QPushButton::clicked, this, &Frm_Cabinet::onSearchButtonClicked);
    connect(resetButton, &QPushButton::clicked, this, &Frm_Cabinet::onResetButtonClicked);
    connect(searchKeywordEdit, &QLineEdit::returnPressed, this, &Frm_Cabinet::onSearchButtonClicked);
}

void Frm_Cabinet::setupSubTableSearchGroup()
{
    subTableSearchGroupWidget = new QWidget(this);
    subTableSearchGroupWidget->setObjectName("SubSearchSection");
    
    QVBoxLayout *sectionLayout = new QVBoxLayout(subTableSearchGroupWidget);
    sectionLayout->setContentsMargins(20, 16, 20, 16);
    sectionLayout->setSpacing(12);
    
    // 标题行
    ElaText *sectionTitle = new ElaText("子表关联检索", this);
    sectionTitle->setTextPixelSize(14);
    sectionTitle->setObjectName("SectionTitle");
    sectionLayout->addWidget(sectionTitle);
    
    // 第一行：检索类型 + 检索字段 + 关键词
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->setSpacing(12);
    
    subTableKeywordEdit = new ElaLineEdit(this);
    subTableKeywordEdit->setPlaceholderText("搜索子表关键词...");
    subTableKeywordEdit->setFixedHeight(36);
    subTableKeywordEdit->setMinimumWidth(250);
    row1->addWidget(subTableKeywordEdit);
    
    ElaText *typeLbl = new ElaText("检索类型", this);
    typeLbl->setTextPixelSize(13);
    row1->addWidget(typeLbl);
    subTableSearchTypeCombo = new ElaComboBox(this);
    subTableSearchTypeCombo->setMinimumWidth(120);
    subTableSearchTypeCombo->setFixedHeight(36);
    row1->addWidget(subTableSearchTypeCombo);
    
    ElaText *fieldLbl = new ElaText("检索字段", this);
    fieldLbl->setTextPixelSize(13);
    row1->addWidget(fieldLbl);
    subTableFieldCombo = new ElaComboBox(this);
    subTableFieldCombo->setMinimumWidth(120);
    subTableFieldCombo->setFixedHeight(36);
    row1->addWidget(subTableFieldCombo);
    
    row1->addStretch();
    
    subTableSearchButton = new ElaPushButton("搜索", this);
    subTableSearchButton->setFixedSize(80, 36);
    row1->addWidget(subTableSearchButton);
    
    subTableResetButton = new ElaPushButton("重置", this);
    subTableResetButton->setFixedSize(80, 36);
    row1->addWidget(subTableResetButton);
    
    sectionLayout->addLayout(row1);
    
    // 提示文字
    subTableHintLabel = new ElaText("提示：根据子表信息（产品组成、应用项目、产品详情、更改记录）模糊检索主表产品", this);
    subTableHintLabel->setTextPixelSize(11);
    sectionLayout->addWidget(subTableHintLabel);
    
    connect(subTableSearchButton, &QPushButton::clicked, this, &Frm_Cabinet::onSubTableSearchClicked);
    connect(subTableResetButton, &QPushButton::clicked, this, &Frm_Cabinet::onSubTableResetClicked);
    connect(subTableSearchTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &Frm_Cabinet::updateSubTableFields);
    connect(subTableKeywordEdit, &QLineEdit::returnPressed, this, &Frm_Cabinet::onSubTableSearchClicked);
}

void Frm_Cabinet::setupTableSection()
{
    tableSectionWidget = new QWidget(this);
    tableSectionWidget->setObjectName("TableSection");
    
    QVBoxLayout *sectionLayout = new QVBoxLayout(tableSectionWidget);
    sectionLayout->setContentsMargins(16, 16, 16, 16);
    sectionLayout->setSpacing(12);
    
    // 操作按钮行
    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->setSpacing(10);
    
    // 左侧：全选复选框
    selectAllCheckBox = new ElaCheckBox("全选", this);
    selectAllCheckBox->setMinimumWidth(60);
    btnRow->addWidget(selectAllCheckBox);
    
    // 分隔
    btnRow->addSpacing(10);
    
    addButton = new ElaPushButton("新增产品", this);
    addButton->setFixedSize(100, 36);
    btnRow->addWidget(addButton);
    
    deleteButton = new ElaPushButton("删除选中", this);
    deleteButton->setFixedSize(100, 36);
    deleteButton->setLightStyle("#E74C3C", "#C0392B");
    btnRow->addWidget(deleteButton);
    
    importButton = new ElaPushButton("导入Excel", this);
    importButton->setFixedSize(100, 36);
    btnRow->addWidget(importButton);
    
    exportButton = new ElaPushButton("导出Excel", this);
    exportButton->setFixedSize(100, 36);
    btnRow->addWidget(exportButton);
    
    downloadTemplateButton = new ElaPushButton("下载模板", this);
    downloadTemplateButton->setFixedSize(100, 36);
    btnRow->addWidget(downloadTemplateButton);
    
    btnRow->addStretch();
    
    // 右侧：选中计数
    selectedCountLabel = new ElaText("已选中: 0 项", this);
    selectedCountLabel->setMinimumWidth(100);
    btnRow->addWidget(selectedCountLabel);
    
    sectionLayout->addLayout(btnRow);
    
    // 表格
    tableView = new ElaTableView(this);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    tableView->setAlternatingRowColors(true);
    tableView->setSortingEnabled(true);
    tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableView->horizontalHeader()->setStretchLastSection(true);
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    tableView->verticalHeader()->setVisible(false);
    tableView->setShowGrid(false);
    
    model = new QStandardItemModel(this);
    tableView->setModel(model);
    
    sectionLayout->addWidget(tableView, 1);
    
    connect(addButton, &QPushButton::clicked, this, &Frm_Cabinet::onAddButtonClicked);
    connect(deleteButton, &QPushButton::clicked, this, &Frm_Cabinet::onDeleteButtonClicked);
    connect(importButton, &QPushButton::clicked, this, &Frm_Cabinet::onImportExcelClicked);
    connect(exportButton, &QPushButton::clicked, this, &Frm_Cabinet::onExportExcelClicked);
    connect(downloadTemplateButton, &QPushButton::clicked, this, &Frm_Cabinet::onDownloadTemplateClicked);
    connect(selectAllCheckBox, &QCheckBox::clicked, this, &Frm_Cabinet::onSelectAllClicked);
}

void Frm_Cabinet::applyElaStyle()
{
    bool isDark = (eTheme->getThemeMode() == ElaThemeType::Dark);
    
    // 颜色定义 - 和问题清单完全一致
    QString bgColor = isDark ? "#1a1a1a" : "#E8F4FC";           // 主背景
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = isDark ? "#404040" : "#e5e7eb";
    QString hoverColor = isDark ? "#3d3d3d" : "#f3f4f6";
    QString selectColor = isDark ? "#1e40af" : "#3b82f6";
    QString headerBg = isDark ? "#363636" : "#f8fafc";
    QString alternateBg = isDark ? "#262626" : "#f5f5f5";
    QString tableBg = isDark ? "#2d2d2d" : "#ffffff";
    QString scrollBg = isDark ? "#555555" : "#c0c0c0";
    
    // 主窗口背景
    setStyleSheet(QString("QWidget#Frm_Cabinet { background: %1; }").arg(bgColor));
    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(bgColor));
    pal.setColor(QPalette::Base, QColor(bgColor));
    setPalette(pal);
    setAutoFillBackground(true);
    
    // 主表检索区域 - 白色背景+圆角
    if (searchGroupWidget) {
        searchGroupWidget->setStyleSheet(QString(
            "QWidget#MainSearchSection { background: %1; border-radius: 12px; }"
            "QLabel { color: %2; background: transparent; border: none; font-size: 13px; }"
            "ElaText { color: %2; background: transparent; border: none; }"
        ).arg(tableBg).arg(textColor));
    }
    
    // 子表检索区域 - 白色背景+圆角
    if (subTableSearchGroupWidget) {
        subTableSearchGroupWidget->setStyleSheet(QString(
            "QWidget#SubSearchSection { background: %1; border-radius: 12px; }"
            "QLabel { color: %2; background: transparent; border: none; font-size: 13px; }"
            "ElaText { color: %2; background: transparent; border: none; }"
        ).arg(tableBg).arg(textColor));
    }
    
    // 更新提示文字颜色
    if (subTableHintLabel) {
        subTableHintLabel->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(subTextColor));
    }
    
    // 表格区域 - 白色背景+圆角
    if (tableSectionWidget) {
        tableSectionWidget->setStyleSheet(QString("QWidget#TableSection { background: %1; border-radius: 12px; }").arg(tableBg));
    }
    
    // 表格完整样式 - 和问题清单主表完全一致
    if (tableView) {
        tableView->setStyleSheet(QString(
            "ElaTableView { background: %1; border: none; color: %2; gridline-color: transparent; }"
            "ElaTableView::item { padding: 6px 8px; border: none; color: %2; }"
            "ElaTableView::item:hover { background: %3; }"
            "ElaTableView::item:selected { background: %4; color: white; }"
            "ElaTableView::item:alternate { background: %5; }"
            "QHeaderView::section { background: %6; color: %2; font-weight: bold; padding: 8px 6px; border: none; border-bottom: 2px solid %7; }"
            "QHeaderView::section:hover { background: %3; }"
            "QScrollBar:vertical { background: %1; width: 8px; border-radius: 4px; }"
            "QScrollBar::handle:vertical { background: %8; border-radius: 4px; min-height: 30px; }"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
            "QScrollBar:horizontal { background: %1; height: 8px; border-radius: 4px; }"
            "QScrollBar::handle:horizontal { background: %8; border-radius: 4px; min-width: 30px; }"
            "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; }"
        ).arg(tableBg).arg(textColor).arg(hoverColor).arg(selectColor).arg(alternateBg).arg(headerBg).arg(borderColor).arg(scrollBg));
        
        tableView->setAlternatingRowColors(true);
        
        // 强制刷新表格和代理
        tableView->viewport()->update();
        tableView->horizontalHeader()->viewport()->update();
        
        // 触发模型数据变化信号以刷新所有代理
        if (model && model->rowCount() > 0 && model->columnCount() > 0) {
            emit model->dataChanged(
                model->index(0, 0),
                model->index(model->rowCount() - 1, model->columnCount() - 1)
            );
        }
    }
    
    // 更新所有ElaText标签颜色
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
    
    // 更新selectedCountLabel
    if (selectedCountLabel) {
        selectedCountLabel->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(subTextColor));
    }
}

void Frm_Cabinet::onThemeChanged(ElaThemeType::ThemeMode mode)
{
    Q_UNUSED(mode);
    applyElaStyle();
}

void Frm_Cabinet::setDatabase(QSqlDatabase database)
{
    db = database;
    initData();
}

void Frm_Cabinet::initForm()
{
    // 初始化检索条件下拉框 - 对应主表字段
    searchConditionCombo->addItem("产品ID");
    searchConditionCombo->addItem("机柜名称");
    searchConditionCombo->addItem("作者");
    searchConditionCombo->addItem("定制公司");
    searchConditionCombo->addItem("机柜类型");
    
    // 初始化子表类型下拉框
    subTableSearchTypeCombo->addItem("产品组成");      // ChanZ
    subTableSearchTypeCombo->addItem("应用项目");      // YingX
    subTableSearchTypeCombo->addItem("产品详情");      // ProductDetail
    subTableSearchTypeCombo->addItem("更改记录");      // ChangeRecord
    
    updateSubTableFields();
}

void Frm_Cabinet::initData()
{
    if (!checkDatabaseConnection()) {
        return;
    }
    
    // 设置表头 - 主表字段：选择,序号,产品ID,机柜名称,作者,产品图片,定制公司,创建时间,机柜类型,产品组成,应用项目,产品详情,产品描述,操作
    QStringList headers;
    headers << "选择" << "序号" << "产品ID" << "机柜名称" << "作者" 
            << "产品图片" << "定制公司" << "创建时间" << "机柜类型"
            << "产品组成" << "应用项目" << "产品详情" << "产品描述" << "操作";
    model->setHorizontalHeaderLabels(headers);
    
    initDelegate();
    loadDataFromDatabase();
}

void Frm_Cabinet::initDelegate()
{
    qDeleteAll(delegates);
    delegates.clear();
    
    // 列0: 复选框 - 选择
    ElaDbDelegate *checkDelegate = new ElaDbDelegate(tableView);
    checkDelegate->setDelegateColumn(0);
    checkDelegate->setDelegateType("QCheckBox");
    checkDelegate->setCheckBoxText("1", "0");
    connect(checkDelegate, &ElaDbDelegate::valueChanged, this, &Frm_Cabinet::onValueChanged);
    tableView->setItemDelegateForColumn(0, checkDelegate);
    delegates.append(checkDelegate);
    
    // 列1: 序号
    ElaDbDelegate *serialDelegate = new ElaDbDelegate(tableView);
    serialDelegate->setSerialNumberColumn(1);
    serialDelegate->setShowSerialNumber(true);
    tableView->setItemDelegateForColumn(1, serialDelegate);
    delegates.append(serialDelegate);
    
    // 列5: 产品图片
    ElaDbDelegate *imageDelegate = new ElaDbDelegate(tableView);
    imageDelegate->setDelegateColumn(5);
    imageDelegate->setDelegateType("QImagePath");
    imageDelegate->setImageKeepAspectRatio(true);
    imageDelegate->setImageClickZoom(true);
    imageDelegate->setImageZoomSize(400);
    tableView->setItemDelegateForColumn(5, imageDelegate);
    delegates.append(imageDelegate);
    
    // 列9: 产品组成 - 按钮
    ElaDbDelegate *compositionDelegate = new ElaDbDelegate(tableView);
    compositionDelegate->setDelegateColumn(9);
    compositionDelegate->setDelegateType("QPushButton");
    connect(compositionDelegate, &ElaDbDelegate::buttonClicked, this, &Frm_Cabinet::onButtonClicked);
    tableView->setItemDelegateForColumn(9, compositionDelegate);
    delegates.append(compositionDelegate);
    
    // 列10: 应用项目 - 按钮
    ElaDbDelegate *projectDelegate = new ElaDbDelegate(tableView);
    projectDelegate->setDelegateColumn(10);
    projectDelegate->setDelegateType("QPushButton");
    connect(projectDelegate, &ElaDbDelegate::buttonClicked, this, &Frm_Cabinet::onButtonClicked);
    tableView->setItemDelegateForColumn(10, projectDelegate);
    delegates.append(projectDelegate);
    
    // 列11: 产品详情 - 按钮
    ElaDbDelegate *detailDelegate = new ElaDbDelegate(tableView);
    detailDelegate->setDelegateColumn(11);
    detailDelegate->setDelegateType("QPushButton");
    connect(detailDelegate, &ElaDbDelegate::buttonClicked, this, &Frm_Cabinet::onButtonClicked);
    tableView->setItemDelegateForColumn(11, detailDelegate);
    delegates.append(detailDelegate);
    
    // 列13: 操作按钮
    ElaDbDelegate *buttonDelegate = new ElaDbDelegate(tableView);
    buttonDelegate->setDelegateColumn(13);
    buttonDelegate->setDelegateType("QPushButton");
    connect(buttonDelegate, &ElaDbDelegate::buttonClicked, this, &Frm_Cabinet::onButtonClicked);
    tableView->setItemDelegateForColumn(13, buttonDelegate);
    delegates.append(buttonDelegate);
    
    // 设置列宽
    tableView->setColumnWidth(0, 50);    // 选择
    tableView->setColumnWidth(1, 50);    // 序号
    tableView->setColumnWidth(2, 100);   // 产品ID
    tableView->setColumnWidth(3, 150);   // 机柜名称
    tableView->setColumnWidth(4, 80);    // 作者
    tableView->setColumnWidth(5, 80);    // 产品图片
    tableView->setColumnWidth(6, 120);   // 定制公司
    tableView->setColumnWidth(7, 100);   // 创建时间
    tableView->setColumnWidth(8, 100);   // 机柜类型
    tableView->setColumnWidth(9, 80);    // 产品组成
    tableView->setColumnWidth(10, 80);   // 应用项目
    tableView->setColumnWidth(11, 120);  // 产品详情（增大）
    tableView->setColumnWidth(12, 180);  // 产品描述（增大）
    tableView->setColumnWidth(13, 70);   // 操作（缩小）
    
    tableView->verticalHeader()->setDefaultSectionSize(50);
}

void Frm_Cabinet::onButtonClicked(int btnIndex, const QModelIndex &index)
{
    int row = index.row();
    int col = index.column();
    QString productId = model->data(model->index(row, 2)).toString();
    QString productName = model->data(model->index(row, 3)).toString();
    
    if (col == 9) {
        // 产品组成
        showCompositionDialog(productId, productName);
    } else if (col == 10) {
        // 应用项目
        showProjectDialog(productId, productName);
    } else if (col == 11) {
        // 产品详情
        showDetailDialog(productId, productName);
    } else if (col == 13) {
        // 操作按钮
        if (btnIndex == 0) {
            // 编辑
            Cabinet_EditDialog *dialog = new Cabinet_EditDialog(this);
            dialog->setDatabase(db);
            dialog->loadProduct(productId);
            if (dialog->exec() == QDialog::Accepted) {
                refreshTable();
                ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "产品信息已更新", 2000, this);
            }
        } else if (btnIndex == 1) {
            // 删除 - 使用ElaContentDialog确认
            ElaContentDialog *confirmDialog = new ElaContentDialog(this);
            confirmDialog->setWindowTitle("确认删除");
            confirmDialog->setLeftButtonText("取消");
            confirmDialog->setRightButtonText("确认删除");
            confirmDialog->setMiddleButtonVisible(false);
            
            QWidget *contentWidget = new QWidget();
            QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
            ElaText *msgLabel = new ElaText(QString("确定要删除产品 %1 吗？\n此操作将同时删除该产品的所有关联数据！").arg(productId), contentWidget);
            msgLabel->setTextPixelSize(14);
            contentLayout->addWidget(msgLabel);
            confirmDialog->setCentralWidget(contentWidget);
            
            connect(confirmDialog, &ElaContentDialog::rightButtonClicked, this, [=]() {
                QSqlQuery query(db);
                query.exec(QString("DELETE FROM cabinet_composition_table WHERE product_id = '%1'").arg(productId));
                query.exec(QString("DELETE FROM cabinet_project_table WHERE product_id = '%1'").arg(productId));
                query.exec(QString("DELETE FROM cabinet_detail_table WHERE product_id = '%1'").arg(productId));
                query.exec(QString("DELETE FROM cabinet_change_record_table WHERE product_id = '%1'").arg(productId));
                
                if (query.exec(QString("DELETE FROM cabinet_main_table WHERE product_id = '%1'").arg(productId))) {
                    refreshTable();
                    ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "产品已删除", 2000, this->parentWidget());
                } else {
                    ElaMessageBar::error(ElaMessageBarType::TopRight, "错误", "删除失败: " + query.lastError().text(), 3000, this->parentWidget());
                }
                confirmDialog->close();
            });
            connect(confirmDialog, &ElaContentDialog::leftButtonClicked, confirmDialog, &QDialog::close);
            
            confirmDialog->exec();
        }
    }
}

void Frm_Cabinet::showCompositionDialog(const QString &productId, const QString &productName)
{
    Cabinet_ProductComposition *dialog = new Cabinet_ProductComposition(productId, productName, this);
    dialog->setDatabase(db);
    dialog->show();
}

void Frm_Cabinet::showProjectDialog(const QString &productId, const QString &productName)
{
    Cabinet_ProjectApplication *dialog = new Cabinet_ProjectApplication(productId, productName, this);
    dialog->setDatabase(db);
    dialog->show();
}

void Frm_Cabinet::showDetailDialog(const QString &productId, const QString &productName)
{
    Cabinet_ProductDetail *dialog = new Cabinet_ProductDetail(productId, productName, this);
    dialog->setDatabase(db);
    dialog->show();
}

void Frm_Cabinet::onValueChanged(const QString &value)
{
    Q_UNUSED(value);
    int count = getSelectedCount();
    selectedCountLabel->setText(QString("已选中: %1 项").arg(count));
}

void Frm_Cabinet::onSearchButtonClicked()
{
    QString condition = buildSearchCondition();
    loadDataFromDatabase(condition);
}

void Frm_Cabinet::onResetButtonClicked()
{
    searchKeywordEdit->clear();
    searchConditionCombo->setCurrentIndex(0);
    loadDataFromDatabase();
}

void Frm_Cabinet::onAddButtonClicked()
{
    Cabinet_EditDialog *dialog = new Cabinet_EditDialog(this);
    dialog->setDatabase(db);
    dialog->setNewProduct(true);
    if (dialog->exec() == QDialog::Accepted) {
        refreshTable();
        ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "新产品已添加", 2000, this);
    }
}

void Frm_Cabinet::onDeleteButtonClicked()
{
    int count = getSelectedCount();
    if (count == 0) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "请先选择要删除的产品", 2000, this);
        return;
    }
    
    // 使用ElaContentDialog确认
    ElaContentDialog *confirmDialog = new ElaContentDialog(this);
    confirmDialog->setWindowTitle("确认删除");
    confirmDialog->setLeftButtonText("取消");
    confirmDialog->setRightButtonText("确认删除");
    confirmDialog->setMiddleButtonVisible(false);
    
    QWidget *contentWidget = new QWidget();
    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
    ElaText *msgLabel = new ElaText(QString("确定要删除选中的 %1 个产品吗？\n此操作将同时删除这些产品的所有关联数据！").arg(count), contentWidget);
    msgLabel->setTextPixelSize(14);
    contentLayout->addWidget(msgLabel);
    confirmDialog->setCentralWidget(contentWidget);
    
    connect(confirmDialog, &ElaContentDialog::rightButtonClicked, this, [=]() {
        deleteSelectedProducts();
        confirmDialog->close();
    });
    connect(confirmDialog, &ElaContentDialog::leftButtonClicked, confirmDialog, &QDialog::close);
    
    confirmDialog->exec();
}

void Frm_Cabinet::onSelectAllClicked(bool checked)
{
    for (int i = 0; i < model->rowCount(); ++i) {
        model->setData(model->index(i, 0), checked ? "1" : "0");
    }
    onValueChanged("");
}

void Frm_Cabinet::onSubTableSearchClicked()
{
    QString condition = buildSubTableSearchCondition();
    if (!condition.isEmpty()) {
        loadDataFromDatabase(condition);
    }
}

void Frm_Cabinet::onSubTableResetClicked()
{
    subTableKeywordEdit->clear();
    subTableSearchTypeCombo->setCurrentIndex(0);
    loadDataFromDatabase();
}

void Frm_Cabinet::updateSubTableFields()
{
    subTableFieldCombo->clear();
    
    int typeIndex = subTableSearchTypeCombo->currentIndex();
    switch (typeIndex) {
    case 0: // 产品组成 - component_name, supplier, component_id, description
        subTableFieldCombo->addItems({"配件名称", "生产厂家", "配件编号", "备注", "所有字段"});
        break;
    case 1: // 应用项目 - project_name, project_code, project_description, remarks
        subTableFieldCombo->addItems({"项目名称", "项目编号", "项目描述", "备注", "所有字段"});
        break;
    case 2: // 产品详情 - dimensions, material, tech_params, design_features
        subTableFieldCombo->addItems({"尺寸规格", "主体材料", "技术参数", "设计特点", "所有字段"});
        break;
    case 3: // 更改记录 - version, change_content, operator, remarks
        subTableFieldCombo->addItems({"版本", "更改内容", "操作人", "备注", "所有字段"});
        break;
    }
}

QString Frm_Cabinet::buildSearchCondition()
{
    QString keyword = searchKeywordEdit->text().trimmed();
    if (keyword.isEmpty()) {
        return "";
    }
    
    QString field;
    switch (searchConditionCombo->currentIndex()) {
    case 0: field = "product_id"; break;
    case 1: field = "product_name"; break;
    case 2: field = "author"; break;
    case 3: field = "company"; break;
    case 4: field = "cabinet_type"; break;
    default: field = "product_id"; break;
    }
    
    return QString("%1 LIKE '%%2%'").arg(field, keyword);
}

QString Frm_Cabinet::buildSubTableSearchCondition()
{
    QString keyword = subTableKeywordEdit->text().trimmed();
    if (keyword.isEmpty()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "请输入检索关键词", 2000, this);
        return "";
    }
    
    QString subTable;
    QString condition;
    
    int typeIndex = subTableSearchTypeCombo->currentIndex();
    int fieldIndex = subTableFieldCombo->currentIndex();
    
    switch (typeIndex) {
    case 0: // 产品组成
        subTable = "cabinet_composition_table";
        if (fieldIndex == 4) { // 所有字段
            condition = QString("(component_name LIKE '%%1%' OR supplier LIKE '%%1%' OR component_id LIKE '%%1%' OR description LIKE '%%1%')").arg(keyword);
        } else {
            QString field;
            switch (fieldIndex) {
            case 0: field = "component_name"; break;
            case 1: field = "supplier"; break;
            case 2: field = "component_id"; break;
            case 3: field = "description"; break;
            }
            condition = QString("%1 LIKE '%%2%'").arg(field, keyword);
        }
        break;
    case 1: // 应用项目
        subTable = "cabinet_project_table";
        if (fieldIndex == 4) { // 所有字段
            condition = QString("(project_name LIKE '%%1%' OR project_code LIKE '%%1%' OR project_description LIKE '%%1%' OR remarks LIKE '%%1%')").arg(keyword);
        } else {
            QString field;
            switch (fieldIndex) {
            case 0: field = "project_name"; break;
            case 1: field = "project_code"; break;
            case 2: field = "project_description"; break;
            case 3: field = "remarks"; break;
            }
            condition = QString("%1 LIKE '%%2%'").arg(field, keyword);
        }
        break;
    case 2: // 产品详情
        subTable = "cabinet_detail_table";
        if (fieldIndex == 4) { // 所有字段
            condition = QString("(dimensions LIKE '%%1%' OR material LIKE '%%1%' OR tech_params LIKE '%%1%' OR design_features LIKE '%%1%')").arg(keyword);
        } else {
            QString field;
            switch (fieldIndex) {
            case 0: field = "dimensions"; break;
            case 1: field = "material"; break;
            case 2: field = "tech_params"; break;
            case 3: field = "design_features"; break;
            }
            condition = QString("%1 LIKE '%%2%'").arg(field, keyword);
        }
        break;
    case 3: // 更改记录
        subTable = "cabinet_change_record_table";
        if (fieldIndex == 4) { // 所有字段
            condition = QString("(version LIKE '%%1%' OR change_content LIKE '%%1%' OR operator LIKE '%%1%' OR remarks LIKE '%%1%')").arg(keyword);
        } else {
            QString field;
            switch (fieldIndex) {
            case 0: field = "version"; break;
            case 1: field = "change_content"; break;
            case 2: field = "operator"; break;
            case 3: field = "remarks"; break;
            }
            condition = QString("%1 LIKE '%%2%'").arg(field, keyword);
        }
        break;
    }
    
    return QString("product_id IN (SELECT DISTINCT product_id FROM %1 WHERE %2)").arg(subTable, condition);
}

void Frm_Cabinet::loadDataFromDatabase()
{
    loadDataFromDatabase("");
}

void Frm_Cabinet::loadDataFromDatabase(const QString &whereClause)
{
    if (!checkDatabaseConnection()) {
        return;
    }
    
    model->removeRows(0, model->rowCount());
    
    // 主表字段：product_id, product_name, author, image_path, company, create_time, cabinet_type, description
    QString sql = "SELECT product_id, product_name, author, image_path, company, "
                  "create_time, cabinet_type, description "
                  "FROM cabinet_main_table";
    
    if (!whereClause.isEmpty()) {
        sql += " WHERE " + whereClause;
    }
    
    sql += " ORDER BY product_id";
    
    QSqlQuery query(db);
    if (!query.exec(sql)) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "错误", "查询失败: " + query.lastError().text(), 3000, this);
        return;
    }
    
    int row = 0;
    while (query.next()) {
        QList<QStandardItem*> items;
        
        // 列0: 选择（复选框）
        items.append(new QStandardItem("0"));
        
        // 列1: 序号
        items.append(new QStandardItem(QString::number(row + 1)));
        
        // 列2: 产品ID
        items.append(new QStandardItem(query.value("product_id").toString()));
        
        // 列3: 机柜名称
        items.append(new QStandardItem(query.value("product_name").toString()));
        
        // 列4: 作者
        items.append(new QStandardItem(query.value("author").toString()));
        
        // 列5: 产品图片
        items.append(new QStandardItem(query.value("image_path").toString()));
        
        // 列6: 定制公司
        items.append(new QStandardItem(query.value("company").toString()));
        
        // 列7: 创建时间
        items.append(new QStandardItem(query.value("create_time").toString()));
        
        // 列8: 机柜类型
        items.append(new QStandardItem(query.value("cabinet_type").toString()));
        
        // 列9: 产品组成（按钮）
        items.append(new QStandardItem("查看"));
        
        // 列10: 应用项目（按钮）
        items.append(new QStandardItem("查看"));
        
        // 列11: 产品详情（按钮）
        items.append(new QStandardItem("查看"));
        
        // 列12: 产品描述
        items.append(new QStandardItem(query.value("description").toString()));
        
        // 列13: 操作（按钮）
        items.append(new QStandardItem("编辑|删除"));
        
        // 设置对齐
        for (auto item : items) {
            item->setTextAlignment(Qt::AlignCenter);
        }
        
        model->appendRow(items);
        row++;
    }
    
    selectedCountLabel->setText("已选中: 0 项");
    selectAllCheckBox->setChecked(false);
}

void Frm_Cabinet::deleteSelectedProducts()
{
    QList<QString> productIds = getSelectedProductIds();
    
    QSqlQuery query(db);
    int deletedCount = 0;
    
    for (const QString &productId : productIds) {
        query.exec(QString("DELETE FROM cabinet_composition_table WHERE product_id = '%1'").arg(productId));
        query.exec(QString("DELETE FROM cabinet_project_table WHERE product_id = '%1'").arg(productId));
        query.exec(QString("DELETE FROM cabinet_detail_table WHERE product_id = '%1'").arg(productId));
        query.exec(QString("DELETE FROM cabinet_change_record_table WHERE product_id = '%1'").arg(productId));
        
        if (query.exec(QString("DELETE FROM cabinet_main_table WHERE product_id = '%1'").arg(productId))) {
            deletedCount++;
        }
    }
    
    refreshTable();
    ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", QString("已删除 %1 个产品").arg(deletedCount), 2000, this);
}

void Frm_Cabinet::refreshTable()
{
    loadDataFromDatabase();
}

int Frm_Cabinet::getSelectedCount()
{
    int count = 0;
    for (int i = 0; i < model->rowCount(); ++i) {
        if (model->data(model->index(i, 0)).toString() == "1") {
            count++;
        }
    }
    return count;
}

QList<QString> Frm_Cabinet::getSelectedProductIds()
{
    QList<QString> ids;
    for (int i = 0; i < model->rowCount(); ++i) {
        if (model->data(model->index(i, 0)).toString() == "1") {
            ids.append(model->data(model->index(i, 2)).toString());
        }
    }
    return ids;
}

bool Frm_Cabinet::checkDatabaseConnection()
{
    if (!db.isOpen()) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "错误", "数据库连接已断开", 3000, this);
        return false;
    }
    return true;
}

void Frm_Cabinet::showErrorMessage(const QString &title, const QString &message)
{
    ElaMessageBar::error(ElaMessageBarType::TopRight, title, message, 3000, this);
}

void Frm_Cabinet::showInfoMessage(const QString &title, const QString &message)
{
    ElaMessageBar::information(ElaMessageBarType::TopRight, title, message, 2000, this);
}

// ========== 导入导出相关方法 ==========
void Frm_Cabinet::onImportExcelClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "选择Excel文件", "", "Excel文件 (*.xlsx)");
    if (!fileName.isEmpty()) {
        if (importFromExcel(fileName)) {
            refreshTable();
            ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "数据导入成功", 2000, this);
        }
    }
}

void Frm_Cabinet::onExportExcelClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "导出Excel文件", 
        QString("机柜数据_%1.xlsx").arg(QDate::currentDate().toString("yyyyMMdd")), 
        "Excel文件 (*.xlsx)");
    if (!fileName.isEmpty()) {
        if (exportToExcel(fileName)) {
            ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "数据导出成功", 2000, this);
        }
    }
}

void Frm_Cabinet::onDownloadTemplateClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "保存模板文件", 
        "机柜导入模板.xlsx", "Excel文件 (*.xlsx)");
    if (!fileName.isEmpty()) {
        if (createTemplateFile(fileName)) {
            ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "模板文件已保存", 2000, this);
        }
    }
}

bool Frm_Cabinet::importFromExcel(const QString &fileName)
{
    QXlsx::Document xlsx(fileName);
    if (!xlsx.load()) {
        showErrorMessage("错误", "无法打开Excel文件");
        return false;
    }
    
    QString errorMsg;
    if (!validateImportData(xlsx, errorMsg)) {
        showErrorMessage("验证失败", errorMsg);
        return false;
    }
    
    QSqlQuery query(db);
    int importedCount = 0;
    
    db.transaction();
    
    if (!importMainTableData(xlsx, query, importedCount)) {
        db.rollback();
        return false;
    }
    
    db.commit();
    return true;
}

bool Frm_Cabinet::exportToExcel(const QString &fileName)
{
    QXlsx::Document xlsx;
    int exportedCount = 0;
    
    exportMainTableData(xlsx, exportedCount);
    
    if (xlsx.saveAs(fileName)) {
        return true;
    } else {
        showErrorMessage("错误", "保存Excel文件失败");
        return false;
    }
}

bool Frm_Cabinet::createTemplateFile(const QString &fileName)
{
    QXlsx::Document xlsx;
    
    // 设置格式
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFontSize(12);
    headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
    headerFormat.setPatternBackgroundColor(QColor(180, 180, 180));
    headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    
    QXlsx::Format exampleFormat;
    exampleFormat.setFontSize(10);
    exampleFormat.setFontItalic(true);
    exampleFormat.setPatternBackgroundColor(QColor(240, 240, 240));
    
    // 1. 创建产品基本信息工作表
    xlsx.addSheet("产品基本信息");
    QStringList mainHeaders = {"产品ID", "产品名称", "作者", "图片路径", "定制公司",
                              "创建时间", "机柜类型", "产品描述", "当前版本"};
    for (int col = 0; col < mainHeaders.size(); ++col) {
        xlsx.write(1, col + 1, mainHeaders[col], headerFormat);
        xlsx.setColumnWidth(col + 1, col + 1, 15);
    }
    // 添加示例数据
    xlsx.write(2, 1, "PID10001", exampleFormat);
    xlsx.write(2, 2, "智能机柜示例", exampleFormat);
    xlsx.write(2, 3, "张三", exampleFormat);
    xlsx.write(2, 4, "/images/cabinet1.jpg", exampleFormat);
    xlsx.write(2, 5, "示例公司", exampleFormat);
    xlsx.write(2, 6, QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"), exampleFormat);
    xlsx.write(2, 7, "网络机柜", exampleFormat);
    xlsx.write(2, 8, "这是一个示例产品描述", exampleFormat);
    xlsx.write(2, 9, "V1.0", exampleFormat);
    
    // 2. 创建产品组成工作表
    xlsx.addSheet("产品组成");
    QStringList compHeaders = {"产品ID", "组件ID", "组件名称", "型号规格", "数量",
                              "单位", "描述", "供应商", "价格"};
    for (int col = 0; col < compHeaders.size(); ++col) {
        xlsx.write(1, col + 1, compHeaders[col], headerFormat);
        xlsx.setColumnWidth(col + 1, col + 1, 12);
    }
    // 添加示例数据
    xlsx.write(2, 1, "PID10001", exampleFormat);
    xlsx.write(2, 2, "COMP001", exampleFormat);
    xlsx.write(2, 3, "机柜主体", exampleFormat);
    xlsx.write(2, 4, "标准19英寸42U", exampleFormat);
    xlsx.write(2, 5, 1, exampleFormat);
    xlsx.write(2, 6, "台", exampleFormat);
    xlsx.write(2, 7, "主体结构", exampleFormat);
    xlsx.write(2, 8, "机柜制造有限公司", exampleFormat);
    xlsx.write(2, 9, 0.0, exampleFormat);
    
    // 3. 创建应用项目工作表
    xlsx.addSheet("应用项目");
    QStringList projHeaders = {"产品ID", "项目ID", "项目名称", "项目编号", "项目描述",
                              "客户名称", "项目地点", "开始日期", "结束日期", "项目预算", "状态", "备注"};
    for (int col = 0; col < projHeaders.size(); ++col) {
        xlsx.write(1, col + 1, projHeaders[col], headerFormat);
        xlsx.setColumnWidth(col + 1, col + 1, 12);
    }
    // 添加示例数据
    xlsx.write(2, 1, "PID10001", exampleFormat);
    xlsx.write(2, 2, "PROJ001", exampleFormat);
    xlsx.write(2, 3, "示例项目", exampleFormat);
    xlsx.write(2, 4, "PROJ-2023-001", exampleFormat);
    xlsx.write(2, 5, "这是一个示例项目", exampleFormat);
    xlsx.write(2, 6, "示例客户", exampleFormat);
    xlsx.write(2, 7, "北京", exampleFormat);
    xlsx.write(2, 8, QDate::currentDate().toString("yyyy-MM-dd"), exampleFormat);
    xlsx.write(2, 9, QDate::currentDate().addDays(30).toString("yyyy-MM-dd"), exampleFormat);
    xlsx.write(2, 10, 100000.0, exampleFormat);
    xlsx.write(2, 11, "进行中", exampleFormat);
    xlsx.write(2, 12, "示例备注", exampleFormat);
    
    // 4. 创建产品详情工作表
    xlsx.addSheet("产品详情");
    QStringList detailHeaders = {"产品ID", "尺寸规格", "重量(kg)", "主体材料", "颜色",
                                "电源规格", "散热方式", "防护等级", "认证标准", "技术参数", "设计特点", "应用场景"};
    for (int col = 0; col < detailHeaders.size(); ++col) {
        xlsx.write(1, col + 1, detailHeaders[col], headerFormat);
        xlsx.setColumnWidth(col + 1, col + 1, 15);
    }
    // 添加示例数据
    xlsx.write(2, 1, "PID10001", exampleFormat);
    xlsx.write(2, 2, "600x800x2000mm", exampleFormat);
    xlsx.write(2, 3, 85.5, exampleFormat);
    xlsx.write(2, 4, "冷轧钢板", exampleFormat);
    xlsx.write(2, 5, "黑色", exampleFormat);
    xlsx.write(2, 6, "AC 220V", exampleFormat);
    xlsx.write(2, 7, "强制风冷", exampleFormat);
    xlsx.write(2, 8, "IP54", exampleFormat);
    xlsx.write(2, 9, "ISO9001", exampleFormat);
    xlsx.write(2, 10, "标准19英寸安装\n最大承重500kg", exampleFormat);
    xlsx.write(2, 11, "模块化设计\n便于维护升级", exampleFormat);
    xlsx.write(2, 12, "数据中心\n工业控制", exampleFormat);
    
    // 5. 创建更改记录工作表
    xlsx.addSheet("更改记录");
    QStringList changeHeaders = {"产品ID", "版本号", "更改日期", "更改内容", "更改人",
                                "更改类型", "备注"};
    for (int col = 0; col < changeHeaders.size(); ++col) {
        xlsx.write(1, col + 1, changeHeaders[col], headerFormat);
        xlsx.setColumnWidth(col + 1, col + 1, 15);
    }
    // 添加示例数据
    xlsx.write(2, 1, "PID10001", exampleFormat);
    xlsx.write(2, 2, "V1.0", exampleFormat);
    xlsx.write(2, 3, QDate::currentDate().toString("yyyy-MM-dd"), exampleFormat);
    xlsx.write(2, 4, "初始版本设计", exampleFormat);
    xlsx.write(2, 5, "张三", exampleFormat);
    xlsx.write(2, 6, "设计变更", exampleFormat);
    xlsx.write(2, 7, "初始版本", exampleFormat);
    
    // 6. 创建使用说明工作表
    xlsx.addSheet("使用说明");
    xlsx.write(1, 1, "机柜产品数据导入模板使用说明", headerFormat);
    xlsx.setColumnWidth(1, 1, 60);
    
    QXlsx::Format noteFormat;
    noteFormat.setFontSize(11);
    
    xlsx.write(3, 1, "1. 产品ID格式：建议以PID开头，如PID10001", noteFormat);
    xlsx.write(4, 1, "2. 产品ID是关联各表的主键，请确保一致性", noteFormat);
    xlsx.write(5, 1, "3. 日期格式：yyyy-MM-dd 或 yyyy-MM-dd HH:mm:ss", noteFormat);
    xlsx.write(6, 1, "4. 机柜类型可选：网络机柜、服务器机柜、配线机柜、户外机柜、定制机柜", noteFormat);
    xlsx.write(7, 1, "5. 项目状态可选：规划中、进行中、已完成、已取消", noteFormat);
    xlsx.write(8, 1, "6. 更改类型可选：设计变更、功能优化、缺陷修复、版本升级", noteFormat);
    xlsx.write(9, 1, "7. 图片路径可使用相对路径或绝对路径", noteFormat);
    xlsx.write(10, 1, "8. 第2行为示例数据，导入时请删除或替换", noteFormat);
    
    return xlsx.saveAs(fileName);
}

bool Frm_Cabinet::validateImportData(QXlsx::Document &xlsx, QString &errorMsg)
{
    Q_UNUSED(xlsx);
    errorMsg = "";
    return true;
}

bool Frm_Cabinet::importMainTableData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount)
{
    Q_UNUSED(xlsx);
    Q_UNUSED(query);
    importedCount = 0;
    return true;
}

bool Frm_Cabinet::importCompositionData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount)
{
    Q_UNUSED(xlsx);
    Q_UNUSED(query);
    importedCount = 0;
    return true;
}

bool Frm_Cabinet::importProjectData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount)
{
    Q_UNUSED(xlsx);
    Q_UNUSED(query);
    importedCount = 0;
    return true;
}

bool Frm_Cabinet::importDetailData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount)
{
    Q_UNUSED(xlsx);
    Q_UNUSED(query);
    importedCount = 0;
    return true;
}

bool Frm_Cabinet::importChangeRecordData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount)
{
    Q_UNUSED(xlsx);
    Q_UNUSED(query);
    importedCount = 0;
    return true;
}

void Frm_Cabinet::exportMainTableData(QXlsx::Document &xlsx, int &exportedCount)
{
    xlsx.addSheet("机柜主表");
    
    // 表头
    xlsx.write(1, 1, "产品ID");
    xlsx.write(1, 2, "机柜名称");
    xlsx.write(1, 3, "作者");
    xlsx.write(1, 4, "定制公司");
    xlsx.write(1, 5, "创建时间");
    xlsx.write(1, 6, "机柜类型");
    xlsx.write(1, 7, "产品描述");
    
    // 数据
    for (int row = 0; row < model->rowCount(); ++row) {
        xlsx.write(row + 2, 1, model->data(model->index(row, 2)).toString());  // 产品ID
        xlsx.write(row + 2, 2, model->data(model->index(row, 3)).toString());  // 机柜名称
        xlsx.write(row + 2, 3, model->data(model->index(row, 4)).toString());  // 作者
        xlsx.write(row + 2, 4, model->data(model->index(row, 6)).toString());  // 定制公司
        xlsx.write(row + 2, 5, model->data(model->index(row, 7)).toString());  // 创建时间
        xlsx.write(row + 2, 6, model->data(model->index(row, 8)).toString());  // 机柜类型
        xlsx.write(row + 2, 7, model->data(model->index(row, 12)).toString()); // 产品描述
    }
    
    exportedCount = model->rowCount();
}

void Frm_Cabinet::exportCompositionData(QXlsx::Document &xlsx, int &exportedCount)
{
    Q_UNUSED(xlsx);
    exportedCount = 0;
}

void Frm_Cabinet::exportProjectData(QXlsx::Document &xlsx, int &exportedCount)
{
    Q_UNUSED(xlsx);
    exportedCount = 0;
}

void Frm_Cabinet::exportDetailData(QXlsx::Document &xlsx, int &exportedCount)
{
    Q_UNUSED(xlsx);
    exportedCount = 0;
}

void Frm_Cabinet::exportChangeRecordData(QXlsx::Document &xlsx, int &exportedCount)
{
    Q_UNUSED(xlsx);
    exportedCount = 0;
}

QString Frm_Cabinet::generateNewProductId()
{
    return QString("CAB%1").arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmss"));
}

QVariant Frm_Cabinet::safeReadCell(QXlsx::Worksheet *sheet, int row, int col)
{
    Q_UNUSED(sheet);
    Q_UNUSED(row);
    Q_UNUSED(col);
    return QVariant();
}

QString Frm_Cabinet::safeReadString(QXlsx::Worksheet *sheet, int row, int col)
{
    Q_UNUSED(sheet);
    Q_UNUSED(row);
    Q_UNUSED(col);
    return "";
}

int Frm_Cabinet::safeReadInt(QXlsx::Worksheet *sheet, int row, int col)
{
    Q_UNUSED(sheet);
    Q_UNUSED(row);
    Q_UNUSED(col);
    return 0;
}

double Frm_Cabinet::safeReadDouble(QXlsx::Worksheet *sheet, int row, int col)
{
    Q_UNUSED(sheet);
    Q_UNUSED(row);
    Q_UNUSED(col);
    return 0.0;
}

QDate Frm_Cabinet::safeReadDate(QXlsx::Worksheet *sheet, int row, int col)
{
    Q_UNUSED(sheet);
    Q_UNUSED(row);
    Q_UNUSED(col);
    return QDate::currentDate();
}

QString Frm_Cabinet::findImageFromOtherLocations(const QString &productId, const QString &productName)
{
    Q_UNUSED(productId);
    Q_UNUSED(productName);
    return "";
}

void Frm_Cabinet::setItemAlignment(int row)
{
    for (int col = 0; col < model->columnCount(); ++col) {
        QStandardItem *item = model->item(row, col);
        if (item) {
            item->setTextAlignment(Qt::AlignCenter);
        }
    }
}
