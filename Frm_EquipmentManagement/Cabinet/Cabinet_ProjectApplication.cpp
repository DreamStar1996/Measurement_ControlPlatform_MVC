#include "Cabinet_ProjectApplication.h"
#include "ElaMessageBar.h"

#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

/**
 * 应用项目 (cabinet_project_table)
 * SQL字段：project_id, project_name, project_code, project_description, customer_name, location, remarks
 * 显示字段：序号,项目编号,项目名称,项目代码,客户名称,项目地点,项目描述,备注
 */
Cabinet_ProjectApplication::Cabinet_ProjectApplication(const QString &productId, const QString &productName, QWidget *parent)
    : QDialog(parent)
    , m_productId(productId)
    , m_productName(productName)
{
    setWindowTitle(QString("应用项目 - %1 (%2)").arg(productName, productId));
    setAttribute(Qt::WA_DeleteOnClose);
    resize(1100, 500);
    
    setupUI();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Cabinet_ProjectApplication::onThemeChanged);
}

Cabinet_ProjectApplication::~Cabinet_ProjectApplication()
{
    if (model) {
        delete model;
    }
}

void Cabinet_ProjectApplication::setupUI()
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    titleLabel = new ElaText(QString("应用项目 - %1").arg(m_productName), this);
    titleLabel->setTextPixelSize(16);
    
    // 表格 - 字段：序号,项目,项目编号,项目描述,备注
    tableView = new ElaTableView(this);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    tableView->setAlternatingRowColors(true);
    tableView->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    tableView->horizontalHeader()->setStretchLastSection(true);
    tableView->verticalHeader()->setDefaultSectionSize(35);
    tableView->verticalHeader()->setVisible(false);
    
    model = new QStandardItemModel(this);
    model->setHorizontalHeaderLabels({"序号", "项目编号", "项目名称", "项目代码", "客户名称", "项目地点", "项目描述", "备注"});
    tableView->setModel(model);
    
    tableView->setColumnWidth(0, 50);
    tableView->setColumnWidth(1, 100);
    tableView->setColumnWidth(2, 150);
    tableView->setColumnWidth(3, 120);
    tableView->setColumnWidth(4, 120);
    tableView->setColumnWidth(5, 100);
    tableView->setColumnWidth(6, 180);
    
    // 按钮
    buttonLayout = new QHBoxLayout();
    
    addButton = new ElaPushButton("添加", this);
    addButton->setFixedSize(100, 36);
    
    deleteButton = new ElaPushButton("删除", this);
    deleteButton->setFixedSize(100, 36);
    deleteButton->setLightStyle("#E74C3C", "#C0392B");
    
    saveButton = new ElaPushButton("保存", this);
    saveButton->setFixedSize(100, 36);
    
    closeButton = new ElaPushButton("关闭", this);
    closeButton->setFixedSize(100, 36);
    closeButton->setLightStyle("#6C757D", "#5A6268");
    
    connect(addButton, &QPushButton::clicked, this, &Cabinet_ProjectApplication::onAddClicked);
    connect(deleteButton, &QPushButton::clicked, this, &Cabinet_ProjectApplication::onDeleteClicked);
    connect(saveButton, &QPushButton::clicked, this, &Cabinet_ProjectApplication::onSaveClicked);
    connect(closeButton, &QPushButton::clicked, this, &Cabinet_ProjectApplication::onCloseClicked);
    
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(closeButton);
    
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(tableView, 1);
    mainLayout->addLayout(buttonLayout);
    
    applyElaStyle();
}

void Cabinet_ProjectApplication::applyElaStyle()
{
    bool isDark = (eTheme->getThemeMode() == ElaThemeType::Dark);
    
    // 颜色定义 - 和问题清单完全一致
    QString bgColor = isDark ? "#1a1a1a" : "#E8F4FC";
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString tableBg = isDark ? "#2d2d2d" : "#ffffff";
    QString borderColor = isDark ? "#404040" : "#e5e7eb";
    QString headerBg = isDark ? "#363636" : "#f8fafc";
    QString hoverColor = isDark ? "#3d3d3d" : "#f3f4f6";
    QString selectColor = isDark ? "#1e40af" : "#3b82f6";
    QString alternateBg = isDark ? "#262626" : "#f5f5f5";
    QString scrollBg = isDark ? "#555555" : "#c0c0c0";
    
    // 主窗口样式
    setStyleSheet(QString(
        "QDialog { background: %1; }"
        "QLabel { color: %2; background: transparent; border: none; }"
        "ElaText { color: %2; background: transparent; border: none; }"
    ).arg(bgColor, textColor));
    
    // 表格样式 - 和问题清单主表完全一致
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
        
        // 强制刷新表格
        tableView->viewport()->update();
        tableView->horizontalHeader()->viewport()->update();
        
        // 触发模型数据变化信号以刷新代理
        if (model && model->rowCount() > 0 && model->columnCount() > 0) {
            emit model->dataChanged(model->index(0, 0), 
                model->index(model->rowCount() - 1, model->columnCount() - 1));
        }
    }
    
    // 更新标题颜色
    if (titleLabel) {
        titleLabel->setStyleSheet(QString("color: %1; background: transparent; border: none; font-weight: bold;").arg(textColor));
    }
    
    // 更新所有ElaText标签
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
}

void Cabinet_ProjectApplication::onThemeChanged(ElaThemeType::ThemeMode mode)
{
    Q_UNUSED(mode);
    applyElaStyle();
}

void Cabinet_ProjectApplication::setDatabase(QSqlDatabase database)
{
    db = database;
    loadDataFromDatabase();
}

void Cabinet_ProjectApplication::loadDataFromDatabase()
{
    if (!db.isOpen()) return;
    
    model->removeRows(0, model->rowCount());
    
    QSqlQuery query(db);
    // SQL字段：project_id, project_name, project_code, customer_name, location, project_description, remarks
    query.prepare("SELECT project_id, project_name, project_code, customer_name, location, project_description, remarks "
                  "FROM cabinet_project_table WHERE product_id = ? AND status = 1 "
                  "ORDER BY id");
    query.addBindValue(m_productId);
    
    if (query.exec()) {
        int row = 0;
        while (query.next()) {
            QList<QStandardItem*> items;
            
            // 序号
            QStandardItem *seqItem = new QStandardItem(QString::number(row + 1));
            seqItem->setTextAlignment(Qt::AlignCenter);
            seqItem->setEditable(false);
            items.append(seqItem);
            
            // 项目编号
            QStandardItem *idItem = new QStandardItem(query.value(0).toString());
            idItem->setTextAlignment(Qt::AlignCenter);
            items.append(idItem);
            
            // 项目名称
            QStandardItem *nameItem = new QStandardItem(query.value(1).toString());
            nameItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            items.append(nameItem);
            
            // 项目代码
            QStandardItem *codeItem = new QStandardItem(query.value(2).toString());
            codeItem->setTextAlignment(Qt::AlignCenter);
            items.append(codeItem);
            
            // 客户名称
            QStandardItem *customerItem = new QStandardItem(query.value(3).toString());
            customerItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            items.append(customerItem);
            
            // 项目地点
            QStandardItem *locationItem = new QStandardItem(query.value(4).toString());
            locationItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            items.append(locationItem);
            
            // 项目描述
            QStandardItem *descItem = new QStandardItem(query.value(5).toString());
            descItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            items.append(descItem);
            
            // 备注
            QStandardItem *remarkItem = new QStandardItem(query.value(6).toString());
            remarkItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            items.append(remarkItem);
            
            model->appendRow(items);
            row++;
        }
    } else {
        qDebug() << "查询应用项目失败:" << query.lastError().text();
    }
}

void Cabinet_ProjectApplication::onAddClicked()
{
    int row = model->rowCount();
    QList<QStandardItem*> items;
    
    QStandardItem *seqItem = new QStandardItem(QString::number(row + 1));
    seqItem->setTextAlignment(Qt::AlignCenter);
    seqItem->setEditable(false);
    items.append(seqItem);
    
    items.append(new QStandardItem(""));  // 项目编号
    items.append(new QStandardItem(""));  // 项目名称
    items.append(new QStandardItem(""));  // 项目代码
    items.append(new QStandardItem(""));  // 客户名称
    items.append(new QStandardItem(""));  // 项目地点
    items.append(new QStandardItem(""));  // 项目描述
    items.append(new QStandardItem(""));  // 备注
    
    for (int i = 1; i < items.size(); ++i) {
        items[i]->setTextAlignment(Qt::AlignCenter);
    }
    
    model->appendRow(items);
    tableView->selectRow(row);
    tableView->edit(model->index(row, 1));
}

void Cabinet_ProjectApplication::onDeleteClicked()
{
    QModelIndexList selected = tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, "提示", "请先选择要删除的行", 2000, this);
        return;
    }
    
    for (int i = selected.count() - 1; i >= 0; --i) {
        model->removeRow(selected.at(i).row());
    }
    
    // 重新编号
    for (int i = 0; i < model->rowCount(); ++i) {
        model->item(i, 0)->setText(QString::number(i + 1));
    }
}

void Cabinet_ProjectApplication::onSaveClicked()
{
    if (saveDataToDatabase()) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "保存成功", 2000, this);
    }
}

void Cabinet_ProjectApplication::onCloseClicked()
{
    close();
}

bool Cabinet_ProjectApplication::saveDataToDatabase()
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    
    // 先标记旧数据为删除
    query.prepare("UPDATE cabinet_project_table SET status = 0 WHERE product_id = ?");
    query.addBindValue(m_productId);
    if (!query.exec()) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "错误", "更新旧数据失败", 3000, this);
        return false;
    }
    
    // 插入新数据 - project_id, project_name, project_code, customer_name, location, project_description, remarks
    for (int row = 0; row < model->rowCount(); ++row) {
        query.prepare("INSERT INTO cabinet_project_table (product_id, project_id, project_name, "
                      "project_code, customer_name, location, project_description, remarks, status) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?, ?, 1)");
        query.addBindValue(m_productId);
        query.addBindValue(model->data(model->index(row, 1)).toString());  // 项目编号
        query.addBindValue(model->data(model->index(row, 2)).toString());  // 项目名称
        query.addBindValue(model->data(model->index(row, 3)).toString());  // 项目代码
        query.addBindValue(model->data(model->index(row, 4)).toString());  // 客户名称
        query.addBindValue(model->data(model->index(row, 5)).toString());  // 项目地点
        query.addBindValue(model->data(model->index(row, 6)).toString());  // 项目描述
        query.addBindValue(model->data(model->index(row, 7)).toString());  // 备注
        
        if (!query.exec()) {
            ElaMessageBar::error(ElaMessageBarType::TopRight, "错误", "保存数据失败: " + query.lastError().text(), 3000, this);
            return false;
        }
    }
    
    return true;
}
