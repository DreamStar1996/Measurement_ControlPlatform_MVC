#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file MalfunctionListModel.cpp
 * @brief 故障清单数据模型实现
 */

#include "MalfunctionListModel.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QDebug>

/**
 * @brief 构造函数
 */
MalfunctionListModel::MalfunctionListModel(QObject *parent)
    : QObject(parent)
{
}

/**
 * @brief 析构函数
 */
MalfunctionListModel::~MalfunctionListModel()
{
}

/**
 * @brief 设置数据库连接
 */
void MalfunctionListModel::setDatabase(QSqlDatabase database)
{
    m_db = database;
}

/**
 * @brief 确保数据表存在
 */
void MalfunctionListModel::ensureTableExists()
{
    if (!m_db.isOpen()) return;
    
    QSqlQuery query(m_db);
    
    QString createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS Malfunction_main_table (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            issue_id TEXT UNIQUE,
            title TEXT NOT NULL,
            description TEXT,
            project_name TEXT,
            location TEXT,
            priority TEXT DEFAULT '普通',
            severity TEXT DEFAULT '一般',
            status TEXT DEFAULT '待处理',
            reporter TEXT,
            assignee TEXT,
            report_date DATE,
            due_date DATE,
            resolved_date DATE,
            category TEXT,
            module TEXT,
            source_type TEXT,
            source_id TEXT,
            solution TEXT,
            impact_assessment TEXT,
            related_docs TEXT,
            progress INTEGER DEFAULT 0,
            labels TEXT,
            remarks TEXT,
            is_deleted INTEGER DEFAULT 0,
            create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            update_time DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    
    if (!query.exec(createTableSQL)) {
        qDebug() << "MalfunctionListModel: 创建表失败:" << query.lastError().text();
    }
}

/**
 * @brief 根据索引获取故障
 */
MalfunctionInfo MalfunctionListModel::getIssue(int index) const
{
    if (index >= 0 && index < m_issues.size()) {
        return m_issues.at(index);
    }
    return MalfunctionInfo();
}

/**
 * @brief 根据数据库ID获取故障
 */
MalfunctionInfo MalfunctionListModel::getIssueById(int id) const
{
    for (const MalfunctionInfo &issue : m_issues) {
        if (issue.id == id) {
            return issue;
        }
    }
    
    // 如果内存中没有，从数据库查询
    if (!m_db.isOpen()) return MalfunctionInfo();
    
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM Malfunction_main_table WHERE id = ? AND is_deleted = 0");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        MalfunctionInfo issue;
        issue.id = query.value("id").toInt();
        issue.issueId = query.value("issue_id").toString();
        issue.title = query.value("title").toString();
        issue.description = query.value("description").toString();
        issue.projectName = query.value("project_name").toString();
        issue.location = query.value("location").toString();
        issue.priority = query.value("priority").toString();
        issue.severity = query.value("severity").toString();
        issue.status = query.value("status").toString();
        issue.reporter = query.value("reporter").toString();
        issue.assignee = query.value("assignee").toString();
        issue.reportDate = query.value("report_date").toString();
        issue.dueDate = query.value("due_date").toString();
        issue.resolvedDate = query.value("resolved_date").toString();
        issue.category = query.value("category").toString();
        issue.module = query.value("module").toString();
        issue.sourceType = query.value("source_type").toString();
        issue.sourceId = query.value("source_id").toString();
        issue.solution = query.value("solution").toString();
        issue.impactAssessment = query.value("impact_assessment").toString();
        issue.relatedDocs = query.value("related_docs").toString();
        issue.progress = query.value("progress").toInt();
        issue.labels = query.value("labels").toString();
        issue.remarks = query.value("remarks").toString();
        issue.createTime = query.value("create_time").toString();
        issue.updateTime = query.value("update_time").toString();
        return issue;
    }
    
    return MalfunctionInfo();
}

/**
 * @brief 添加故障
 */
bool MalfunctionListModel::addIssue(const MalfunctionInfo &issue)
{
    if (!m_db.isOpen()) {
        emit errorOccurred(QString::fromUtf8("数据库未连接"));
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO Malfunction_main_table (
            issue_id, title, description, project_name, location,
            priority, severity, status, reporter, assignee,
            report_date, due_date, resolved_date, category, module,
            source_type, source_id, solution, impact_assessment, related_docs,
            progress, labels, remarks
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )");
    
    query.addBindValue(issue.issueId);
    query.addBindValue(issue.title);
    query.addBindValue(issue.description);
    query.addBindValue(issue.projectName);
    query.addBindValue(issue.location);
    query.addBindValue(issue.priority);
    query.addBindValue(issue.severity);
    query.addBindValue(issue.status);
    query.addBindValue(issue.reporter);
    query.addBindValue(issue.assignee);
    query.addBindValue(issue.reportDate);
    query.addBindValue(issue.dueDate);
    query.addBindValue(issue.resolvedDate);
    query.addBindValue(issue.category);
    query.addBindValue(issue.module);
    query.addBindValue(issue.sourceType);
    query.addBindValue(issue.sourceId);
    query.addBindValue(issue.solution);
    query.addBindValue(issue.impactAssessment);
    query.addBindValue(issue.relatedDocs);
    query.addBindValue(issue.progress);
    query.addBindValue(issue.labels);
    query.addBindValue(issue.remarks);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("添加故障失败: %1").arg(query.lastError().text()));
        return false;
    }
    
    loadData();
    return true;
}

/**
 * @brief 更新故障
 */
bool MalfunctionListModel::updateIssue(const MalfunctionInfo &issue)
{
    if (!m_db.isOpen()) {
        emit errorOccurred(QString::fromUtf8("数据库未连接"));
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        UPDATE Malfunction_main_table SET
            title = ?, description = ?, project_name = ?, location = ?,
            priority = ?, severity = ?, status = ?, reporter = ?, assignee = ?,
            report_date = ?, due_date = ?, resolved_date = ?, category = ?, module = ?,
            source_type = ?, source_id = ?, solution = ?, impact_assessment = ?, related_docs = ?,
            progress = ?, labels = ?, remarks = ?, update_time = CURRENT_TIMESTAMP
        WHERE id = ?
    )");
    
    query.addBindValue(issue.title);
    query.addBindValue(issue.description);
    query.addBindValue(issue.projectName);
    query.addBindValue(issue.location);
    query.addBindValue(issue.priority);
    query.addBindValue(issue.severity);
    query.addBindValue(issue.status);
    query.addBindValue(issue.reporter);
    query.addBindValue(issue.assignee);
    query.addBindValue(issue.reportDate);
    query.addBindValue(issue.dueDate);
    query.addBindValue(issue.resolvedDate);
    query.addBindValue(issue.category);
    query.addBindValue(issue.module);
    query.addBindValue(issue.sourceType);
    query.addBindValue(issue.sourceId);
    query.addBindValue(issue.solution);
    query.addBindValue(issue.impactAssessment);
    query.addBindValue(issue.relatedDocs);
    query.addBindValue(issue.progress);
    query.addBindValue(issue.labels);
    query.addBindValue(issue.remarks);
    query.addBindValue(issue.id);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("更新故障失败: %1").arg(query.lastError().text()));
        return false;
    }
    
    loadData();
    return true;
}

/**
 * @brief 删除故障（软删除）
 */
bool MalfunctionListModel::deleteIssue(int id)
{
    if (!m_db.isOpen()) {
        emit errorOccurred(QString::fromUtf8("数据库未连接"));
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE Malfunction_main_table SET is_deleted = 1, update_time = CURRENT_TIMESTAMP WHERE id = ?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("删除故障失败: %1").arg(query.lastError().text()));
        return false;
    }
    
    loadData();
    return true;
}

/**
 * @brief 更新故障进度
 */
bool MalfunctionListModel::updateProgress(int id, int progress)
{
    if (!m_db.isOpen()) return false;
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE Malfunction_main_table SET progress = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
    query.addBindValue(progress);
    query.addBindValue(id);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("更新进度失败"));
        return false;
    }
    
    loadData();
    return true;
}

/**
 * @brief 更新故障状态
 */
bool MalfunctionListModel::updateStatus(int id, const QString &status)
{
    if (!m_db.isOpen()) return false;
    
    QSqlQuery query(m_db);
    
    // 如果状态是已解决，同时更新解决日期
    if (status == QString::fromUtf8("已解决")) {
        query.prepare("UPDATE Malfunction_main_table SET status = ?, resolved_date = date('now'), update_time = CURRENT_TIMESTAMP WHERE id = ?");
    } else {
        query.prepare("UPDATE Malfunction_main_table SET status = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
    }
    query.addBindValue(status);
    query.addBindValue(id);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("更新状态失败"));
        return false;
    }
    
    loadData();
    return true;
}

/**
 * @brief 指派故障给某人
 */
bool MalfunctionListModel::assignTo(int id, const QString &assignee)
{
    if (!m_db.isOpen()) return false;
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE Malfunction_main_table SET assignee = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
    query.addBindValue(assignee);
    query.addBindValue(id);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("指派失败"));
        return false;
    }
    
    loadData();
    return true;
}

/**
 * @brief 生成新的故障ID
 */
QString MalfunctionListModel::generateIssueId()
{
    int year = QDate::currentDate().year();
    int maxNum = 0;
    
    if (m_db.isOpen()) {
        QSqlQuery query(m_db);
        query.prepare("SELECT MAX(CAST(SUBSTR(issue_id, -4) AS INTEGER)) FROM Malfunction_main_table WHERE issue_id LIKE ?");
        query.addBindValue(QString("ISS-%1-%").arg(year));
        
        if (query.exec() && query.next()) {
            maxNum = query.value(0).toInt();
        }
    }
    
    return QString("ISS-%1-%2").arg(year).arg(maxNum + 1, 4, 10, QChar('0'));
}

/**
 * @brief 计算剩余/逾期天数
 */
int MalfunctionListModel::calculateDaysRemaining(const QString &dueDate) const
{
    if (dueDate.isEmpty()) return 0;
    
    QDate due = QDate::fromString(dueDate, "yyyy-MM-dd");
    if (!due.isValid()) return 0;
    
    return QDate::currentDate().daysTo(due);
}

/**
 * @brief 从数据库加载所有故障
 */
void MalfunctionListModel::loadData()
{
    m_issues.clear();
    
    if (!m_db.isOpen()) {
        qDebug() << "MalfunctionListModel: 数据库未连接";
        emit dataChanged();
        return;
    }
    
    QSqlQuery query(m_db);
    query.exec("SELECT * FROM Malfunction_main_table WHERE is_deleted = 0 ORDER BY id DESC");
    
    while (query.next()) {
        MalfunctionInfo issue;
        issue.id = query.value("id").toInt();
        issue.issueId = query.value("issue_id").toString();
        issue.title = query.value("title").toString();
        issue.description = query.value("description").toString();
        issue.projectName = query.value("project_name").toString();
        issue.location = query.value("location").toString();
        issue.priority = query.value("priority").toString();
        issue.severity = query.value("severity").toString();
        issue.status = query.value("status").toString();
        issue.reporter = query.value("reporter").toString();
        issue.assignee = query.value("assignee").toString();
        issue.reportDate = query.value("report_date").toString();
        issue.dueDate = query.value("due_date").toString();
        issue.resolvedDate = query.value("resolved_date").toString();
        issue.category = query.value("category").toString();
        issue.module = query.value("module").toString();
        issue.sourceType = query.value("source_type").toString();
        issue.sourceId = query.value("source_id").toString();
        issue.solution = query.value("solution").toString();
        issue.impactAssessment = query.value("impact_assessment").toString();
        issue.relatedDocs = query.value("related_docs").toString();
        issue.progress = query.value("progress").toInt();
        issue.labels = query.value("labels").toString();
        issue.remarks = query.value("remarks").toString();
        issue.createTime = query.value("create_time").toString();
        issue.updateTime = query.value("update_time").toString();
        
        m_issues.append(issue);
    }
    
    calculateStatistics();
    emit dataChanged();
}

/**
 * @brief 刷新数据
 */
void MalfunctionListModel::refresh()
{
    loadData();
}

/**
 * @brief 计算统计数据
 */
void MalfunctionListModel::calculateStatistics()
{
    m_statistics = MalfunctionStatistics();
    
    QDate today = QDate::currentDate();
    
    for (const MalfunctionInfo &issue : m_issues) {
        m_statistics.totalCount++;
        
        // 按状态统计
        if (issue.status == QString::fromUtf8("待处理")) {
            m_statistics.pendingCount++;
        } else if (issue.status == QString::fromUtf8("处理中")) {
            m_statistics.processingCount++;
        } else if (issue.status == QString::fromUtf8("待验证")) {
            m_statistics.verifyingCount++;
        } else if (issue.status == QString::fromUtf8("已解决")) {
            m_statistics.resolvedCount++;
        } else if (issue.status == QString::fromUtf8("已关闭")) {
            m_statistics.closedCount++;
        } else if (issue.status == QString::fromUtf8("已拒绝")) {
            m_statistics.rejectedCount++;
        }
        
        // 统计严重/致命问题
        if (issue.severity == QString::fromUtf8("严重") || 
            issue.severity == QString::fromUtf8("致命")) {
            m_statistics.criticalCount++;
        }
        
        // 统计逾期（未解决且已过期）
        if (!issue.dueDate.isEmpty() && 
            issue.status != QString::fromUtf8("已解决") &&
            issue.status != QString::fromUtf8("已关闭") &&
            issue.status != QString::fromUtf8("已拒绝")) {
            QDate dueDate = QDate::fromString(issue.dueDate, "yyyy-MM-dd");
            if (dueDate.isValid() && dueDate < today) {
                m_statistics.overdueCount++;
            }
        }
    }
    
    // 计算解决率
    if (m_statistics.totalCount > 0) {
        int solved = m_statistics.resolvedCount + m_statistics.closedCount;
        m_statistics.resolveRate = (double)solved / m_statistics.totalCount * 100.0;
    }
    
    emit statisticsChanged();
}
