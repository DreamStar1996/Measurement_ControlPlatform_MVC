#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "Frm_DBPage.h"
#include "App_DBBase.h"
#include "ElaNavPage.h"
#include "ElaTheme.h"
#include "ElaWidgets.h"
#include "ElaMessageBar.h"
#include "xlsxdocument.h"
#include "xlsxformat.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QFileDialog>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlError>
#include <QSqlField>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QTextStream>

Frm_DBPage::Frm_DBPage(QWidget *parent)
    : QWidget(parent)
    , m_isDark(eTheme->isDarkMode())
    , m_isConnected(false)
    , m_pageCurrent(1)
    , m_pageTotal(1)
    , m_recordsTotal(0)
    , m_recordsPerPage(App_DBBase::RecordsPerPage)
    , m_queryModel(new QSqlQueryModel(this))
{
    // 读取配置
    App_DBBase::readConfig();
    m_recordsPerPage = App_DBBase::RecordsPerPage;
    
    setupUI();
    connectSignals();
    updateTheme();
}

Frm_DBPage::~Frm_DBPage()
{
    if (m_isConnected && QSqlDatabase::contains(m_connName)) {
        QSqlDatabase::database(m_connName).close();
        QSqlDatabase::removeDatabase(m_connName);
    }
}

void Frm_DBPage::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(20);
    
    // ==================== 左侧 - 数据表格区 ====================
    QWidget *leftPanel = new QWidget();
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(12);
    
    // 表格
    m_tableView = new QTableView();
    m_tableView->setModel(m_queryModel);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->verticalHeader()->setDefaultSectionSize(36);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    leftLayout->addWidget(m_tableView, 1);
    
    // 分页导航 - 使用ElaNavPage
    m_navPage = new ElaNavPage();
    m_navPage->setFixedHeight(56);
    leftLayout->addWidget(m_navPage);
    
    mainLayout->addWidget(leftPanel, 1);
    
    // ==================== 右侧 - 配置面板 ====================
    m_configPanel = new QFrame();
    m_configPanel->setFixedWidth(App_DBBase::RightWidth);
    
    QVBoxLayout *rightLayout = new QVBoxLayout(m_configPanel);
    rightLayout->setContentsMargins(16, 16, 16, 16);
    rightLayout->setSpacing(12);
    
    // 数据库配置
    QGridLayout *dbGrid = new QGridLayout();
    dbGrid->setSpacing(8);
    
    QLabel *typeLabel = new QLabel(QStringLiteral("主机类型"));
    m_dbTypeCombo = new ElaComboBox();
    m_dbTypeCombo->addItem("SQLite");
    m_dbTypeCombo->setEnabled(false);
    dbGrid->addWidget(typeLabel, 0, 0);
    dbGrid->addWidget(m_dbTypeCombo, 0, 1);
    
    QLabel *dbLabel = new QLabel(QStringLiteral("数据库名"));
    m_dbNameEdit = new QLineEdit(App_DBBase::LocalDbName);
    dbGrid->addWidget(dbLabel, 1, 0);
    dbGrid->addWidget(m_dbNameEdit, 1, 1);
    
    rightLayout->addLayout(dbGrid);
    
    // 连接按钮
    QHBoxLayout *btnLayout1 = new QHBoxLayout();
    m_connectBtn = new ElaPushButton(QStringLiteral("连接数据库"));
    m_connectBtn->setFixedHeight(34);
    m_connectBtn->setLightStyle("#10b981", "#059669");
    btnLayout1->addWidget(m_connectBtn);
    rightLayout->addLayout(btnLayout1);
    
    // 分隔线
    QFrame *sep1 = new QFrame();
    sep1->setFrameShape(QFrame::HLine);
    sep1->setFixedHeight(1);
    rightLayout->addWidget(sep1);
    
    // 查询配置
    QGridLayout *queryGrid = new QGridLayout();
    queryGrid->setSpacing(8);
    
    QLabel *tableLabel = new QLabel(QStringLiteral("数据库表"));
    m_tableCombo = new ElaComboBox();
    queryGrid->addWidget(tableLabel, 0, 0);
    queryGrid->addWidget(m_tableCombo, 0, 1);
    
    QLabel *fieldLabel = new QLabel(QStringLiteral("数据字段"));
    m_fieldCombo = new ElaComboBox();
    queryGrid->addWidget(fieldLabel, 1, 0);
    queryGrid->addWidget(m_fieldCombo, 1, 1);
    
    QLabel *countLabel = new QLabel(QStringLiteral("统计字段"));
    m_countFieldEdit = new QLineEdit("ID");
    queryGrid->addWidget(countLabel, 2, 0);
    queryGrid->addWidget(m_countFieldEdit, 2, 1);
    
    QLabel *orderLabel = new QLabel(QStringLiteral("排序语句"));
    m_orderSqlEdit = new QLineEdit("ID asc");
    queryGrid->addWidget(orderLabel, 3, 0);
    queryGrid->addWidget(m_orderSqlEdit, 3, 1);
    
    rightLayout->addLayout(queryGrid);
    
    // 统计信息
    m_timeLabel = new QLabel();
    m_timeLabel->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(m_timeLabel);
    
    m_recordsLabel = new QLabel();
    m_recordsLabel->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(m_recordsLabel);
    
    m_pagesLabel = new QLabel();
    m_pagesLabel->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(m_pagesLabel);
    
    // 加载按钮
    m_loadBtn = new ElaPushButton(QStringLiteral("加载数据"));
    m_loadBtn->setFixedHeight(36);
    m_loadBtn->setLightStyle("#3b82f6", "#2563eb");
    m_loadBtn->setEnabled(false);
    rightLayout->addWidget(m_loadBtn);
    
    // 导出按钮
    m_exportBtn = new ElaPushButton(QStringLiteral("导出Excel"));
    m_exportBtn->setFixedHeight(36);
    m_exportBtn->setLightStyle("#8b5cf6", "#7c3aed");
    m_exportBtn->setEnabled(false);
    rightLayout->addWidget(m_exportBtn);
    
    rightLayout->addStretch();
    
    mainLayout->addWidget(m_configPanel);
}

void Frm_DBPage::connectSignals()
{
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Frm_DBPage::updateTheme);
    connect(m_connectBtn, &ElaPushButton::clicked, this, &Frm_DBPage::onConnectClicked);
    connect(m_loadBtn, &ElaPushButton::clicked, this, &Frm_DBPage::onLoadDataClicked);
    connect(m_exportBtn, &ElaPushButton::clicked, this, &Frm_DBPage::onExportClicked);
    connect(m_tableCombo, QOverload<int>::of(&ElaComboBox::currentIndexChanged), this, &Frm_DBPage::onTableChanged);
    connect(m_fieldCombo, QOverload<int>::of(&ElaComboBox::currentIndexChanged), this, &Frm_DBPage::onFieldChanged);
    connect(m_navPage, &ElaNavPage::selectPage, this, &Frm_DBPage::onPageSelected);
    
    // 首页/上页/下页/末页按钮
    QList<ElaPushButton*> btns = m_navPage->getBtnMove();
    if (btns.size() >= 4) {
        connect(btns[0], &ElaPushButton::clicked, this, &Frm_DBPage::onFirstPage);
        connect(btns[1], &ElaPushButton::clicked, this, &Frm_DBPage::onPrevPage);
        connect(btns[2], &ElaPushButton::clicked, this, &Frm_DBPage::onNextPage);
        connect(btns[3], &ElaPushButton::clicked, this, &Frm_DBPage::onLastPage);
    }
}

void Frm_DBPage::onFirstPage()
{
    if (m_pageCurrent != 1) {
        onPageSelected(1);
    }
}

void Frm_DBPage::onPrevPage()
{
    if (m_pageCurrent > 1) {
        onPageSelected(m_pageCurrent - 1);
    }
}

void Frm_DBPage::onNextPage()
{
    if (m_pageCurrent < m_pageTotal) {
        onPageSelected(m_pageCurrent + 1);
    }
}

void Frm_DBPage::onLastPage()
{
    if (m_pageCurrent != m_pageTotal) {
        onPageSelected(m_pageTotal);
    }
}

void Frm_DBPage::onConnectClicked()
{
    if (!m_isConnected) {
        // 连接数据库
        QString dbName = m_dbNameEdit->text();
        QString dbPath = QDir::currentPath() + "/db/" + dbName + ".db";
        
        // 检查文件是否存在
        if (!QFile::exists(dbPath)) {
            // 尝试选择文件
            dbPath = QFileDialog::getOpenFileName(this,
                QStringLiteral("选择SQLite数据库"),
                QDir::currentPath(),
                "SQLite (*.db *.sqlite *.sqlite3)");
            if (dbPath.isEmpty()) return;
        }
        
        m_connName = QString("DBPage_%1").arg(quintptr(this));
        
        if (QSqlDatabase::contains(m_connName)) {
            QSqlDatabase::removeDatabase(m_connName);
        }
        
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", m_connName);
        db.setDatabaseName(dbPath);
        
        if (db.open()) {
            m_isConnected = true;
            m_connectBtn->setText(QStringLiteral("断开数据库"));
            m_connectBtn->setLightStyle("#ef4444", "#dc2626");
            m_loadBtn->setEnabled(true);
            
            loadTables();
            
            ElaMessageBar::success(ElaMessageBarType::TopRight,
                QStringLiteral("连接成功"),
                QStringLiteral("已连接到数据库"),
                2000, this);
        } else {
            ElaMessageBar::error(ElaMessageBarType::TopRight,
                QStringLiteral("连接失败"),
                db.lastError().text(),
                3000, this);
        }
    } else {
        // 断开数据库
        if (QSqlDatabase::contains(m_connName)) {
            QSqlDatabase::database(m_connName).close();
            QSqlDatabase::removeDatabase(m_connName);
        }
        
        m_isConnected = false;
        m_connectBtn->setText(QStringLiteral("连接数据库"));
        m_connectBtn->setLightStyle("#10b981", "#059669");
        m_loadBtn->setEnabled(false);
        m_exportBtn->setEnabled(false);
        
        m_tableCombo->clear();
        m_fieldCombo->clear();
        m_queryModel->clear();
        
        m_timeLabel->clear();
        m_recordsLabel->clear();
        m_pagesLabel->clear();
        
        ElaMessageBar::information(ElaMessageBarType::TopRight,
            QStringLiteral("已断开"),
            QStringLiteral("数据库连接已断开"),
            2000, this);
    }
}

void Frm_DBPage::loadTables()
{
    if (!m_isConnected) return;
    
    QSqlDatabase db = QSqlDatabase::database(m_connName);
    QStringList tables = db.tables();
    
    m_tableCombo->clear();
    m_tableCombo->addItems(tables);
    
    if (!tables.isEmpty()) {
        loadFields(tables.first());
    }
}

void Frm_DBPage::loadFields(const QString &tableName)
{
    if (!m_isConnected || tableName.isEmpty()) return;
    
    QSqlDatabase db = QSqlDatabase::database(m_connName);
    QSqlRecord record = db.record(tableName);
    
    m_fieldCombo->clear();
    for (int i = 0; i < record.count(); ++i) {
        m_fieldCombo->addItem(record.fieldName(i));
    }
    
    if (record.count() > 0) {
        m_countFieldEdit->setText(record.fieldName(0));
        m_orderSqlEdit->setText(record.fieldName(0) + " asc");
    }
}

void Frm_DBPage::onTableChanged(int index)
{
    Q_UNUSED(index)
    QString tableName = m_tableCombo->currentText();
    loadFields(tableName);
}

void Frm_DBPage::onFieldChanged(int index)
{
    Q_UNUSED(index)
    QString fieldName = m_fieldCombo->currentText();
    m_countFieldEdit->setText(fieldName);
    m_orderSqlEdit->setText(fieldName + " asc");
}

void Frm_DBPage::onLoadDataClicked()
{
    if (!m_isConnected) return;
    
    m_currentTable = m_tableCombo->currentText();
    if (m_currentTable.isEmpty()) return;
    
    m_pageCurrent = 1;
    queryData();
}

void Frm_DBPage::queryData()
{
    if (!m_isConnected || m_currentTable.isEmpty()) return;
    
    QDateTime startTime = QDateTime::currentDateTime();
    
    QSqlDatabase db = QSqlDatabase::database(m_connName);
    
    // 查询总记录数
    QString countSql = QString("SELECT COUNT(*) FROM %1").arg(m_currentTable);
    QSqlQuery countQuery(db);
    countQuery.exec(countSql);
    if (countQuery.next()) {
        m_recordsTotal = countQuery.value(0).toInt();
    }
    
    // 计算总页数
    m_pageTotal = (m_recordsTotal + m_recordsPerPage - 1) / m_recordsPerPage;
    if (m_pageTotal < 1) m_pageTotal = 1;
    
    // 分页查询
    int startIndex = (m_pageCurrent - 1) * m_recordsPerPage;
    QString orderSql = m_orderSqlEdit->text();
    QString sql = QString("SELECT * FROM %1 ORDER BY %2 LIMIT %3, %4")
        .arg(m_currentTable).arg(orderSql).arg(startIndex).arg(m_recordsPerPage);
    
    m_queryModel->setQuery(sql, db);
    
    // 设置列标题
    QSqlRecord record = db.record(m_currentTable);
    for (int i = 0; i < record.count(); ++i) {
        m_queryModel->setHeaderData(i, Qt::Horizontal, record.fieldName(i));
    }
    
    // 自动调整列宽
    m_tableView->resizeColumnsToContents();
    
    qint64 elapsed = startTime.msecsTo(QDateTime::currentDateTime());
    
    // 更新统计信息
    m_timeLabel->setText(QString("查询用时 %1 秒").arg(QString::number((double)elapsed / 1000, 'f', 3)));
    m_recordsLabel->setText(QString("共 %1 条记录").arg(m_recordsTotal));
    m_pagesLabel->setText(QString("共 %1 页").arg(m_pageTotal));
    
    // 更新分页导航
    m_navPage->receivePage(m_pageCurrent, m_pageTotal, m_recordsTotal, m_recordsPerPage);
    
    m_exportBtn->setEnabled(m_recordsTotal > 0);
}

void Frm_DBPage::onPageSelected(int page)
{
    if (page >= 1 && page <= m_pageTotal && page != m_pageCurrent) {
        m_pageCurrent = page;
        queryData();
    }
}

void Frm_DBPage::onExportClicked()
{
    if (!m_isConnected || m_currentTable.isEmpty()) return;
    
    QString fileName = QFileDialog::getSaveFileName(this,
        QStringLiteral("导出数据"),
        m_currentTable + ".xlsx",
        "Excel Files (*.xlsx)");
    
    if (fileName.isEmpty()) return;
    
    // 创建Excel文档
    QXlsx::Document xlsx;
    
    // 查询所有数据
    QSqlDatabase db = QSqlDatabase::database(m_connName);
    QString sql = QString("SELECT * FROM %1 ORDER BY %2").arg(m_currentTable).arg(m_orderSqlEdit->text());
    QSqlQuery query(db);
    query.exec(sql);
    
    QSqlRecord record = query.record();
    int columnCount = record.count();
    
    // 设置表头格式
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFontSize(11);
    headerFormat.setPatternBackgroundColor(QColor("#4472C4"));
    headerFormat.setFontColor(Qt::white);
    headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    headerFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
    headerFormat.setBorderStyle(QXlsx::Format::BorderThin);
    
    // 写入表头
    for (int col = 0; col < columnCount; ++col) {
        xlsx.write(1, col + 1, record.fieldName(col), headerFormat);
        xlsx.setColumnWidth(col + 1, 15);  // 设置列宽
    }
    
    // 设置数据格式
    QXlsx::Format dataFormat;
    dataFormat.setFontSize(10);
    dataFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
    dataFormat.setBorderStyle(QXlsx::Format::BorderThin);
    
    // 写入数据
    int row = 2;
    while (query.next()) {
        for (int col = 0; col < columnCount; ++col) {
            QVariant value = query.value(col);
            xlsx.write(row, col + 1, value, dataFormat);
        }
        row++;
    }
    
    // 保存文件
    if (xlsx.saveAs(fileName)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight,
            QStringLiteral("导出成功"),
            QString("已导出 %1 条数据").arg(row - 2),
            2000, this);
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight,
            QStringLiteral("导出失败"),
            QStringLiteral("无法保存文件"),
            2000, this);
    }
}

void Frm_DBPage::updateTheme()
{
    m_isDark = eTheme->isDarkMode();
    
    QString bgColor = m_isDark ? "#1A1A1A" : "#FFFFFF";
    QString cardBg = m_isDark ? "#2D2D2D" : "#F9FAFB";
    QString borderColor = m_isDark ? "#3A3A3A" : "#E5E7EB";
    QString textColor = m_isDark ? "#E5E7EB" : "#1F2937";
    QString subTextColor = m_isDark ? "#9CA3AF" : "#6B7280";
    
    setStyleSheet(QString("background: %1;").arg(bgColor));
    
    // 配置面板
    m_configPanel->setStyleSheet(QString(
        "QFrame { background: %1; border: 1px solid %2; border-radius: 12px; }"
        "QLabel { color: %3; background: transparent; border: none; }"
        "QLineEdit { background: %4; border: 1px solid %2; border-radius: 6px; padding: 6px 10px; color: %3; }"
    ).arg(cardBg).arg(borderColor).arg(textColor).arg(bgColor));
    
    // 表格 - 修复交替行颜色
    QString rowBg = m_isDark ? "#1A1A1A" : "#FFFFFF";           // 奇数行背景
    QString altRowBg = m_isDark ? "#252525" : "#F5F5F5";        // 偶数行背景（交替行）
    
    m_tableView->setStyleSheet(QString(
        "QTableView { "
        "   background: %1; "
        "   border: 1px solid %2; "
        "   border-radius: 8px; "
        "   gridline-color: %2; "
        "   alternate-background-color: %6; "
        "}"
        "QTableView::item { "
        "   padding: 8px; "
        "   color: %3; "
        "   background: %1; "
        "}"
        "QTableView::item:alternate { "
        "   background: %6; "
        "}"
        "QTableView::item:selected { "
        "   background: #3b82f6; "
        "   color: white; "
        "}"
        "QHeaderView::section { "
        "   background: %5; "
        "   padding: 10px; "
        "   font-weight: bold; "
        "   color: %3; "
        "   border: none; "
        "   border-bottom: 2px solid %2; "
        "}"
    ).arg(rowBg).arg(borderColor).arg(textColor).arg(m_isDark ? "#252525" : "#F9FAFB").arg(cardBg).arg(altRowBg));
    
    // 统计标签
    QString labelStyle = QString(
        "QLabel { background: %1; border: 1px solid %2; border-radius: 6px; padding: 8px; color: %3; }"
    ).arg(bgColor).arg(borderColor).arg(subTextColor);
    m_timeLabel->setStyleSheet(labelStyle);
    m_recordsLabel->setStyleSheet(labelStyle);
    m_pagesLabel->setStyleSheet(labelStyle);
    
    // ElaNavPage会自动响应主题变化，无需手动调用
}
