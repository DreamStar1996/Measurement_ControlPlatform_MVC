#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file MalfunctionController.cpp
 * @brief 故障清单控制器实现
 */

#include "MalfunctionController.h"
#include "../Models/MalfunctionListModel.h"
#include "ElaWidgets.h"
#include "ElaTableDelegates.h"

#include <QHeaderView>
#include <QDateTime>
#include <QPrinter>
#include <QPainter>
#include <QTextDocument>
#include <QDebug>

// QXlsx
#include "xlsxdocument.h"
#include "xlsxformat.h"

// ==================== MalfunctionController 实现 ====================

MalfunctionController::MalfunctionController(QObject *parent)
    : QObject(parent)
    , m_model(nullptr)
    , m_tableModel(nullptr)
    , m_proxyModel(nullptr)
    , m_tableView(nullptr)
    , m_searchEdit(nullptr)
    , m_statusCombo(nullptr)
    , m_priorityCombo(nullptr)
    , m_categoryCombo(nullptr)
    , m_dateFromPicker(nullptr)
    , m_dateToPicker(nullptr)
    , m_refreshTimer(nullptr)
    , m_isDark(false)
{
    // 创建表格模型
    m_tableModel = new QStandardItemModel(this);
    m_tableModel->setHorizontalHeaderLabels({
        QString::fromUtf8("序号"),
        QString::fromUtf8("问题ID"),
        QString::fromUtf8("标题"),
        QString::fromUtf8("所属项目"),
        QString::fromUtf8("故障场地"),
        QString::fromUtf8("分类"),
        QString::fromUtf8("模块"),
        QString::fromUtf8("严重程度"),
        QString::fromUtf8("优先级"),
        QString::fromUtf8("进度"),
        QString::fromUtf8("状态"),
        QString::fromUtf8("报告日期"),
        QString::fromUtf8("预期日期"),
        QString::fromUtf8("报告人"),
        QString::fromUtf8("责任人"),
        QString::fromUtf8("解决方案"),
        QString::fromUtf8("备注")
    });
    
    // 创建代理模型（使用基类）
    m_proxyModel = new QSortFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_tableModel);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxyModel->setFilterKeyColumn(-1);  // 搜索所有列
    
    // 创建定时器
    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, &QTimer::timeout, this, &MalfunctionController::onAutoRefreshTimeout);
}

MalfunctionController::~MalfunctionController()
{
    stopAutoRefresh();
}

void MalfunctionController::setModel(MalfunctionListModel *model)
{
    if (m_model) {
        disconnect(m_model, nullptr, this, nullptr);
    }
    
    m_model = model;
    
    if (m_model) {
        connect(m_model, &MalfunctionListModel::dataChanged,
                this, &MalfunctionController::onModelDataChanged);
        connect(m_model, &MalfunctionListModel::statisticsChanged,
                this, &MalfunctionController::statisticsChanged);
    }
}

void MalfunctionController::setTableView(ElaTableView *view)
{
    m_tableView = view;
    if (m_tableView) {
        m_tableView->setModel(m_proxyModel);
    }
}

void MalfunctionController::setSearchEdit(ElaLineEdit *edit)
{
    m_searchEdit = edit;
}

void MalfunctionController::setFilterWidgets(ElaComboBox *statusCombo, ElaComboBox *priorityCombo,
                                              ElaComboBox *categoryCombo,
                                              ElaCalendarPicker *dateFrom, ElaCalendarPicker *dateTo)
{
    m_statusCombo = statusCombo;
    m_priorityCombo = priorityCombo;
    m_categoryCombo = categoryCombo;
    m_dateFromPicker = dateFrom;
    m_dateToPicker = dateTo;
}

void MalfunctionController::loadAllData()
{
    if (m_model) {
        m_model->loadData();
    }
}

void MalfunctionController::refreshData()
{
    loadAllData();
    emit dataRefreshed();
    emit showMessage(QString::fromUtf8("刷新成功"), QString::fromUtf8("数据已刷新"), "success");
}

int MalfunctionController::getSelectedIssueId() const
{
    if (!m_tableView) return -1;
    
    QModelIndex current = m_tableView->currentIndex();
    if (!current.isValid()) return -1;
    
    QModelIndex sourceIndex = m_proxyModel->mapToSource(current);
    if (!sourceIndex.isValid()) return -1;
    
    QStandardItem *item = m_tableModel->item(sourceIndex.row(), 0);
    if (item) {
        return item->data(Qt::UserRole).toInt();
    }
    
    return -1;
}

MalfunctionInfo MalfunctionController::getSelectedIssue() const
{
    int id = getSelectedIssueId();
    if (id > 0 && m_model) {
        return m_model->getIssueById(id);
    }
    return MalfunctionInfo();
}

void MalfunctionController::startAutoRefresh(int interval)
{
    if (m_refreshTimer) {
        m_refreshTimer->start(interval);
    }
}

void MalfunctionController::stopAutoRefresh()
{
    if (m_refreshTimer) {
        m_refreshTimer->stop();
    }
}

void MalfunctionController::updateTheme(bool isDark)
{
    m_isDark = isDark;
    ElaTableTheme::instance().setDarkMode(isDark);
    
    if (m_tableView) {
        m_tableView->viewport()->update();
    }
}

void MalfunctionController::onSearch()
{
    applyFilters();
}

void MalfunctionController::onReset()
{
    if (m_searchEdit) m_searchEdit->clear();
    if (m_statusCombo) m_statusCombo->setCurrentIndex(0);
    if (m_priorityCombo) m_priorityCombo->setCurrentIndex(0);
    if (m_categoryCombo) m_categoryCombo->setCurrentIndex(0);
    if (m_dateFromPicker) m_dateFromPicker->setSelectedDate(QDate::currentDate().addMonths(-6));
    if (m_dateToPicker) m_dateToPicker->setSelectedDate(QDate::currentDate().addMonths(6));
    
    m_proxyModel->setFilterRegularExpression("");
    emit recordCountChanged(m_proxyModel->rowCount());
}

bool MalfunctionController::addIssue(const MalfunctionInfo &issue)
{
    if (!m_model) return false;
    
    MalfunctionInfo i = issue;
    if (i.issueId.isEmpty()) {
        i.issueId = m_model->generateIssueId();
    }
    
    return m_model->addIssue(i);
}

bool MalfunctionController::editIssue(const MalfunctionInfo &issue)
{
    if (!m_model) return false;
    return m_model->updateIssue(issue);
}

bool MalfunctionController::deleteSelectedIssue()
{
    int id = getSelectedIssueId();
    if (id <= 0 || !m_model) return false;
    return m_model->deleteIssue(id);
}

bool MalfunctionController::updateSelectedProgress(int progress)
{
    int id = getSelectedIssueId();
    if (id <= 0 || !m_model) return false;
    return m_model->updateProgress(id, progress);
}

bool MalfunctionController::updateSelectedStatus(const QString &status)
{
    int id = getSelectedIssueId();
    if (id <= 0 || !m_model) return false;
    return m_model->updateStatus(id, status);
}

bool MalfunctionController::assignSelectedTo(const QString &assignee)
{
    int id = getSelectedIssueId();
    if (id <= 0 || !m_model) return false;
    return m_model->assignTo(id, assignee);
}

bool MalfunctionController::exportToExcel(const QString &fileName)
{
    if (!m_model) return false;
    
    QXlsx::Document xlsx;
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
    headerFormat.setPatternBackgroundColor(QColor("#4472C4"));
    headerFormat.setFontColor(Qt::white);
    headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    
    QStringList headers = {
        QString::fromUtf8("序号"), QString::fromUtf8("问题ID"), QString::fromUtf8("标题"),
        QString::fromUtf8("所属项目"), QString::fromUtf8("故障场地"), QString::fromUtf8("分类"),
        QString::fromUtf8("严重程度"), QString::fromUtf8("优先级"), QString::fromUtf8("状态"),
        QString::fromUtf8("报告人"), QString::fromUtf8("责任人"), QString::fromUtf8("报告日期"),
        QString::fromUtf8("预期日期"), QString::fromUtf8("进度(%)"), QString::fromUtf8("解决方案")
    };
    
    for (int i = 0; i < headers.size(); ++i) {
        xlsx.write(1, i + 1, headers[i], headerFormat);
    }
    
    QList<MalfunctionInfo> issues = m_model->getAllIssues();
    for (int row = 0; row < issues.size(); ++row) {
        const MalfunctionInfo &i = issues[row];
        int r = row + 2;
        xlsx.write(r, 1, row + 1);
        xlsx.write(r, 2, i.issueId);
        xlsx.write(r, 3, i.title);
        xlsx.write(r, 4, i.projectName);
        xlsx.write(r, 5, i.location);
        xlsx.write(r, 6, i.category);
        xlsx.write(r, 7, i.severity);
        xlsx.write(r, 8, i.priority);
        xlsx.write(r, 9, i.status);
        xlsx.write(r, 10, i.reporter);
        xlsx.write(r, 11, i.assignee);
        xlsx.write(r, 12, i.reportDate);
        xlsx.write(r, 13, i.dueDate);
        xlsx.write(r, 14, i.progress);
        xlsx.write(r, 15, i.solution);
    }
    
    return xlsx.saveAs(fileName);
}

bool MalfunctionController::exportToPDF(const QString &fileName)
{
    if (!m_model) return false;
    
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);
    
    QTextDocument doc;
    QString html = QString::fromUtf8("<h2 style='text-align:center;'>故障清单报表</h2>");
    html += QString::fromUtf8("<p style='text-align:center;'>生成时间: %1</p>")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    html += "<table border='1' cellspacing='0' cellpadding='5' style='width:100%;'>";
    html += QString::fromUtf8("<tr style='background:#4472C4;color:white;'>"
                              "<th>序号</th><th>标题</th><th>严重程度</th>"
                              "<th>优先级</th><th>状态</th><th>报告人</th><th>责任人</th></tr>");
    
    QList<MalfunctionInfo> issues = m_model->getAllIssues();
    for (int i = 0; i < issues.size(); ++i) {
        const MalfunctionInfo &issue = issues[i];
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td></tr>")
                .arg(i + 1).arg(issue.title).arg(issue.severity)
                .arg(issue.priority).arg(issue.status).arg(issue.reporter).arg(issue.assignee);
    }
    html += "</table>";
    
    doc.setHtml(html);
    doc.print(&printer);
    
    return true;
}

bool MalfunctionController::importFromExcel(const QString &fileName)
{
    if (!m_model) return false;
    
    QXlsx::Document xlsx(fileName);
    if (!xlsx.load()) {
        emit showMessage(QString::fromUtf8("导入失败"), QString::fromUtf8("无法打开文件"), "error");
        return false;
    }
    
    int successCount = 0;
    int failCount = 0;
    
    int row = 2;
    while (xlsx.read(row, 3).isValid()) {  // 标题在第3列
        MalfunctionInfo i;
        i.issueId = m_model->generateIssueId();
        i.title = xlsx.read(row, 3).toString();
        i.projectName = xlsx.read(row, 4).toString();
        i.location = xlsx.read(row, 5).toString();
        i.category = xlsx.read(row, 6).toString();
        i.severity = xlsx.read(row, 7).toString();
        i.priority = xlsx.read(row, 8).toString();
        i.status = xlsx.read(row, 9).toString();
        i.reporter = xlsx.read(row, 10).toString();
        i.assignee = xlsx.read(row, 11).toString();
        i.reportDate = xlsx.read(row, 12).toString();
        i.dueDate = xlsx.read(row, 13).toString();
        i.progress = xlsx.read(row, 14).toInt();
        i.solution = xlsx.read(row, 15).toString();
        
        if (!i.title.isEmpty()) {
            if (m_model->addIssue(i)) {
                successCount++;
            } else {
                failCount++;
            }
        }
        row++;
    }
    
    emit showMessage(QString::fromUtf8("导入完成"),
                     QString::fromUtf8("成功: %1, 失败: %2").arg(successCount).arg(failCount),
                     failCount > 0 ? "warning" : "success");
    
    return successCount > 0;
}

void MalfunctionController::generateTemplate(const QString &fileName)
{
    QXlsx::Document xlsx;
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
    headerFormat.setPatternBackgroundColor(QColor("#4472C4"));
    headerFormat.setFontColor(Qt::white);
    
    QStringList headers = {
        QString::fromUtf8("序号(自动)"), QString::fromUtf8("问题ID(自动)"),
        QString::fromUtf8("标题*"), QString::fromUtf8("所属项目"),
        QString::fromUtf8("故障场地"), QString::fromUtf8("分类"),
        QString::fromUtf8("严重程度"), QString::fromUtf8("优先级"),
        QString::fromUtf8("状态"), QString::fromUtf8("报告人"),
        QString::fromUtf8("责任人"), QString::fromUtf8("报告日期"),
        QString::fromUtf8("预期日期"), QString::fromUtf8("进度(%)"),
        QString::fromUtf8("解决方案")
    };
    
    for (int i = 0; i < headers.size(); ++i) {
        xlsx.write(1, i + 1, headers[i], headerFormat);
        xlsx.setColumnWidth(i + 1, 15);
    }
    
    xlsx.saveAs(fileName);
}

void MalfunctionController::onModelDataChanged()
{
    updateTableDisplay();
    emit recordCountChanged(m_proxyModel->rowCount());
}

void MalfunctionController::onAutoRefreshTimeout()
{
    loadAllData();
}

void MalfunctionController::updateTableDisplay()
{
    if (!m_model) return;
    
    m_tableModel->removeRows(0, m_tableModel->rowCount());
    
    QList<MalfunctionInfo> issues = m_model->getAllIssues();
    for (int i = 0; i < issues.size(); ++i) {
        addIssueToTableModel(issues[i], i + 1);
    }
}

void MalfunctionController::addIssueToTableModel(const MalfunctionInfo &issue, int rowNum)
{
    QList<QStandardItem*> row;
    
    // 序号 - 存储数据库ID
    QStandardItem *numItem = new QStandardItem(QString::number(rowNum));
    numItem->setData(issue.id, Qt::UserRole);
    row << numItem;
    
    row << new QStandardItem(issue.issueId);
    row << new QStandardItem(issue.title);
    row << new QStandardItem(issue.projectName);
    row << new QStandardItem(issue.location);
    row << new QStandardItem(issue.category);
    row << new QStandardItem(issue.module);
    row << new QStandardItem(issue.severity);
    row << new QStandardItem(issue.priority);
    
    // 进度
    QStandardItem *progressItem = new QStandardItem(QString("%1%").arg(issue.progress));
    progressItem->setData(issue.progress, Qt::UserRole);
    row << progressItem;
    
    row << new QStandardItem(issue.status);
    row << new QStandardItem(issue.reportDate);
    row << new QStandardItem(issue.dueDate);
    row << new QStandardItem(issue.reporter);
    row << new QStandardItem(issue.assignee);
    row << new QStandardItem(issue.solution);
    row << new QStandardItem(issue.remarks);
    
    for (auto item : row) {
        item->setEditable(false);
    }
    
    m_tableModel->appendRow(row);
}

void MalfunctionController::applyFilters()
{
    QString keyword = m_searchEdit ? m_searchEdit->text() : "";
    m_proxyModel->setFilterRegularExpression(QRegularExpression(keyword, QRegularExpression::CaseInsensitiveOption));
    emit recordCountChanged(m_proxyModel->rowCount());
}
