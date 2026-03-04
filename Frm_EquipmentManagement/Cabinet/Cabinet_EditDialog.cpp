#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "Cabinet_EditDialog.h"
#include "ElaMessageBar.h"

#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QFileDialog>
#include <QDateTime>
#include <QHeaderView>
#include <QScrollArea>

Cabinet_EditDialog::Cabinet_EditDialog(QWidget *parent)
    : QDialog(parent)
    , isNewProduct(false)
{
    setWindowTitle("机柜信息编辑");
    setMinimumSize(1000, 700);
    resize(1100, 750);
    
    setupUI();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Cabinet_EditDialog::onThemeChanged);
}

Cabinet_EditDialog::~Cabinet_EditDialog()
{
}

void Cabinet_EditDialog::setupUI()
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(15);
    
    tabWidget = new QTabWidget(this);
    
    setupBasicInfoTab();
    setupCompositionTab();
    setupProjectTab();
    setupDetailTab();
    setupChangeTab();
    
    tabWidget->addTab(basicInfoTab, "基本信息");
    tabWidget->addTab(compositionTab, "产品组成");
    tabWidget->addTab(projectTab, "应用项目");
    tabWidget->addTab(detailTab, "产品详情");
    tabWidget->addTab(changeTab, "更改记录");
    
    setupButtons();
    
    mainLayout->addWidget(tabWidget, 1);
    mainLayout->addLayout(buttonLayout);
    
    applyElaStyle();
}

void Cabinet_EditDialog::setupBasicInfoTab()
{
    basicInfoTab = new QWidget(this);
    basicInfoLayout = new QGridLayout(basicInfoTab);
    basicInfoLayout->setContentsMargins(20, 20, 20, 20);
    basicInfoLayout->setSpacing(15);
    
    int row = 0;
    
    // 产品ID
    productIdLabel = new ElaText("产品ID：", basicInfoTab);
    productIdEdit = new ElaLineEdit(basicInfoTab);
    productIdEdit->setPlaceholderText("自动生成或手动输入");
    basicInfoLayout->addWidget(productIdLabel, row, 0);
    basicInfoLayout->addWidget(productIdEdit, row, 1);
    row++;
    
    // 机柜名称
    cabinetNameLabel = new ElaText("机柜名称：", basicInfoTab);
    cabinetNameEdit = new ElaLineEdit(basicInfoTab);
    cabinetNameEdit->setPlaceholderText("请输入机柜名称");
    basicInfoLayout->addWidget(cabinetNameLabel, row, 0);
    basicInfoLayout->addWidget(cabinetNameEdit, row, 1);
    row++;
    
    // 作者
    authorLabel = new ElaText("作者：", basicInfoTab);
    authorEdit = new ElaLineEdit(basicInfoTab);
    basicInfoLayout->addWidget(authorLabel, row, 0);
    basicInfoLayout->addWidget(authorEdit, row, 1);
    row++;
    
    // 定制公司
    customCompanyLabel = new ElaText("定制公司：", basicInfoTab);
    customCompanyEdit = new ElaLineEdit(basicInfoTab);
    basicInfoLayout->addWidget(customCompanyLabel, row, 0);
    basicInfoLayout->addWidget(customCompanyEdit, row, 1);
    row++;
    
    // 机柜类型
    cabinetTypeLabel = new ElaText("机柜类型：", basicInfoTab);
    cabinetTypeCombo = new ElaComboBox(basicInfoTab);
    cabinetTypeCombo->addItems({"标准机柜", "网络机柜", "服务器机柜", "配电机柜", "工业机柜", "定制机柜", "其他"});
    basicInfoLayout->addWidget(cabinetTypeLabel, row, 0);
    basicInfoLayout->addWidget(cabinetTypeCombo, row, 1);
    row++;
    
    // 创建时间
    createTimeLabel = new ElaText("创建时间：", basicInfoTab);
    createTimeEdit = new ElaLineEdit(basicInfoTab);
    createTimeEdit->setReadOnly(true);
    basicInfoLayout->addWidget(createTimeLabel, row, 0);
    basicInfoLayout->addWidget(createTimeEdit, row, 1);
    row++;
    
    // 图片路径
    imagePathLabel = new ElaText("产品图片：", basicInfoTab);
    QHBoxLayout *imageLayout = new QHBoxLayout();
    imagePathEdit = new ElaLineEdit(basicInfoTab);
    browseImageButton = new ElaPushButton("浏览...", basicInfoTab);
    browseImageButton->setFixedWidth(80);
    imageLayout->addWidget(imagePathEdit);
    imageLayout->addWidget(browseImageButton);
    basicInfoLayout->addWidget(imagePathLabel, row, 0);
    basicInfoLayout->addLayout(imageLayout, row, 1);
    row++;
    
    // 产品描述
    descriptionLabel = new ElaText("产品描述：", basicInfoTab);
    descriptionEdit = new ElaPlainTextEdit(basicInfoTab);
    descriptionEdit->setMinimumHeight(100);
    basicInfoLayout->addWidget(descriptionLabel, row, 0, Qt::AlignTop);
    basicInfoLayout->addWidget(descriptionEdit, row, 1);
    row++;
    
    basicInfoLayout->setRowStretch(row, 1);
    
    connect(browseImageButton, &QPushButton::clicked, this, &Cabinet_EditDialog::onBrowseImageClicked);
}

void Cabinet_EditDialog::setupCompositionTab()
{
    compositionTab = new QWidget(this);
    compositionLayout = new QVBoxLayout(compositionTab);
    compositionLayout->setContentsMargins(15, 15, 15, 15);
    compositionLayout->setSpacing(10);
    
    // 按钮行
    compositionBtnLayout = new QHBoxLayout();
    addCompositionBtn = new ElaPushButton("添加", compositionTab);
    addCompositionBtn->setFixedSize(80, 32);
    deleteCompositionBtn = new ElaPushButton("删除", compositionTab);
    deleteCompositionBtn->setFixedSize(80, 32);
    deleteCompositionBtn->setLightStyle("#E74C3C", "#C0392B");
    compositionBtnLayout->addWidget(addCompositionBtn);
    compositionBtnLayout->addWidget(deleteCompositionBtn);
    compositionBtnLayout->addStretch();
    
    // 表格 - 序号, 配件编号, 配件名称, 供应商, 规格型号, 数量, 单位, 单价, 备注
    compositionTable = new ElaTableView(compositionTab);
    compositionModel = new QStandardItemModel(this);
    compositionModel->setHorizontalHeaderLabels({"序号", "配件编号", "配件名称", "供应商", "规格型号", "数量", "单位", "单价", "备注"});
    compositionTable->setModel(compositionModel);
    compositionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    compositionTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);
    compositionTable->horizontalHeader()->setStretchLastSection(true);
    compositionTable->setColumnWidth(0, 50);
    compositionTable->setColumnWidth(1, 100);
    compositionTable->setColumnWidth(2, 120);
    compositionTable->setColumnWidth(3, 100);
    compositionTable->setColumnWidth(4, 100);
    compositionTable->setColumnWidth(5, 60);
    compositionTable->setColumnWidth(6, 50);
    compositionTable->setColumnWidth(7, 80);
    
    compositionLayout->addLayout(compositionBtnLayout);
    compositionLayout->addWidget(compositionTable, 1);
    
    connect(addCompositionBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onAddCompositionClicked);
    connect(deleteCompositionBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onDeleteCompositionClicked);
}

void Cabinet_EditDialog::setupProjectTab()
{
    projectTab = new QWidget(this);
    projectLayout = new QVBoxLayout(projectTab);
    projectLayout->setContentsMargins(15, 15, 15, 15);
    projectLayout->setSpacing(10);
    
    // 按钮行
    projectBtnLayout = new QHBoxLayout();
    addProjectBtn = new ElaPushButton("添加", projectTab);
    addProjectBtn->setFixedSize(80, 32);
    deleteProjectBtn = new ElaPushButton("删除", projectTab);
    deleteProjectBtn->setFixedSize(80, 32);
    deleteProjectBtn->setLightStyle("#E74C3C", "#C0392B");
    projectBtnLayout->addWidget(addProjectBtn);
    projectBtnLayout->addWidget(deleteProjectBtn);
    projectBtnLayout->addStretch();
    
    // 表格 - 序号, 项目ID, 项目名称, 项目编号, 客户名称, 项目地点, 项目描述, 备注
    projectTable = new ElaTableView(projectTab);
    projectModel = new QStandardItemModel(this);
    projectModel->setHorizontalHeaderLabels({"序号", "项目ID", "项目名称", "项目编号", "客户名称", "项目地点", "项目描述", "备注"});
    projectTable->setModel(projectModel);
    projectTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    projectTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);
    projectTable->horizontalHeader()->setStretchLastSection(true);
    projectTable->setColumnWidth(0, 50);
    projectTable->setColumnWidth(1, 100);
    projectTable->setColumnWidth(2, 120);
    projectTable->setColumnWidth(3, 100);
    projectTable->setColumnWidth(4, 100);
    projectTable->setColumnWidth(5, 80);
    projectTable->setColumnWidth(6, 120);
    
    projectLayout->addLayout(projectBtnLayout);
    projectLayout->addWidget(projectTable, 1);
    
    connect(addProjectBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onAddProjectClicked);
    connect(deleteProjectBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onDeleteProjectClicked);
}

void Cabinet_EditDialog::setupDetailTab()
{
    detailTab = new QWidget(this);
    detailLayout = new QVBoxLayout(detailTab);
    detailLayout->setContentsMargins(15, 15, 15, 15);
    detailLayout->setSpacing(10);
    
    // 按钮行
    detailBtnLayout = new QHBoxLayout();
    addDetailBtn = new ElaPushButton("添加", detailTab);
    addDetailBtn->setFixedSize(80, 32);
    deleteDetailBtn = new ElaPushButton("删除", detailTab);
    deleteDetailBtn->setFixedSize(80, 32);
    deleteDetailBtn->setLightStyle("#E74C3C", "#C0392B");
    detailBtnLayout->addWidget(addDetailBtn);
    detailBtnLayout->addWidget(deleteDetailBtn);
    detailBtnLayout->addStretch();
    
    // 表格 - 序号, 组成部分, 规格型号, 数量, 单位, 备注
    detailTable = new ElaTableView(detailTab);
    detailModel = new QStandardItemModel(this);
    detailModel->setHorizontalHeaderLabels({"序号", "组成部分", "规格型号", "数量", "单位", "备注"});
    detailTable->setModel(detailModel);
    detailTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    detailTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);
    detailTable->horizontalHeader()->setStretchLastSection(true);
    detailTable->setColumnWidth(0, 50);
    detailTable->setColumnWidth(1, 150);
    detailTable->setColumnWidth(2, 150);
    detailTable->setColumnWidth(3, 60);
    detailTable->setColumnWidth(4, 60);
    
    detailLayout->addLayout(detailBtnLayout);
    detailLayout->addWidget(detailTable, 1);
    
    connect(addDetailBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onAddDetailClicked);
    connect(deleteDetailBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onDeleteDetailClicked);
}

void Cabinet_EditDialog::setupChangeTab()
{
    changeTab = new QWidget(this);
    changeLayout = new QVBoxLayout(changeTab);
    changeLayout->setContentsMargins(15, 15, 15, 15);
    changeLayout->setSpacing(10);
    
    // 按钮行
    changeBtnLayout = new QHBoxLayout();
    addChangeBtn = new ElaPushButton("添加", changeTab);
    addChangeBtn->setFixedSize(80, 32);
    deleteChangeBtn = new ElaPushButton("删除", changeTab);
    deleteChangeBtn->setFixedSize(80, 32);
    deleteChangeBtn->setLightStyle("#E74C3C", "#C0392B");
    changeBtnLayout->addWidget(addChangeBtn);
    changeBtnLayout->addWidget(deleteChangeBtn);
    changeBtnLayout->addStretch();
    
    // 表格 - 序号, 版本, 更改日期, 更改内容, 更改原因, 操作人, 备注
    changeTable = new ElaTableView(changeTab);
    changeModel = new QStandardItemModel(this);
    changeModel->setHorizontalHeaderLabels({"序号", "版本", "更改日期", "更改内容", "更改原因", "操作人", "备注"});
    changeTable->setModel(changeModel);
    changeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    changeTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);
    changeTable->horizontalHeader()->setStretchLastSection(true);
    changeTable->setColumnWidth(0, 50);
    changeTable->setColumnWidth(1, 80);
    changeTable->setColumnWidth(2, 120);
    changeTable->setColumnWidth(3, 200);
    changeTable->setColumnWidth(4, 150);
    changeTable->setColumnWidth(5, 80);
    
    changeLayout->addLayout(changeBtnLayout);
    changeLayout->addWidget(changeTable, 1);
    
    connect(addChangeBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onAddChangeClicked);
    connect(deleteChangeBtn, &QPushButton::clicked, this, &Cabinet_EditDialog::onDeleteChangeClicked);
}

void Cabinet_EditDialog::setupButtons()
{
    buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    saveButton = new ElaPushButton("保存", this);
    saveButton->setFixedSize(100, 36);
    
    cancelButton = new ElaPushButton("取消", this);
    cancelButton->setFixedSize(100, 36);
    
    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(cancelButton);
    
    connect(saveButton, &QPushButton::clicked, this, &Cabinet_EditDialog::onSaveButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &Cabinet_EditDialog::onCancelButtonClicked);
}

void Cabinet_EditDialog::applyElaStyle()
{
    bool isDark = eTheme->isDarkMode();
    
    // 颜色定义 - 和问题清单完全一致
    QString bgColor = isDark ? "#1E1E1E" : "#FFFFFF";
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = isDark ? "#404040" : "#e5e7eb";
    QString tabBg = isDark ? "#252525" : "#F5F5F5";
    QString tableBg = isDark ? "#2d2d2d" : "#ffffff";
    QString headerBg = isDark ? "#363636" : "#f8fafc";
    QString hoverColor = isDark ? "#3d3d3d" : "#f3f4f6";
    QString selectColor = isDark ? "#1e40af" : "#3b82f6";
    QString alternateBg = isDark ? "#262626" : "#f5f5f5";
    QString scrollBg = isDark ? "#555555" : "#c0c0c0";
    
    // 主窗口样式
    setStyleSheet(QString(
        "QDialog { background: %1; }"
        "QTabWidget::pane { border: 1px solid %2; background: %1; border-radius: 8px; }"
        "QTabBar::tab { background: %3; color: %4; padding: 8px 16px; border-top-left-radius: 6px; border-top-right-radius: 6px; }"
        "QTabBar::tab:selected { background: %1; border-bottom: 2px solid #0078D4; }"
        "QLabel { color: %4; background: transparent; border: none; }"
        "ElaText { color: %4; background: transparent; border: none; }"
        "QGroupBox { color: %4; background: transparent; border: 1px solid %2; border-radius: 6px; margin-top: 8px; padding-top: 8px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; color: %4; background: transparent; }"
    ).arg(bgColor, borderColor, tabBg, textColor));
    
    // 更新所有表格样式 - 和问题清单主表完全一致
    QList<ElaTableView*> tables = findChildren<ElaTableView*>();
    for (ElaTableView *table : tables) {
        table->setStyleSheet(QString(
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
        
        table->setAlternatingRowColors(true);
        
        // 强制刷新表格
        table->viewport()->update();
        table->horizontalHeader()->viewport()->update();
    }
    
    // 触发模型数据变化信号以刷新代理
    if (compositionModel && compositionModel->rowCount() > 0) {
        emit compositionModel->dataChanged(compositionModel->index(0, 0), 
            compositionModel->index(compositionModel->rowCount() - 1, compositionModel->columnCount() - 1));
    }
    if (projectModel && projectModel->rowCount() > 0) {
        emit projectModel->dataChanged(projectModel->index(0, 0), 
            projectModel->index(projectModel->rowCount() - 1, projectModel->columnCount() - 1));
    }
    if (detailModel && detailModel->rowCount() > 0) {
        emit detailModel->dataChanged(detailModel->index(0, 0), 
            detailModel->index(detailModel->rowCount() - 1, detailModel->columnCount() - 1));
    }
    if (changeModel && changeModel->rowCount() > 0) {
        emit changeModel->dataChanged(changeModel->index(0, 0), 
            changeModel->index(changeModel->rowCount() - 1, changeModel->columnCount() - 1));
    }
    
    // 更新所有ElaText标签
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
    
    // 更新所有QLabel标签
    QList<QLabel*> labels = findChildren<QLabel*>();
    for (QLabel *label : labels) {
        label->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
}

void Cabinet_EditDialog::onThemeChanged(ElaThemeType::ThemeMode mode)
{
    Q_UNUSED(mode);
    applyElaStyle();
}

void Cabinet_EditDialog::setDatabase(QSqlDatabase database)
{
    db = database;
}

void Cabinet_EditDialog::loadProduct(const QString &productId)
{
    currentProductId = productId;
    isNewProduct = false;
    setWindowTitle(QString("编辑机柜 - %1").arg(productId));
    
    loadBasicInfo();
    loadCompositionData();
    loadProjectData();
    loadDetailData();
    loadChangeData();
}

void Cabinet_EditDialog::setNewProduct(bool isNew)
{
    isNewProduct = isNew;
    if (isNew) {
        currentProductId = generateNewProductId();
        productIdEdit->setText(currentProductId);
        createTimeEdit->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
        setWindowTitle("新增机柜");
    }
}

void Cabinet_EditDialog::loadBasicInfo()
{
    if (!db.isOpen() || currentProductId.isEmpty()) return;
    
    QSqlQuery query(db);
    query.prepare("SELECT product_id, product_name, author, image_path, company, "
                  "create_time, cabinet_type, description "
                  "FROM cabinet_main_table WHERE product_id = ?");
    query.addBindValue(currentProductId);
    
    if (query.exec() && query.next()) {
        productIdEdit->setText(query.value("product_id").toString());
        cabinetNameEdit->setText(query.value("product_name").toString());
        authorEdit->setText(query.value("author").toString());
        imagePathEdit->setText(query.value("image_path").toString());
        customCompanyEdit->setText(query.value("company").toString());
        createTimeEdit->setText(query.value("create_time").toString());
        cabinetTypeCombo->setCurrentText(query.value("cabinet_type").toString());
        descriptionEdit->setPlainText(query.value("description").toString());
    }
}

void Cabinet_EditDialog::loadCompositionData()
{
    if (!db.isOpen() || currentProductId.isEmpty()) return;
    
    compositionModel->removeRows(0, compositionModel->rowCount());
    
    QSqlQuery query(db);
    query.prepare("SELECT component_id, component_name, supplier, specification, quantity, unit, unit_price, description "
                  "FROM cabinet_composition_table WHERE product_id = ? AND status = 1 ORDER BY id");
    query.addBindValue(currentProductId);
    
    if (query.exec()) {
        int row = 0;
        while (query.next()) {
            QList<QStandardItem*> items;
            items.append(new QStandardItem(QString::number(row + 1)));
            items.append(new QStandardItem(query.value(0).toString())); // component_id
            items.append(new QStandardItem(query.value(1).toString())); // component_name
            items.append(new QStandardItem(query.value(2).toString())); // supplier
            items.append(new QStandardItem(query.value(3).toString())); // specification
            items.append(new QStandardItem(query.value(4).toString())); // quantity
            items.append(new QStandardItem(query.value(5).toString())); // unit
            items.append(new QStandardItem(query.value(6).toString())); // unit_price
            items.append(new QStandardItem(query.value(7).toString())); // description
            
            for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
            items[0]->setEditable(false);
            
            compositionModel->appendRow(items);
            row++;
        }
    }
}

void Cabinet_EditDialog::loadProjectData()
{
    if (!db.isOpen() || currentProductId.isEmpty()) return;
    
    projectModel->removeRows(0, projectModel->rowCount());
    
    QSqlQuery query(db);
    query.prepare("SELECT project_id, project_name, project_code, customer_name, location, project_description, remarks "
                  "FROM cabinet_project_table WHERE product_id = ? AND status = 1 ORDER BY id");
    query.addBindValue(currentProductId);
    
    if (query.exec()) {
        int row = 0;
        while (query.next()) {
            QList<QStandardItem*> items;
            items.append(new QStandardItem(QString::number(row + 1)));
            items.append(new QStandardItem(query.value(0).toString())); // project_id
            items.append(new QStandardItem(query.value(1).toString())); // project_name
            items.append(new QStandardItem(query.value(2).toString())); // project_code
            items.append(new QStandardItem(query.value(3).toString())); // customer_name
            items.append(new QStandardItem(query.value(4).toString())); // location
            items.append(new QStandardItem(query.value(5).toString())); // project_description
            items.append(new QStandardItem(query.value(6).toString())); // remarks
            
            for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
            items[0]->setEditable(false);
            
            projectModel->appendRow(items);
            row++;
        }
    }
}

void Cabinet_EditDialog::loadDetailData()
{
    if (!db.isOpen() || currentProductId.isEmpty()) return;
    
    detailModel->removeRows(0, detailModel->rowCount());
    
    // 产品详情表是单行记录，转换为表格行
    QSqlQuery query(db);
    query.prepare("SELECT dimensions, weight, material, color, power_supply, cooling "
                  "FROM cabinet_detail_table WHERE product_id = ?");
    query.addBindValue(currentProductId);
    
    if (query.exec() && query.next()) {
        QStringList parts = {"尺寸规格", "重量", "主体材料", "颜色", "电源规格", "散热方式"};
        QStringList values = {
            query.value(0).toString(),
            query.value(1).toString() + " kg",
            query.value(2).toString(),
            query.value(3).toString(),
            query.value(4).toString(),
            query.value(5).toString()
        };
        
        for (int i = 0; i < parts.size(); i++) {
            QList<QStandardItem*> items;
            items.append(new QStandardItem(QString::number(i + 1)));
            items.append(new QStandardItem(parts[i]));
            items.append(new QStandardItem(values[i]));
            items.append(new QStandardItem("1"));
            items.append(new QStandardItem("项"));
            items.append(new QStandardItem(""));
            
            for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
            items[0]->setEditable(false);
            
            detailModel->appendRow(items);
        }
    }
}

void Cabinet_EditDialog::loadChangeData()
{
    if (!db.isOpen() || currentProductId.isEmpty()) return;
    
    changeModel->removeRows(0, changeModel->rowCount());
    
    QSqlQuery query(db);
    query.prepare("SELECT version, change_date, change_content, change_reason, operator, remarks "
                  "FROM cabinet_change_record_table WHERE product_id = ? ORDER BY id DESC");
    query.addBindValue(currentProductId);
    
    if (query.exec()) {
        int row = 0;
        while (query.next()) {
            QList<QStandardItem*> items;
            items.append(new QStandardItem(QString::number(row + 1)));
            items.append(new QStandardItem(query.value(0).toString())); // version
            items.append(new QStandardItem(query.value(1).toString())); // change_date
            items.append(new QStandardItem(query.value(2).toString())); // change_content
            items.append(new QStandardItem(query.value(3).toString())); // change_reason
            items.append(new QStandardItem(query.value(4).toString())); // operator
            items.append(new QStandardItem(query.value(5).toString())); // remarks
            
            for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
            items[0]->setEditable(false);
            
            changeModel->appendRow(items);
            row++;
        }
    }
}

void Cabinet_EditDialog::onSaveButtonClicked()
{
    if (cabinetNameEdit->text().trimmed().isEmpty()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "机柜名称不能为空", 2000, this);
        return;
    }
    
    if (!db.isOpen()) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "数据库错误", "数据库连接已断开", 3000, this);
        return;
    }
    
    db.transaction();
    
    bool success = true;
    QString errorMsg;
    
    if (!saveBasicInfo()) {
        success = false;
        errorMsg = "保存基本信息失败";
    } else if (!saveCompositionData()) {
        success = false;
        errorMsg = "保存产品组成失败";
    } else if (!saveProjectData()) {
        success = false;
        errorMsg = "保存应用项目失败";
    } else if (!saveDetailData()) {
        success = false;
        errorMsg = "保存产品详情失败";
    } else if (!saveChangeData()) {
        success = false;
        errorMsg = "保存更改记录失败";
    }
    
    if (success) {
        db.commit();
        ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "数据保存成功", 2000, this);
        accept();
    } else {
        db.rollback();
        ElaMessageBar::error(ElaMessageBarType::TopRight, "保存失败", errorMsg, 3000, this);
    }
}

void Cabinet_EditDialog::onCancelButtonClicked()
{
    reject();
}

void Cabinet_EditDialog::onBrowseImageClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "选择图片", "", "图片文件 (*.png *.jpg *.jpeg *.bmp)");
    if (!fileName.isEmpty()) {
        imagePathEdit->setText(fileName);
    }
}

bool Cabinet_EditDialog::saveBasicInfo()
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    
    if (isNewProduct) {
        query.prepare("INSERT INTO cabinet_main_table (product_id, product_name, author, image_path, "
                      "company, create_time, cabinet_type, description, status) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?, ?, 1)");
        query.addBindValue(productIdEdit->text());
        query.addBindValue(cabinetNameEdit->text());
        query.addBindValue(authorEdit->text());
        query.addBindValue(imagePathEdit->text());
        query.addBindValue(customCompanyEdit->text());
        query.addBindValue(currentTime);
        query.addBindValue(cabinetTypeCombo->currentText());
        query.addBindValue(descriptionEdit->toPlainText());
    } else {
        query.prepare("UPDATE cabinet_main_table SET product_name=?, author=?, image_path=?, "
                      "company=?, cabinet_type=?, description=? "
                      "WHERE product_id=?");
        query.addBindValue(cabinetNameEdit->text());
        query.addBindValue(authorEdit->text());
        query.addBindValue(imagePathEdit->text());
        query.addBindValue(customCompanyEdit->text());
        query.addBindValue(cabinetTypeCombo->currentText());
        query.addBindValue(descriptionEdit->toPlainText());
        query.addBindValue(currentProductId);
    }
    
    if (!query.exec()) {
        qDebug() << "保存基本信息失败:" << query.lastError().text();
        return false;
    }
    
    return true;
}

bool Cabinet_EditDialog::saveCompositionData()
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    
    // 软删除旧数据
    query.prepare("UPDATE cabinet_composition_table SET status = 0 WHERE product_id = ?");
    query.addBindValue(currentProductId);
    query.exec();
    
    // 插入新数据
    for (int row = 0; row < compositionModel->rowCount(); ++row) {
        query.prepare("INSERT INTO cabinet_composition_table "
                      "(product_id, component_id, component_name, supplier, specification, quantity, unit, unit_price, description, status) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, 1)");
        query.addBindValue(currentProductId);
        query.addBindValue(compositionModel->data(compositionModel->index(row, 1)).toString()); // component_id
        query.addBindValue(compositionModel->data(compositionModel->index(row, 2)).toString()); // component_name
        query.addBindValue(compositionModel->data(compositionModel->index(row, 3)).toString()); // supplier
        query.addBindValue(compositionModel->data(compositionModel->index(row, 4)).toString()); // specification
        query.addBindValue(compositionModel->data(compositionModel->index(row, 5)).toInt());    // quantity
        query.addBindValue(compositionModel->data(compositionModel->index(row, 6)).toString()); // unit
        query.addBindValue(compositionModel->data(compositionModel->index(row, 7)).toDouble()); // unit_price
        query.addBindValue(compositionModel->data(compositionModel->index(row, 8)).toString()); // description
        
        if (!query.exec()) {
            qDebug() << "保存产品组成失败:" << query.lastError().text();
            return false;
        }
    }
    
    return true;
}

bool Cabinet_EditDialog::saveProjectData()
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    
    // 软删除旧数据
    query.prepare("UPDATE cabinet_project_table SET status = 0 WHERE product_id = ?");
    query.addBindValue(currentProductId);
    query.exec();
    
    // 插入新数据
    for (int row = 0; row < projectModel->rowCount(); ++row) {
        query.prepare("INSERT INTO cabinet_project_table "
                      "(product_id, project_id, project_name, project_code, customer_name, location, project_description, remarks, status) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?, ?, 1)");
        query.addBindValue(currentProductId);
        query.addBindValue(projectModel->data(projectModel->index(row, 1)).toString()); // project_id
        query.addBindValue(projectModel->data(projectModel->index(row, 2)).toString()); // project_name
        query.addBindValue(projectModel->data(projectModel->index(row, 3)).toString()); // project_code
        query.addBindValue(projectModel->data(projectModel->index(row, 4)).toString()); // customer_name
        query.addBindValue(projectModel->data(projectModel->index(row, 5)).toString()); // location
        query.addBindValue(projectModel->data(projectModel->index(row, 6)).toString()); // project_description
        query.addBindValue(projectModel->data(projectModel->index(row, 7)).toString()); // remarks
        
        if (!query.exec()) {
            qDebug() << "保存应用项目失败:" << query.lastError().text();
            return false;
        }
    }
    
    return true;
}

bool Cabinet_EditDialog::saveDetailData()
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    
    // 先删除旧记录
    query.prepare("DELETE FROM cabinet_detail_table WHERE product_id = ?");
    query.addBindValue(currentProductId);
    query.exec();
    
    // 从表格中提取详情数据
    QString dimensions, material, color, powerSupply, cooling;
    double weight = 0;
    
    for (int row = 0; row < detailModel->rowCount(); ++row) {
        QString partName = detailModel->data(detailModel->index(row, 1)).toString();
        QString value = detailModel->data(detailModel->index(row, 2)).toString();
        
        if (partName == "尺寸规格") dimensions = value;
        else if (partName == "重量") {
            value = value.replace(" kg", "").replace("kg", "");
            weight = value.toDouble();
        }
        else if (partName == "主体材料") material = value;
        else if (partName == "颜色") color = value;
        else if (partName == "电源规格") powerSupply = value;
        else if (partName == "散热方式") cooling = value;
    }
    
    query.prepare("INSERT INTO cabinet_detail_table "
                  "(product_id, dimensions, weight, material, color, power_supply, cooling) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(currentProductId);
    query.addBindValue(dimensions);
    query.addBindValue(weight);
    query.addBindValue(material);
    query.addBindValue(color);
    query.addBindValue(powerSupply);
    query.addBindValue(cooling);
    
    if (!query.exec()) {
        qDebug() << "保存产品详情失败:" << query.lastError().text();
        return false;
    }
    
    return true;
}

bool Cabinet_EditDialog::saveChangeData()
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    
    // 删除旧的更改记录
    query.prepare("DELETE FROM cabinet_change_record_table WHERE product_id = ?");
    query.addBindValue(currentProductId);
    query.exec();
    
    // 插入新数据
    for (int row = 0; row < changeModel->rowCount(); ++row) {
        query.prepare("INSERT INTO cabinet_change_record_table "
                      "(product_id, version, change_date, change_content, change_reason, operator, remarks) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?)");
        query.addBindValue(currentProductId);
        query.addBindValue(changeModel->data(changeModel->index(row, 1)).toString()); // version
        query.addBindValue(changeModel->data(changeModel->index(row, 2)).toString()); // change_date
        query.addBindValue(changeModel->data(changeModel->index(row, 3)).toString()); // change_content
        query.addBindValue(changeModel->data(changeModel->index(row, 4)).toString()); // change_reason
        query.addBindValue(changeModel->data(changeModel->index(row, 5)).toString()); // operator
        query.addBindValue(changeModel->data(changeModel->index(row, 6)).toString()); // remarks
        
        if (!query.exec()) {
            qDebug() << "保存更改记录失败:" << query.lastError().text();
            return false;
        }
    }
    
    return true;
}

QString Cabinet_EditDialog::generateNewProductId()
{
    return QString("CAB-%1").arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmss"));
}

void Cabinet_EditDialog::updateSequenceNumbers(QStandardItemModel *model)
{
    for (int i = 0; i < model->rowCount(); ++i) {
        model->item(i, 0)->setText(QString::number(i + 1));
    }
}

// ===== 添加/删除按钮槽函数 =====
void Cabinet_EditDialog::onAddCompositionClicked()
{
    int row = compositionModel->rowCount();
    QList<QStandardItem*> items;
    items.append(new QStandardItem(QString::number(row + 1)));
    items.append(new QStandardItem("")); // component_id
    items.append(new QStandardItem("")); // component_name
    items.append(new QStandardItem("")); // supplier
    items.append(new QStandardItem("")); // specification
    items.append(new QStandardItem("1")); // quantity
    items.append(new QStandardItem("个")); // unit
    items.append(new QStandardItem("0")); // unit_price
    items.append(new QStandardItem("")); // description
    
    for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
    items[0]->setEditable(false);
    compositionModel->appendRow(items);
    compositionTable->selectRow(row);
    compositionTable->edit(compositionModel->index(row, 2)); // 编辑配件名称
}

void Cabinet_EditDialog::onDeleteCompositionClicked()
{
    QModelIndexList selected = compositionTable->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "请先选择要删除的行", 2000, this);
        return;
    }
    for (int i = selected.count() - 1; i >= 0; --i) {
        compositionModel->removeRow(selected.at(i).row());
    }
    updateSequenceNumbers(compositionModel);
}

void Cabinet_EditDialog::onAddProjectClicked()
{
    int row = projectModel->rowCount();
    QList<QStandardItem*> items;
    items.append(new QStandardItem(QString::number(row + 1)));
    items.append(new QStandardItem("")); // project_id
    items.append(new QStandardItem("")); // project_name
    items.append(new QStandardItem("")); // project_code
    items.append(new QStandardItem("")); // customer_name
    items.append(new QStandardItem("")); // location
    items.append(new QStandardItem("")); // project_description
    items.append(new QStandardItem("")); // remarks
    
    for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
    items[0]->setEditable(false);
    projectModel->appendRow(items);
    projectTable->selectRow(row);
    projectTable->edit(projectModel->index(row, 2)); // 编辑项目名称
}

void Cabinet_EditDialog::onDeleteProjectClicked()
{
    QModelIndexList selected = projectTable->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "请先选择要删除的行", 2000, this);
        return;
    }
    for (int i = selected.count() - 1; i >= 0; --i) {
        projectModel->removeRow(selected.at(i).row());
    }
    updateSequenceNumbers(projectModel);
}

void Cabinet_EditDialog::onAddDetailClicked()
{
    int row = detailModel->rowCount();
    QList<QStandardItem*> items;
    items.append(new QStandardItem(QString::number(row + 1)));
    items.append(new QStandardItem("")); // part_name
    items.append(new QStandardItem("")); // spec
    items.append(new QStandardItem("1")); // quantity
    items.append(new QStandardItem("项")); // unit
    items.append(new QStandardItem("")); // remarks
    
    for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
    items[0]->setEditable(false);
    detailModel->appendRow(items);
    detailTable->selectRow(row);
    detailTable->edit(detailModel->index(row, 1));
}

void Cabinet_EditDialog::onDeleteDetailClicked()
{
    QModelIndexList selected = detailTable->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "请先选择要删除的行", 2000, this);
        return;
    }
    for (int i = selected.count() - 1; i >= 0; --i) {
        detailModel->removeRow(selected.at(i).row());
    }
    updateSequenceNumbers(detailModel);
}

void Cabinet_EditDialog::onAddChangeClicked()
{
    int row = changeModel->rowCount();
    QList<QStandardItem*> items;
    items.append(new QStandardItem(QString::number(row + 1)));
    items.append(new QStandardItem("V1.0")); // version
    items.append(new QStandardItem(QDateTime::currentDateTime().toString("yyyy-MM-dd"))); // change_date
    items.append(new QStandardItem("")); // change_content
    items.append(new QStandardItem("")); // change_reason
    items.append(new QStandardItem("")); // operator
    items.append(new QStandardItem("")); // remarks
    
    for (auto item : items) item->setTextAlignment(Qt::AlignCenter);
    items[0]->setEditable(false);
    changeModel->appendRow(items);
    changeTable->selectRow(row);
    changeTable->edit(changeModel->index(row, 3)); // 编辑更改内容
}

void Cabinet_EditDialog::onDeleteChangeClicked()
{
    QModelIndexList selected = changeTable->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "请先选择要删除的行", 2000, this);
        return;
    }
    for (int i = selected.count() - 1; i >= 0; --i) {
        changeModel->removeRow(selected.at(i).row());
    }
    updateSequenceNumbers(changeModel);
}
