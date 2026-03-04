#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file ProjectListModel.cpp
 * @brief 项目清单数据模型实现
 */

#include "ProjectListModel.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QDebug>

/**
 * @brief 构造函数
 */
ProjectListModel::ProjectListModel(QObject *parent)
    : QObject(parent)
{
}

/**
 * @brief 析构函数
 */
ProjectListModel::~ProjectListModel()
{
}

/**
 * @brief 设置数据库连接
 * @param database 数据库连接
 */
void ProjectListModel::setDatabase(QSqlDatabase database)
{
    m_db = database;
}

/**
 * @brief 确保数据表存在
 */
void ProjectListModel::ensureTableExists()
{
    if (!m_db.isOpen()) return;
    
    QSqlQuery query(m_db);
    
    // 创建项目主表
    QString createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS Project_main_table (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            project_id TEXT UNIQUE,
            project_name TEXT NOT NULL,
            project_code TEXT,
            project_description TEXT,
            customer_name TEXT,
            customer_contact TEXT,
            contact_phone TEXT,
            acceptance_unit TEXT,
            project_location TEXT,
            start_date DATE,
            end_date DATE,
            status TEXT DEFAULT '未开始',
            progress INTEGER DEFAULT 0,
            priority TEXT DEFAULT '普通',
            budget REAL DEFAULT 0,
            actual_cost REAL DEFAULT 0,
            contract_amount REAL DEFAULT 0,
            payment_received REAL DEFAULT 0,
            category_name TEXT,
            project_manager TEXT,
            team_members TEXT,
            tags TEXT,
            remarks TEXT,
            data_source TEXT,
            is_deleted INTEGER DEFAULT 0,
            create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            update_time DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    
    if (!query.exec(createTableSQL)) {
        qDebug() << "ProjectListModel: 创建表失败:" << query.lastError().text();
    }
}

/**
 * @brief 根据索引获取项目
 */
ProjectInfo ProjectListModel::getProject(int index) const
{
    if (index >= 0 && index < m_projects.size()) {
        return m_projects.at(index);
    }
    return ProjectInfo();
}

/**
 * @brief 根据数据库ID获取项目
 */
ProjectInfo ProjectListModel::getProjectById(int id) const
{
    for (const ProjectInfo &p : m_projects) {
        if (p.id == id) {
            return p;
        }
    }
    
    // 如果内存中没有，从数据库查询
    if (!m_db.isOpen()) return ProjectInfo();
    
    QSqlQuery query(m_db);
    query.prepare("SELECT * FROM Project_main_table WHERE id = ? AND is_deleted = 0");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        ProjectInfo p;
        p.id = query.value("id").toInt();
        p.projectId = query.value("project_id").toString();
        p.projectName = query.value("project_name").toString();
        p.projectCode = query.value("project_code").toString();
        p.projectDescription = query.value("project_description").toString();
        p.customerName = query.value("customer_name").toString();
        p.customerContact = query.value("customer_contact").toString();
        p.contactPhone = query.value("contact_phone").toString();
        p.acceptanceUnit = query.value("acceptance_unit").toString();
        p.projectLocation = query.value("project_location").toString();
        p.startDate = query.value("start_date").toString();
        p.endDate = query.value("end_date").toString();
        p.status = query.value("status").toString();
        p.progress = query.value("progress").toInt();
        p.priority = query.value("priority").toString();
        p.budget = query.value("budget").toDouble();
        p.actualCost = query.value("actual_cost").toDouble();
        p.contractAmount = query.value("contract_amount").toDouble();
        p.paymentReceived = query.value("payment_received").toDouble();
        p.categoryName = query.value("category_name").toString();
        p.projectManager = query.value("project_manager").toString();
        p.teamMembers = query.value("team_members").toString();
        p.tags = query.value("tags").toString();
        p.remarks = query.value("remarks").toString();
        p.dataSource = query.value("data_source").toString();
        return p;
    }
    
    return ProjectInfo();
}

/**
 * @brief 添加项目
 */
bool ProjectListModel::addProject(const ProjectInfo &project)
{
    if (!m_db.isOpen()) {
        emit errorOccurred(QString::fromUtf8("数据库未连接"));
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO Project_main_table (
            project_id, project_name, project_code, project_description,
            customer_name, customer_contact, contact_phone, acceptance_unit,
            project_location, start_date, end_date, status, progress, priority,
            budget, actual_cost, contract_amount, payment_received,
            category_name, project_manager, team_members, tags, remarks, data_source
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    )");
    
    query.addBindValue(project.projectId);
    query.addBindValue(project.projectName);
    query.addBindValue(project.projectCode);
    query.addBindValue(project.projectDescription);
    query.addBindValue(project.customerName);
    query.addBindValue(project.customerContact);
    query.addBindValue(project.contactPhone);
    query.addBindValue(project.acceptanceUnit);
    query.addBindValue(project.projectLocation);
    query.addBindValue(project.startDate);
    query.addBindValue(project.endDate);
    query.addBindValue(project.status);
    query.addBindValue(project.progress);
    query.addBindValue(project.priority);
    query.addBindValue(project.budget);
    query.addBindValue(project.actualCost);
    query.addBindValue(project.contractAmount);
    query.addBindValue(project.paymentReceived);
    query.addBindValue(project.categoryName);
    query.addBindValue(project.projectManager);
    query.addBindValue(project.teamMembers);
    query.addBindValue(project.tags);
    query.addBindValue(project.remarks);
    query.addBindValue(project.dataSource);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("添加项目失败: %1").arg(query.lastError().text()));
        return false;
    }
    
    loadData();  // 重新加载数据
    return true;
}

/**
 * @brief 更新项目
 */
bool ProjectListModel::updateProject(const ProjectInfo &project)
{
    if (!m_db.isOpen()) {
        emit errorOccurred(QString::fromUtf8("数据库未连接"));
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare(R"(
        UPDATE Project_main_table SET
            project_name = ?, project_code = ?, project_description = ?,
            customer_name = ?, customer_contact = ?, contact_phone = ?,
            acceptance_unit = ?, project_location = ?, start_date = ?,
            end_date = ?, status = ?, progress = ?, priority = ?,
            budget = ?, actual_cost = ?, contract_amount = ?, payment_received = ?,
            category_name = ?, project_manager = ?, team_members = ?,
            tags = ?, remarks = ?, data_source = ?, update_time = CURRENT_TIMESTAMP
        WHERE id = ?
    )");
    
    query.addBindValue(project.projectName);
    query.addBindValue(project.projectCode);
    query.addBindValue(project.projectDescription);
    query.addBindValue(project.customerName);
    query.addBindValue(project.customerContact);
    query.addBindValue(project.contactPhone);
    query.addBindValue(project.acceptanceUnit);
    query.addBindValue(project.projectLocation);
    query.addBindValue(project.startDate);
    query.addBindValue(project.endDate);
    query.addBindValue(project.status);
    query.addBindValue(project.progress);
    query.addBindValue(project.priority);
    query.addBindValue(project.budget);
    query.addBindValue(project.actualCost);
    query.addBindValue(project.contractAmount);
    query.addBindValue(project.paymentReceived);
    query.addBindValue(project.categoryName);
    query.addBindValue(project.projectManager);
    query.addBindValue(project.teamMembers);
    query.addBindValue(project.tags);
    query.addBindValue(project.remarks);
    query.addBindValue(project.dataSource);
    query.addBindValue(project.id);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("更新项目失败: %1").arg(query.lastError().text()));
        return false;
    }
    
    loadData();  // 重新加载数据
    return true;
}

/**
 * @brief 删除项目（软删除）
 */
bool ProjectListModel::deleteProject(int id)
{
    if (!m_db.isOpen()) {
        emit errorOccurred(QString::fromUtf8("数据库未连接"));
        return false;
    }
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE Project_main_table SET is_deleted = 1, update_time = CURRENT_TIMESTAMP WHERE id = ?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        emit errorOccurred(QString::fromUtf8("删除项目失败: %1").arg(query.lastError().text()));
        return false;
    }
    
    loadData();  // 重新加载数据
    return true;
}

/**
 * @brief 更新项目进度
 */
bool ProjectListModel::updateProgress(int id, int progress)
{
    if (!m_db.isOpen()) return false;
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE Project_main_table SET progress = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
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
 * @brief 更新项目状态
 */
bool ProjectListModel::updateStatus(int id, const QString &status)
{
    if (!m_db.isOpen()) return false;
    
    QSqlQuery query(m_db);
    query.prepare("UPDATE Project_main_table SET status = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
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
 * @brief 生成新的项目ID
 */
QString ProjectListModel::generateProjectId()
{
    int year = QDate::currentDate().year();
    int maxNum = 0;
    
    if (m_db.isOpen()) {
        QSqlQuery query(m_db);
        query.prepare("SELECT MAX(CAST(SUBSTR(project_id, -4) AS INTEGER)) FROM Project_main_table WHERE project_id LIKE ?");
        query.addBindValue(QString("PRJ-%1-%").arg(year));
        
        if (query.exec() && query.next()) {
            maxNum = query.value(0).toInt();
        }
    }
    
    return QString("PRJ-%1-%2").arg(year).arg(maxNum + 1, 4, 10, QChar('0'));
}

/**
 * @brief 从数据库加载所有项目
 */
void ProjectListModel::loadData()
{
    m_projects.clear();
    
    if (!m_db.isOpen()) {
        qDebug() << "ProjectListModel: 数据库未连接";
        emit dataChanged();
        return;
    }
    
    QSqlQuery query(m_db);
    query.exec("SELECT * FROM Project_main_table WHERE is_deleted = 0 ORDER BY id DESC");
    
    while (query.next()) {
        ProjectInfo p;
        p.id = query.value("id").toInt();
        p.projectId = query.value("project_id").toString();
        p.projectName = query.value("project_name").toString();
        p.projectCode = query.value("project_code").toString();
        p.projectDescription = query.value("project_description").toString();
        p.customerName = query.value("customer_name").toString();
        p.customerContact = query.value("customer_contact").toString();
        p.contactPhone = query.value("contact_phone").toString();
        p.acceptanceUnit = query.value("acceptance_unit").toString();
        p.projectLocation = query.value("project_location").toString();
        p.startDate = query.value("start_date").toString();
        p.endDate = query.value("end_date").toString();
        p.status = query.value("status").toString();
        p.progress = query.value("progress").toInt();
        p.priority = query.value("priority").toString();
        p.budget = query.value("budget").toDouble();
        p.actualCost = query.value("actual_cost").toDouble();
        p.contractAmount = query.value("contract_amount").toDouble();
        p.paymentReceived = query.value("payment_received").toDouble();
        p.categoryName = query.value("category_name").toString();
        p.projectManager = query.value("project_manager").toString();
        p.teamMembers = query.value("team_members").toString();
        p.tags = query.value("tags").toString();
        p.remarks = query.value("remarks").toString();
        p.dataSource = query.value("data_source").toString();
        
        m_projects.append(p);
    }
    
    calculateStatistics();
    emit dataChanged();
}

/**
 * @brief 刷新数据
 */
void ProjectListModel::refresh()
{
    loadData();
}

/**
 * @brief 计算统计数据
 */
void ProjectListModel::calculateStatistics()
{
    m_statistics = ProjectStatistics();
    
    QDate today = QDate::currentDate();
    
    for (const ProjectInfo &p : m_projects) {
        m_statistics.totalCount++;
        m_statistics.totalBudget += p.budget;
        m_statistics.totalContract += p.contractAmount;
        m_statistics.totalPayment += p.paymentReceived;
        
        // 按状态统计
        if (p.status == QString::fromUtf8("进行中")) {
            m_statistics.ongoingCount++;
        } else if (p.status == QString::fromUtf8("已完成")) {
            m_statistics.completedCount++;
        } else if (p.status == QString::fromUtf8("已暂停")) {
            m_statistics.pausedCount++;
        } else if (p.status == QString::fromUtf8("已逾期")) {
            m_statistics.overdueCount++;
        } else if (p.status == QString::fromUtf8("未开始")) {
            m_statistics.notStartedCount++;
        }
        
        // 检查逾期（结束日期已过但未完成）
        if (!p.endDate.isEmpty() && p.status != QString::fromUtf8("已完成")) {
            QDate endDate = QDate::fromString(p.endDate, "yyyy-MM-dd");
            if (endDate.isValid() && endDate < today) {
                // 如果状态不是已逾期，更新状态
                if (p.status != QString::fromUtf8("已逾期")) {
                    m_statistics.overdueCount++;
                }
            }
        }
    }
    
    // 计算完成率
    if (m_statistics.totalCount > 0) {
        m_statistics.completionRate = (double)m_statistics.completedCount / m_statistics.totalCount * 100.0;
    }
    
    emit statisticsChanged();
}
