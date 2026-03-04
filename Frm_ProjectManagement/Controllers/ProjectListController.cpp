#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file ProjectListController.cpp
 * @brief 项目清单控制器实现
 */

#include "ProjectListController.h"
#include "../Models/ProjectListModel.h"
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

/**
 * @brief 构造函数
 */
ProjectListController::ProjectListController(QObject *parent)
    : QObject(parent)
    , m_model(nullptr)
    , m_tableModel(nullptr)
    , m_proxyModel(nullptr)
    , m_tableView(nullptr)
    , m_searchEdit(nullptr)
    , m_statusCombo(nullptr)
    , m_priorityCombo(nullptr)
    , m_dateFromPicker(nullptr)
    , m_dateToPicker(nullptr)
    , m_refreshTimer(nullptr)
    , m_flashTimer(nullptr)
    , m_flashState(false)
    , m_isDark(false)
{
    // 创建表格模型
    m_tableModel = new QStandardItemModel(this);
    m_tableModel->setHorizontalHeaderLabels({
        QString::fromUtf8("序号"),
        QString::fromUtf8("项目ID"),
        QString::fromUtf8("项目名称"),
        QString::fromUtf8("项目代号"),
        QString::fromUtf8("客户名称"),
        QString::fromUtf8("验收单位"),
        QString::fromUtf8("开始日期"),
        QString::fromUtf8("结束日期"),
        QString::fromUtf8("预算(万)"),
        QString::fromUtf8("进度"),
        QString::fromUtf8("优先级"),
        QString::fromUtf8("状态"),
        QString::fromUtf8("项目经理"),
        QString::fromUtf8("备注")
    });
    
    // 创建代理模型
    m_proxyModel = new QSortFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_tableModel);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxyModel->setFilterKeyColumn(-1);  // 搜索所有列
    
    // 创建定时器
    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, &QTimer::timeout, this, &ProjectListController::onAutoRefreshTimeout);
    
    m_flashTimer = new QTimer(this);
    connect(m_flashTimer, &QTimer::timeout, this, &ProjectListController::onFlashTimeout);
}

/**
 * @brief 析构函数
 */
ProjectListController::~ProjectListController()
{
    stopAutoRefresh();
    stopOverdueFlash();
}

/**
 * @brief 设置数据模型
 */
void ProjectListController::setModel(ProjectListModel *model)
{
    if (m_model) {
        disconnect(m_model, nullptr, this, nullptr);
    }
    
    m_model = model;
    
    if (m_model) {
        connect(m_model, &ProjectListModel::dataChanged,
                this, &ProjectListController::onModelDataChanged);
        connect(m_model, &ProjectListModel::statisticsChanged,
                this, &ProjectListController::statisticsChanged);
    }
}

/**
 * @brief 设置表格视图
 */
void ProjectListController::setTableView(ElaTableView *view)
{
    m_tableView = view;
    if (m_tableView) {
        m_tableView->setModel(m_proxyModel);
    }
}

/**
 * @brief 设置搜索框
 */
void ProjectListController::setSearchEdit(ElaLineEdit *edit)
{
    m_searchEdit = edit;
}

/**
 * @brief 设置筛选控件
 */
void ProjectListController::setFilterWidgets(ElaComboBox *statusCombo, ElaComboBox *priorityCombo,
                                              ElaCalendarPicker *dateFrom, ElaCalendarPicker *dateTo)
{
    m_statusCombo = statusCombo;
    m_priorityCombo = priorityCombo;
    m_dateFromPicker = dateFrom;
    m_dateToPicker = dateTo;
}

/**
 * @brief 加载所有数据
 */
void ProjectListController::loadAllData()
{
    if (m_model) {
        m_model->loadData();
    }
}

/**
 * @brief 刷新数据
 */
void ProjectListController::refreshData()
{
    loadAllData();
    emit dataRefreshed();
    emit showMessage(QString::fromUtf8("刷新成功"), QString::fromUtf8("数据已刷新"), "success");
}

/**
 * @brief 获取当前选中的项目ID
 */
int ProjectListController::getSelectedProjectId() const
{
    if (!m_tableView) return -1;
    
    QModelIndex current = m_tableView->currentIndex();
    if (!current.isValid()) return -1;
    
    // 获取源模型中的行
    QModelIndex sourceIndex = m_proxyModel->mapToSource(current);
    if (!sourceIndex.isValid()) return -1;
    
    // ID存储在第一列的UserRole中
    QStandardItem *item = m_tableModel->item(sourceIndex.row(), 0);
    if (item) {
        return item->data(Qt::UserRole).toInt();
    }
    
    return -1;
}

/**
 * @brief 获取当前选中的项目
 */
ProjectInfo ProjectListController::getSelectedProject() const
{
    int id = getSelectedProjectId();
    if (id > 0 && m_model) {
        return m_model->getProjectById(id);
    }
    return ProjectInfo();
}

/**
 * @brief 启动自动刷新
 */
void ProjectListController::startAutoRefresh(int interval)
{
    if (m_refreshTimer) {
        m_refreshTimer->start(interval);
    }
}

/**
 * @brief 停止自动刷新
 */
void ProjectListController::stopAutoRefresh()
{
    if (m_refreshTimer) {
        m_refreshTimer->stop();
    }
}

/**
 * @brief 启动逾期闪烁
 */
void ProjectListController::startOverdueFlash(int interval)
{
    if (m_flashTimer) {
        m_flashTimer->start(interval);
    }
}

/**
 * @brief 停止逾期闪烁
 */
void ProjectListController::stopOverdueFlash()
{
    if (m_flashTimer) {
        m_flashTimer->stop();
    }
}

/**
 * @brief 更新主题
 */
void ProjectListController::updateTheme(bool isDark)
{
    m_isDark = isDark;
    ElaTableTheme::instance().setDarkMode(isDark);
    
    // 刷新表格显示
    if (m_tableView) {
        m_tableView->viewport()->update();
    }
}

/**
 * @brief 执行搜索
 */
void ProjectListController::onSearch()
{
    applyFilters();
}

/**
 * @brief 重置筛选条件
 */
void ProjectListController::onReset()
{
    if (m_searchEdit) m_searchEdit->clear();
    if (m_statusCombo) m_statusCombo->setCurrentIndex(0);
    if (m_priorityCombo) m_priorityCombo->setCurrentIndex(0);
    if (m_dateFromPicker) m_dateFromPicker->setSelectedDate(QDate::currentDate().addMonths(-6));
    if (m_dateToPicker) m_dateToPicker->setSelectedDate(QDate::currentDate().addMonths(6));
    
    m_proxyModel->setFilterRegularExpression("");
    emit recordCountChanged(m_proxyModel->rowCount());
}

/**
 * @brief 添加项目
 */
bool ProjectListController::addProject(const ProjectInfo &project)
{
    if (!m_model) return false;
    
    ProjectInfo p = project;
    if (p.projectId.isEmpty()) {
        p.projectId = m_model->generateProjectId();
    }
    
    return m_model->addProject(p);
}

/**
 * @brief 编辑项目
 */
bool ProjectListController::editProject(const ProjectInfo &project)
{
    if (!m_model) return false;
    return m_model->updateProject(project);
}

/**
 * @brief 删除选中的项目
 */
bool ProjectListController::deleteSelectedProject()
{
    int id = getSelectedProjectId();
    if (id <= 0 || !m_model) return false;
    return m_model->deleteProject(id);
}

/**
 * @brief 更新选中项目的进度
 */
bool ProjectListController::updateSelectedProgress(int progress)
{
    int id = getSelectedProjectId();
    if (id <= 0 || !m_model) return false;
    return m_model->updateProgress(id, progress);
}

/**
 * @brief 更新选中项目的状态
 */
bool ProjectListController::updateSelectedStatus(const QString &status)
{
    int id = getSelectedProjectId();
    if (id <= 0 || !m_model) return false;
    return m_model->updateStatus(id, status);
}

/**
 * @brief 导出到Excel
 */
bool ProjectListController::exportToExcel(const QString &fileName)
{
    if (!m_model) return false;
    
    QXlsx::Document xlsx;
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
    headerFormat.setPatternBackgroundColor(QColor("#4472C4"));
    headerFormat.setFontColor(Qt::white);
    headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    
    // 写入表头
    QStringList headers = {
        QString::fromUtf8("序号"), QString::fromUtf8("项目ID"), QString::fromUtf8("项目名称"),
        QString::fromUtf8("项目代号"), QString::fromUtf8("客户名称"), QString::fromUtf8("验收单位"),
        QString::fromUtf8("开始日期"), QString::fromUtf8("结束日期"), QString::fromUtf8("预算(万)"),
        QString::fromUtf8("进度(%)"), QString::fromUtf8("优先级"), QString::fromUtf8("状态"),
        QString::fromUtf8("项目经理"), QString::fromUtf8("备注")
    };
    
    for (int i = 0; i < headers.size(); ++i) {
        xlsx.write(1, i + 1, headers[i], headerFormat);
    }
    
    // 写入数据
    QList<ProjectInfo> projects = m_model->getAllProjects();
    for (int row = 0; row < projects.size(); ++row) {
        const ProjectInfo &p = projects[row];
        int r = row + 2;
        xlsx.write(r, 1, row + 1);
        xlsx.write(r, 2, p.projectId);
        xlsx.write(r, 3, p.projectName);
        xlsx.write(r, 4, p.projectCode);
        xlsx.write(r, 5, p.customerName);
        xlsx.write(r, 6, p.acceptanceUnit);
        xlsx.write(r, 7, p.startDate);
        xlsx.write(r, 8, p.endDate);
        xlsx.write(r, 9, p.budget);
        xlsx.write(r, 10, p.progress);
        xlsx.write(r, 11, p.priority);
        xlsx.write(r, 12, p.status);
        xlsx.write(r, 13, p.projectManager);
        xlsx.write(r, 14, p.remarks);
    }
    
    return xlsx.saveAs(fileName);
}

/**
 * @brief 导出到PDF
 */
bool ProjectListController::exportToPDF(const QString &fileName)
{
    if (!m_model) return false;
    
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);
    
    QTextDocument doc;
    QString html = QString::fromUtf8("<h2 style='text-align:center;'>项目清单报表</h2>");
    html += QString::fromUtf8("<p style='text-align:center;'>生成时间: %1</p>")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    html += "<table border='1' cellspacing='0' cellpadding='5' style='width:100%;'>";
    html += QString::fromUtf8("<tr style='background:#4472C4;color:white;'>"
                              "<th>序号</th><th>项目名称</th><th>客户</th>"
                              "<th>开始日期</th><th>结束日期</th><th>进度</th><th>状态</th></tr>");
    
    QList<ProjectInfo> projects = m_model->getAllProjects();
    for (int i = 0; i < projects.size(); ++i) {
        const ProjectInfo &p = projects[i];
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6%</td><td>%7</td></tr>")
                .arg(i + 1).arg(p.projectName).arg(p.customerName)
                .arg(p.startDate).arg(p.endDate).arg(p.progress).arg(p.status);
    }
    html += "</table>";
    
    doc.setHtml(html);
    doc.print(&printer);
    
    return true;
}

/**
 * @brief 从Excel导入
 */
bool ProjectListController::importFromExcel(const QString &fileName)
{
    if (!m_model) return false;
    
    QXlsx::Document xlsx(fileName);
    if (!xlsx.load()) {
        emit showMessage(QString::fromUtf8("导入失败"), QString::fromUtf8("无法打开文件"), "error");
        return false;
    }
    
    int successCount = 0;
    int failCount = 0;
    
    // 从第2行开始读取（第1行是表头）
    int row = 2;
    while (xlsx.read(row, 3).isValid()) {  // 项目名称在第3列
        ProjectInfo p;
        p.projectId = m_model->generateProjectId();
        p.projectName = xlsx.read(row, 3).toString();
        p.projectCode = xlsx.read(row, 4).toString();
        p.customerName = xlsx.read(row, 5).toString();
        p.acceptanceUnit = xlsx.read(row, 6).toString();
        p.startDate = xlsx.read(row, 7).toString();
        p.endDate = xlsx.read(row, 8).toString();
        p.budget = xlsx.read(row, 9).toDouble();
        p.progress = xlsx.read(row, 10).toInt();
        p.priority = xlsx.read(row, 11).toString();
        p.status = xlsx.read(row, 12).toString();
        p.projectManager = xlsx.read(row, 13).toString();
        p.remarks = xlsx.read(row, 14).toString();
        
        if (!p.projectName.isEmpty()) {
            if (m_model->addProject(p)) {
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

/**
 * @brief 生成导入模板
 */
void ProjectListController::generateTemplate(const QString &fileName)
{
    QXlsx::Document xlsx;
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFillPattern(QXlsx::Format::PatternSolid);
    headerFormat.setPatternBackgroundColor(QColor("#4472C4"));
    headerFormat.setFontColor(Qt::white);
    
    QStringList headers = {
        QString::fromUtf8("序号(自动生成)"), QString::fromUtf8("项目ID(自动生成)"),
        QString::fromUtf8("项目名称*"), QString::fromUtf8("项目代号"),
        QString::fromUtf8("客户名称"), QString::fromUtf8("验收单位"),
        QString::fromUtf8("开始日期"), QString::fromUtf8("结束日期"),
        QString::fromUtf8("预算(万)"), QString::fromUtf8("进度(%)"),
        QString::fromUtf8("优先级"), QString::fromUtf8("状态"),
        QString::fromUtf8("项目经理"), QString::fromUtf8("备注")
    };
    
    for (int i = 0; i < headers.size(); ++i) {
        xlsx.write(1, i + 1, headers[i], headerFormat);
        xlsx.setColumnWidth(i + 1, 15);
    }
    
    xlsx.saveAs(fileName);
}

/**
 * @brief Model数据变化处理
 */
void ProjectListController::onModelDataChanged()
{
    updateTableDisplay();
    emit recordCountChanged(m_proxyModel->rowCount());
}

/**
 * @brief 自动刷新定时器触发
 */
void ProjectListController::onAutoRefreshTimeout()
{
    loadAllData();
}

/**
 * @brief 闪烁定时器触发
 */
void ProjectListController::onFlashTimeout()
{
    m_flashState = !m_flashState;
    ElaTableTheme::instance().setFlashState(m_flashState);
    
    if (m_tableView) {
        m_tableView->viewport()->update();
    }
    
    emit flashStateChanged();
}

/**
 * @brief 更新表格显示
 */
void ProjectListController::updateTableDisplay()
{
    if (!m_model) return;
    
    m_tableModel->removeRows(0, m_tableModel->rowCount());
    
    QList<ProjectInfo> projects = m_model->getAllProjects();
    for (int i = 0; i < projects.size(); ++i) {
        addProjectToTableModel(projects[i], i + 1);
    }
}

/**
 * @brief 添加项目到表格模型
 */
void ProjectListController::addProjectToTableModel(const ProjectInfo &project, int rowNum)
{
    QList<QStandardItem*> row;
    
    // 序号 - 存储数据库ID
    QStandardItem *numItem = new QStandardItem(QString::number(rowNum));
    numItem->setData(project.id, Qt::UserRole);  // 存储数据库ID
    row << numItem;
    
    row << new QStandardItem(project.projectId);
    row << new QStandardItem(project.projectName);
    row << new QStandardItem(project.projectCode);
    row << new QStandardItem(project.customerName);
    row << new QStandardItem(project.acceptanceUnit);
    row << new QStandardItem(project.startDate);
    row << new QStandardItem(project.endDate);
    row << new QStandardItem(QString::number(project.budget, 'f', 1));
    
    // 进度 - 存储到UserRole用于代理绘制
    QStandardItem *progressItem = new QStandardItem(QString("%1%").arg(project.progress));
    progressItem->setData(project.progress, Qt::UserRole);
    row << progressItem;
    
    row << new QStandardItem(project.priority);
    row << new QStandardItem(project.status);
    row << new QStandardItem(project.projectManager);
    row << new QStandardItem(project.remarks);
    
    // 设置所有项不可编辑
    for (auto item : row) {
        item->setEditable(false);
    }
    
    m_tableModel->appendRow(row);
}

/**
 * @brief 应用筛选条件
 */
void ProjectListController::applyFilters()
{
    QString keyword = m_searchEdit ? m_searchEdit->text() : "";
    m_proxyModel->setFilterRegularExpression(QRegularExpression(keyword, QRegularExpression::CaseInsensitiveOption));
    emit recordCountChanged(m_proxyModel->rowCount());
}
