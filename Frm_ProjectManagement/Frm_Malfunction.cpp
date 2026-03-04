#include "Frm_Malfunction.h"
#include "Dialogs/MalfunctionEditDialog.h"
#include "../Frm_Theme/ElaWidgets.h"
#include "../Frm_Theme/ElaTheme.h"
#include "../Frm_Theme/ElaMessageBar.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDate>
#include <QStyledItemDelegate>
#include <QPainter>
#include <QPrinter>
#include <QTextDocument>
#include <QDesktopServices>
#include <QUrl>
#include <QDebug>
#include <QScrollArea>
#include <QCoreApplication>
#include <QTextBrowser>
#include <QGraphicsDropShadowEffect>

// QXlsx
#include "xlsxdocument.h"
#include "xlsxformat.h"

// 全局暗色模式标记 (文件内静态变量)
static bool g_isDarkMode = false;

// 获取文字颜色
static QString getTextColor() {
    return g_isDarkMode ? "#e5e7eb" : "#374151";
}

// ==================== 自定义代理类 ====================

// 获取严重程度背景色（用于严重/致命行）
static QColor getCriticalBgColor(const QModelIndex &index) {
    // 获取同一行的严重程度列（列7）
    QModelIndex severityIdx = index.sibling(index.row(), 7);
    QString severity = severityIdx.data().toString();
    if (severity == QString::fromUtf8("严重") || severity == QString::fromUtf8("致命")) {
        return g_isDarkMode ? QColor("#450a0a") : QColor("#fef2f2");
    }
    return QColor();  // 无效颜色表示不需要特殊背景
}

// 通用行代理 - 处理严重/致命行的淡红背景
class CriticalRowDelegate : public QStyledItemDelegate {
public:
    CriticalRowDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 绘制严重/致命行的淡红背景
        QColor criticalBg = getCriticalBgColor(index);
        if (criticalBg.isValid() && !(option.state & QStyle::State_Selected)) {
            painter->fillRect(option.rect, criticalBg);
        } else if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
        }
        
        // 绘制文字
        QString text = index.data(Qt::DisplayRole).toString();
        QColor textColor = (option.state & QStyle::State_Selected) ? Qt::white : QColor(getTextColor());
        painter->setPen(textColor);
        QRect textRect = option.rect.adjusted(8, 0, -8, 0);
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, text);
        
        painter->restore();
    }
};

// 进度条代理
class IssueProgressDelegate : public QStyledItemDelegate {
public:
    IssueProgressDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        int progress = index.data(Qt::UserRole).toInt();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 绘制严重/致命行的淡红背景
        QColor criticalBg = getCriticalBgColor(index);
        if (criticalBg.isValid() && !(option.state & QStyle::State_Selected)) {
            painter->fillRect(option.rect, criticalBg);
        } else if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
        }
        
        QRect rect = option.rect.adjusted(6, 10, -6, -10);
        
        // 背景
        painter->setPen(Qt::NoPen);
        painter->setBrush(g_isDarkMode ? QColor(55, 65, 81) : QColor(229, 231, 235));
        painter->drawRoundedRect(rect, 4, 4);
        
        // 进度条
        if (progress > 0) {
            QRect pRect = rect;
            pRect.setWidth(rect.width() * progress / 100);
            QColor color;
            if (progress >= 100) color = QColor("#22c55e");
            else if (progress >= 70) color = QColor("#3b82f6");
            else if (progress >= 40) color = QColor("#f59e0b");
            else color = QColor("#ef4444");
            painter->setBrush(color);
            painter->drawRoundedRect(pRect, 4, 4);
        }
        
        // 文字
        painter->setPen(progress > 50 ? Qt::white : QColor(getTextColor()));
        QFont font = painter->font();
        font.setPointSize(9);
        font.setBold(true);
        painter->setFont(font);
        painter->drawText(rect, Qt::AlignCenter, QString("%1%").arg(progress));
        
        painter->restore();
    }
};

// 状态代理 - 使用圆点（不使用Emoji）
class IssueStatusDelegate : public QStyledItemDelegate {
public:
    IssueStatusDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QString status = index.data().toString();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 绘制严重/致命行的淡红背景
        QColor criticalBg = getCriticalBgColor(index);
        if (criticalBg.isValid() && !(option.state & QStyle::State_Selected)) {
            painter->fillRect(option.rect, criticalBg);
        } else if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
        }
        
        QColor dotColor, textColor;
        
        if (status == QString::fromUtf8("待处理")) {
            dotColor = QColor("#9ca3af");
            textColor = QColor(getTextColor());
        } else if (status == QString::fromUtf8("处理中")) {
            dotColor = QColor("#3b82f6");
            textColor = QColor("#2563eb");
        } else if (status == QString::fromUtf8("待验证")) {
            dotColor = QColor("#f59e0b");
            textColor = QColor("#d97706");
        } else if (status == QString::fromUtf8("已解决")) {
            dotColor = QColor("#22c55e");
            textColor = QColor("#16a34a");
        } else if (status == QString::fromUtf8("已关闭")) {
            dotColor = QColor("#a855f7");
            textColor = QColor("#9333ea");
        } else if (status == QString::fromUtf8("已拒绝")) {
            dotColor = QColor("#ef4444");
            textColor = QColor("#dc2626");
        } else {
            dotColor = QColor("#6b7280");
            textColor = QColor(getTextColor());
        }
        
        int dotSize = 10;
        int spacing = 6;
        QRect rect = option.rect;
        
        // 绘制圆点
        int dotX = rect.x() + 12;
        int dotY = rect.center().y() - dotSize / 2;
        painter->setBrush(dotColor);
        painter->setPen(Qt::NoPen);
        painter->drawEllipse(dotX, dotY, dotSize, dotSize);
        
        // 绘制文字
        painter->setPen(textColor);
        QFont font = painter->font();
        font.setPointSize(10);
        font.setBold(true);
        painter->setFont(font);
        QRect textRect = rect.adjusted(dotX + dotSize + spacing - rect.x(), 0, -6, 0);
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, status);
        
        painter->restore();
    }
};

// 优先级代理 - 使用圆点
class IssuePriorityDelegate : public QStyledItemDelegate {
public:
    IssuePriorityDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QString priority = index.data().toString();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 绘制严重/致命行的淡红背景
        QColor criticalBg = getCriticalBgColor(index);
        if (criticalBg.isValid() && !(option.state & QStyle::State_Selected)) {
            painter->fillRect(option.rect, criticalBg);
        } else if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
        }
        
        QColor dotColor, textColor = QColor(getTextColor());
        
        if (priority == QString::fromUtf8("紧急")) {
            dotColor = QColor("#ef4444");
            textColor = QColor("#ef4444");
        } else if (priority == QString::fromUtf8("高")) {
            dotColor = QColor("#f59e0b");
            textColor = QColor("#d97706");
        } else if (priority == QString::fromUtf8("普通")) {
            dotColor = QColor("#22c55e");
            textColor = QColor("#16a34a");
        } else {
            dotColor = QColor("#3b82f6");
            textColor = QColor("#2563eb");
        }
        
        int dotSize = 10;
        int spacing = 6;
        QRect rect = option.rect;
        
        // 绘制圆点
        int dotX = rect.x() + 12;
        int dotY = rect.center().y() - dotSize / 2;
        painter->setBrush(dotColor);
        painter->setPen(Qt::NoPen);
        painter->drawEllipse(dotX, dotY, dotSize, dotSize);
        
        // 绘制文字
        painter->setPen(textColor);
        QFont font = painter->font();
        font.setPointSize(10);
        font.setBold(true);
        painter->setFont(font);
        QRect textRect = rect.adjusted(dotX + dotSize + spacing - rect.x(), 0, -6, 0);
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, priority);
        
        painter->restore();
    }
};

// 严重程度代理 - 使用圆点
class IssueSeverityDelegate : public QStyledItemDelegate {
public:
    IssueSeverityDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QString severity = index.data().toString();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 绘制严重/致命行的淡红背景
        QColor criticalBg = getCriticalBgColor(index);
        if (criticalBg.isValid() && !(option.state & QStyle::State_Selected)) {
            painter->fillRect(option.rect, criticalBg);
        } else if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
        }
        
        QColor bgColor, fgColor;
        
        if (severity == QString::fromUtf8("致命")) {
            bgColor = QColor(139, 0, 0);
            fgColor = Qt::white;
        } else if (severity == QString::fromUtf8("严重")) {
            bgColor = QColor("#ef4444");
            fgColor = Qt::white;
        } else if (severity == QString::fromUtf8("一般")) {
            bgColor = QColor("#f59e0b");
            fgColor = Qt::white;
        } else {
            bgColor = QColor("#3b82f6");
            fgColor = Qt::white;
        }
        
        QRect rect = option.rect.adjusted(10, 8, -10, -8);
        
        painter->setBrush(bgColor);
        painter->setPen(Qt::NoPen);
        painter->drawRoundedRect(rect, 4, 4);
        
        painter->setPen(fgColor);
        QFont font = painter->font();
        font.setPointSize(9);
        font.setBold(true);
        painter->setFont(font);
        painter->drawText(rect, Qt::AlignCenter, severity);
        
        painter->restore();
    }
};

// ==================== MalfunctionFilterModel (内联定义，参照ProjectFilterModel) ====================
class MalfunctionFilterModel : public QSortFilterProxyModel {
public:
    MalfunctionFilterModel(QObject *parent = nullptr) : QSortFilterProxyModel(parent) {}
    void setKeyword(const QString &k) { m_keyword = k; invalidateFilter(); }
    void setStatus(const QString &s) { m_status = s; invalidateFilter(); }
    void setPriority(const QString &p) { m_priority = p; invalidateFilter(); }
    void setCategory(const QString &c) { m_category = c; invalidateFilter(); }
    void setDateRange(const QDate &from, const QDate &to) { m_dateFrom = from; m_dateTo = to; invalidateFilter(); }
protected:
    bool filterAcceptsRow(int row, const QModelIndex &parent) const override {
        Q_UNUSED(parent)
        QAbstractItemModel *m = sourceModel();
        if (!m) return true;
        
        // 关键词过滤 (问题ID, 标题, 故障项目, 故障场地, 模块)
        if (!m_keyword.isEmpty()) {
            QString issueId = m->index(row, 1).data().toString();
            QString title = m->index(row, 2).data().toString();
            QString projectName = m->index(row, 3).data().toString();
            QString location = m->index(row, 4).data().toString();
            QString module = m->index(row, 5).data().toString();
            if (!issueId.contains(m_keyword, Qt::CaseInsensitive) && 
                !title.contains(m_keyword, Qt::CaseInsensitive) && 
                !projectName.contains(m_keyword, Qt::CaseInsensitive) && 
                !location.contains(m_keyword, Qt::CaseInsensitive) && 
                !module.contains(m_keyword, Qt::CaseInsensitive)) return false;
        }
        
        // 状态过滤
        if (!m_status.isEmpty() && m_status != QString::fromUtf8("全部状态")) {
            if (m->index(row, 10).data().toString() != m_status) return false;
        }
        
        // 优先级过滤
        if (!m_priority.isEmpty() && m_priority != QString::fromUtf8("全部优先级")) {
            if (m->index(row, 8).data().toString() != m_priority) return false;
        }
        
        // 分类过滤
        if (!m_category.isEmpty() && m_category != QString::fromUtf8("全部分类")) {
            if (m->index(row, 6).data().toString() != m_category) return false;
        }
        
        // 日期范围过滤
        if (m_dateFrom.isValid() && m_dateTo.isValid()) {
            QDate reportDate = QDate::fromString(m->index(row, 13).data().toString(), "yyyy-MM-dd");
            if (reportDate.isValid() && (reportDate < m_dateFrom || reportDate > m_dateTo)) return false;
        }
        
        return true;
    }
    bool lessThan(const QModelIndex &left, const QModelIndex &right) const override {
        int col = sortColumn();
        if (col == 0) {
            int numL = sourceModel()->index(left.row(), 0).data().toInt();
            int numR = sourceModel()->index(right.row(), 0).data().toInt();
            return numL < numR;
        }
        return QSortFilterProxyModel::lessThan(left, right);
    }
private:
    QString m_keyword, m_status, m_priority, m_category;
    QDate m_dateFrom, m_dateTo;
};

// ==================== Frm_Malfunction ====================
Frm_Malfunction::Frm_Malfunction(QWidget *parent)
    : QWidget(parent), flashState(false), m_isDark(false)
{
    ElaTheme *themeInstance = ElaTheme::getInstance();
    m_isDark = themeInstance->isDarkMode();
    g_isDarkMode = m_isDark;
    
    issueModel = new QStandardItemModel(this);
    proxyModel = new MalfunctionFilterModel(this);
    proxyModel->setSourceModel(issueModel);
    
    initForm();
    initDatabase();
    initConnections();
    updateTheme();
    
    connect(themeInstance, &ElaTheme::themeModeChanged, this, [this](ElaThemeType::ThemeMode mode) {
        m_isDark = (mode == ElaThemeType::Dark);
        g_isDarkMode = m_isDark;
        updateTheme();
    });
}

Frm_Malfunction::~Frm_Malfunction()
{
    if (db.isOpen()) db.close();
}

void Frm_Malfunction::setDatabase(QSqlDatabase database)
{
    if (db.isOpen()) db.close();
    db = database;
    loadAllIssues();
}

void Frm_Malfunction::refreshData()
{
    loadAllIssues();
}

void Frm_Malfunction::initDatabase()
{
    QString dbPath = QCoreApplication::applicationDirPath() + "/db/Measurement_ControlManager.db";
    
    m_connName = QString("MalfunctionMgmt_%1").arg(quintptr(this));
    
    if (QSqlDatabase::contains(m_connName)) {
        QSqlDatabase::removeDatabase(m_connName);
    }
    
    db = QSqlDatabase::addDatabase("QSQLITE", m_connName);
    db.setDatabaseName(dbPath);
    
    if (db.open()) {
        qDebug() << "故障管理: 数据库连接成功";
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("数据库"), QString::fromUtf8("数据库连接成功"), 2000, window());
        ensureTableExists();
        loadAllIssues();
    } else {
        qDebug() << "故障管理: 数据库连接失败:" << db.lastError().text();
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("数据库连接失败"), 5000, window());
    }
}

void Frm_Malfunction::ensureTableExists()
{
    if (!db.isOpen()) return;
    
    QSqlQuery query(db);
    
    // 检查表是否存在
    query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='Malfunction_main_table'");
    if (query.next()) {
        qDebug() << "故障管理: Malfunction_main_table 表已存在";
        // 检查是否有新字段，如果没有则添加
        query.exec("PRAGMA table_info(Malfunction_main_table)");
        bool hasProjectName = false, hasLocation = false;
        while (query.next()) {
            QString colName = query.value(1).toString();
            if (colName == "project_name") hasProjectName = true;
            if (colName == "location") hasLocation = true;
        }
        if (!hasProjectName) {
            query.exec("ALTER TABLE Malfunction_main_table ADD COLUMN project_name TEXT");
            qDebug() << "故障管理: 添加 project_name 字段";
        }
        if (!hasLocation) {
            query.exec("ALTER TABLE Malfunction_main_table ADD COLUMN location TEXT");
            qDebug() << "故障管理: 添加 location 字段";
        }
        return;
    }
    
    qDebug() << "故障管理: 正在创建 Malfunction_main_table 表...";
    
    // 创建故障主表 - 表名首字母大写
    QString createSql = R"(
        CREATE TABLE IF NOT EXISTS Malfunction_main_table (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            issue_id TEXT UNIQUE NOT NULL,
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
            category TEXT DEFAULT 'Bug',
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
    
    if (!query.exec(createSql)) {
        qDebug() << "故障管理: 创建表失败:" << query.lastError().text();
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("创建问题表失败"), 3000, window());
        return;
    }
    
    // 创建时间线表 - 表名首字母大写
    QString timelineSql = R"(
        CREATE TABLE IF NOT EXISTS Malfunction_timeline_table (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            issue_id TEXT NOT NULL,
            action_type TEXT NOT NULL,
            content TEXT,
            operator TEXT,
            action_time DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    if (!query.exec(timelineSql)) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("创建时间线表失败"), 3000, window());
    }
    
    // 创建索引
    query.exec("CREATE INDEX IF NOT EXISTS idx_issue_id ON Malfunction_main_table(issue_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_issue_status ON Malfunction_main_table(status)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_issue_priority ON Malfunction_main_table(priority)");
    
    qDebug() << "故障管理: 表创建完成";
    ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("数据库"), QString::fromUtf8("数据表初始化完成"), 2000, window());
}

void Frm_Malfunction::initForm()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    m_contentWidget = new QWidget();
    m_contentWidget->setObjectName("ContentWidget");
    QVBoxLayout *contentLayout = new QVBoxLayout(m_contentWidget);
    contentLayout->setSpacing(16);
    contentLayout->setContentsMargins(24, 20, 24, 20);
    
    contentLayout->addWidget(createHeaderSection());
    contentLayout->addWidget(createStatisticsSection());
    contentLayout->addWidget(createFilterSection());
    contentLayout->addWidget(createTableSection(), 1);  // stretch=1 让表格占满剩余空间
    contentLayout->addWidget(createFooterSection());
    
    scrollArea->setWidget(m_contentWidget);
    mainLayout->addWidget(scrollArea);
    
    // 右键菜单
    contextMenu = new ElaMenu(this);
    contextMenu->addAction(QString::fromUtf8("查看详情"), this, &Frm_Malfunction::onViewIssueDetail);
    contextMenu->addAction(QString::fromUtf8("编辑"), this, &Frm_Malfunction::onEditIssueClicked);
    contextMenu->addSeparator();
    contextMenu->addAction(QString::fromUtf8("更新进度"), this, &Frm_Malfunction::onUpdateProgress);
    contextMenu->addAction(QString::fromUtf8("更新状态"), this, &Frm_Malfunction::onUpdateStatus);
    contextMenu->addAction(QString::fromUtf8("指派给"), this, &Frm_Malfunction::onAssignTo);
    contextMenu->addSeparator();
    contextMenu->addAction(QString::fromUtf8("删除"), this, &Frm_Malfunction::onDeleteIssueClicked);
    
    // 定时器
    refreshTimer = new QTimer(this);
    refreshTimer->setInterval(30000);
    connect(refreshTimer, &QTimer::timeout, this, &Frm_Malfunction::onAutoRefresh);
    refreshTimer->start();
    
    flashTimer = new QTimer(this);
    flashTimer->setInterval(800);
    connect(flashTimer, &QTimer::timeout, this, &Frm_Malfunction::onOverdueFlash);
    flashTimer->start();
}

QWidget* Frm_Malfunction::createHeaderSection()
{
    QWidget *section = new QWidget();
    section->setObjectName("HeaderSection");
    QHBoxLayout *layout = new QHBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 8);
    layout->setSpacing(10);
    
    ElaText *titleLabel = new ElaText(QString::fromUtf8("问题清单"), this);
    titleLabel->setTextPixelSize(22);
    layout->addWidget(titleLabel);
    layout->addStretch();
    
    ElaPushButton *btnAdd = new ElaPushButton(QString::fromUtf8("+ 新增"), this);
    btnAdd->setFixedHeight(32);
    btnAdd->setMinimumWidth(80);
    connect(btnAdd, &ElaPushButton::clicked, this, &Frm_Malfunction::onAddIssueClicked);
    layout->addWidget(btnAdd);
    
    ElaPushButton *btnImport = new ElaPushButton(QString::fromUtf8("导入"), this);
    btnImport->setFixedHeight(32);
    connect(btnImport, &ElaPushButton::clicked, this, &Frm_Malfunction::onImportExcelClicked);
    layout->addWidget(btnImport);
    
    ElaPushButton *btnTemplate = new ElaPushButton(QString::fromUtf8("模板"), this);
    btnTemplate->setFixedHeight(32);
    connect(btnTemplate, &ElaPushButton::clicked, this, &Frm_Malfunction::onDownloadTemplateClicked);
    layout->addWidget(btnTemplate);
    
    ElaPushButton *btnExportExcel = new ElaPushButton(QString::fromUtf8("导出Excel"), this);
    btnExportExcel->setFixedHeight(32);
    connect(btnExportExcel, &ElaPushButton::clicked, this, &Frm_Malfunction::onExportExcelClicked);
    layout->addWidget(btnExportExcel);
    
    ElaPushButton *btnExportPDF = new ElaPushButton(QString::fromUtf8("导出PDF"), this);
    btnExportPDF->setFixedHeight(32);
    connect(btnExportPDF, &ElaPushButton::clicked, this, &Frm_Malfunction::onExportPDFClicked);
    layout->addWidget(btnExportPDF);
    
    ElaPushButton *btnRefresh = new ElaPushButton(QString::fromUtf8("刷新"), this);
    btnRefresh->setFixedHeight(32);
    connect(btnRefresh, &ElaPushButton::clicked, this, &Frm_Malfunction::onRefreshClicked);
    layout->addWidget(btnRefresh);
    
    ElaPushButton *btnStats = new ElaPushButton(QString::fromUtf8("统计报表"), this);
    btnStats->setFixedHeight(32);
    connect(btnStats, &ElaPushButton::clicked, this, &Frm_Malfunction::onShowStatistics);
    layout->addWidget(btnStats);
    
    return section;
}

QWidget* Frm_Malfunction::createStatisticsSection()
{
    QWidget *section = new QWidget();
    section->setObjectName("StatsSection");
    QVBoxLayout *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 8);
    layout->setSpacing(12);
    
    ElaText *subtitle = new ElaText(QString::fromUtf8("问题概览"), this);
    subtitle->setTextPixelSize(16);
    layout->addWidget(subtitle);
    
    QWidget *cardsWidget = new QWidget();
    cardsWidget->setObjectName("CardsWidget");
    QHBoxLayout *cardsLayout = new QHBoxLayout(cardsWidget);
    cardsLayout->setSpacing(16);
    cardsLayout->setContentsMargins(12, 12, 12, 12);
    
    struct CardConfig { QString title; QString sub; QColor color; };
    QList<CardConfig> configs = {
        {QString::fromUtf8("问题总数"), QString::fromUtf8("所有问题"), QColor("#3b82f6")},
        {QString::fromUtf8("待处理"), QString::fromUtf8("等待处理"), QColor("#9ca3af")},
        {QString::fromUtf8("处理中"), QString::fromUtf8("正在处理"), QColor("#3b82f6")},
        {QString::fromUtf8("待验证"), QString::fromUtf8("等待验证"), QColor("#f59e0b")},
        {QString::fromUtf8("已解决"), QString::fromUtf8("完成解决"), QColor("#22c55e")},
        {QString::fromUtf8("严重/致命"), QString::fromUtf8("需关注"), QColor("#ef4444")}
    };
    
    m_statValueLabels.clear();
    m_statCards.clear();
    
    for (int i = 0; i < configs.size(); i++) {
        QFrame *card = new QFrame();
        card->setObjectName("StatCard");
        card->setFixedHeight(100);
        card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        
        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(card);
        shadow->setBlurRadius(16);
        shadow->setOffset(0, 2);
        shadow->setColor(QColor(0, 0, 0, 15));
        card->setGraphicsEffect(shadow);
        
        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(16, 12, 16, 12);
        cardLayout->setSpacing(4);
        
        // 标题
        QLabel *titleLabel = new QLabel(configs[i].title);
        titleLabel->setObjectName("CardTitle");
        cardLayout->addWidget(titleLabel);
        
        // 数值
        QLabel *valueLabel = new QLabel("0");
        valueLabel->setObjectName("CardValue");
        valueLabel->setStyleSheet(QString("font-size: 32px; font-weight: bold; color: %1; background: transparent;").arg(configs[i].color.name()));
        cardLayout->addWidget(valueLabel, 1);
        
        // 副标题
        QLabel *subLabel = new QLabel(configs[i].sub);
        subLabel->setObjectName("CardSubText");
        cardLayout->addWidget(subLabel);
        
        m_statValueLabels.append(valueLabel);
        m_statCards.append(card);
        cardsLayout->addWidget(card);
    }
    
    layout->addWidget(cardsWidget);
    return section;
}

QWidget* Frm_Malfunction::createFilterSection()
{
    QWidget *section = new QWidget();
    section->setObjectName("FilterSection");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(section);
    mainLayout->setContentsMargins(20, 16, 20, 16);
    mainLayout->setSpacing(12);
    
    // 第一行：搜索框 + 状态 + 优先级 + 分类
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->setSpacing(12);
    
    searchEdit = new ElaLineEdit(this);
    searchEdit->setPlaceholderText(QString::fromUtf8("搜索问题ID、标题、模块、故障项目、故障场地..."));
    searchEdit->setFixedHeight(36);
    searchEdit->setMinimumWidth(300);
    row1->addWidget(searchEdit);
    
    QLabel *statusLbl = new QLabel(QString::fromUtf8("状态"));
    row1->addWidget(statusLbl);
    statusFilterCombo = new ElaComboBox(this);
    statusFilterCombo->addItems({QString::fromUtf8("全部状态"), QString::fromUtf8("待处理"), QString::fromUtf8("处理中"), 
                                 QString::fromUtf8("待验证"), QString::fromUtf8("已解决"), QString::fromUtf8("已关闭"), QString::fromUtf8("已拒绝")});
    statusFilterCombo->setFixedWidth(130);
    statusFilterCombo->setFixedHeight(36);
    row1->addWidget(statusFilterCombo);
    
    QLabel *priorityLbl = new QLabel(QString::fromUtf8("优先级"));
    row1->addWidget(priorityLbl);
    priorityFilterCombo = new ElaComboBox(this);
    priorityFilterCombo->addItems({QString::fromUtf8("全部优先级"), QString::fromUtf8("紧急"), QString::fromUtf8("高"), QString::fromUtf8("普通"), QString::fromUtf8("低")});
    priorityFilterCombo->setFixedWidth(140);
    priorityFilterCombo->setFixedHeight(36);
    row1->addWidget(priorityFilterCombo);
    
    QLabel *categoryLbl = new QLabel(QString::fromUtf8("分类"));
    row1->addWidget(categoryLbl);
    categoryFilterCombo = new ElaComboBox(this);
    categoryFilterCombo->addItems({QString::fromUtf8("全部分类"), QString::fromUtf8("Bug"), QString::fromUtf8("需求"), QString::fromUtf8("优化"), QString::fromUtf8("咨询")});
    categoryFilterCombo->setFixedWidth(150);
    categoryFilterCombo->setFixedHeight(36);
    row1->addWidget(categoryFilterCombo);
    
    row1->addStretch();
    mainLayout->addLayout(row1);
    
    // 第二行：日期范围 + 搜索/重置按钮
    QHBoxLayout *row2 = new QHBoxLayout();
    row2->setSpacing(12);
    
    QLabel *dateLbl = new QLabel(QString::fromUtf8("日期范围"));
    row2->addWidget(dateLbl);
    
    dateFromEdit = new ElaCalendarPicker(this);
    dateFromEdit->setSelectedDate(QDate::currentDate().addMonths(-6));
    dateFromEdit->setFixedHeight(36);
    dateFromEdit->setFixedWidth(150);
    row2->addWidget(dateFromEdit);
    
    QLabel *toLbl = new QLabel(QString::fromUtf8("至"));
    row2->addWidget(toLbl);
    
    dateToEdit = new ElaCalendarPicker(this);
    dateToEdit->setSelectedDate(QDate::currentDate().addMonths(6));
    dateToEdit->setFixedHeight(36);
    dateToEdit->setFixedWidth(150);
    row2->addWidget(dateToEdit);
    
    row2->addStretch();
    
    ElaPushButton *btnSearch = new ElaPushButton(QString::fromUtf8("搜索"), this);
    btnSearch->setFixedSize(80, 36);
    connect(btnSearch, &ElaPushButton::clicked, this, &Frm_Malfunction::onSearchClicked);
    row2->addWidget(btnSearch);
    
    ElaPushButton *btnReset = new ElaPushButton(QString::fromUtf8("重置"), this);
    btnReset->setFixedSize(80, 36);
    connect(btnReset, &ElaPushButton::clicked, this, &Frm_Malfunction::onResetClicked);
    row2->addWidget(btnReset);
    
    mainLayout->addLayout(row2);
    return section;
}

QWidget* Frm_Malfunction::createTableSection()
{
    QWidget *section = new QWidget();
    section->setObjectName("TableSection");
    section->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    section->setMinimumHeight(300);
    
    QVBoxLayout *layout = new QVBoxLayout(section);
    layout->setContentsMargins(12, 12, 12, 12);
    
    issueTableView = new ElaTableView(this);
    issueTableView->setModel(proxyModel);
    issueTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    issueTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    issueTableView->setAlternatingRowColors(true);
    issueTableView->setSortingEnabled(true);
    issueTableView->horizontalHeader()->setStretchLastSection(true);
    issueTableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    issueTableView->verticalHeader()->setDefaultSectionSize(44);
    issueTableView->verticalHeader()->setVisible(false);
    issueTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    issueTableView->setContextMenuPolicy(Qt::CustomContextMenu);
    issueTableView->setShowGrid(false);
    
    // 设置表头
    issueModel->setHorizontalHeaderLabels({
        QString::fromUtf8("序号"),      // 0
        QString::fromUtf8("问题ID"),     // 1
        QString::fromUtf8("标题"),       // 2
        QString::fromUtf8("故障项目"),    // 3
        QString::fromUtf8("故障场地"),    // 4
        QString::fromUtf8("模块"),       // 5
        QString::fromUtf8("分类"),       // 6
        QString::fromUtf8("严重程度"),    // 7
        QString::fromUtf8("优先级"),     // 8
        QString::fromUtf8("进度"),       // 9
        QString::fromUtf8("状态"),       // 10
        QString::fromUtf8("报告人"),     // 11
        QString::fromUtf8("责任人"),     // 12
        QString::fromUtf8("报告日期"),    // 13
        QString::fromUtf8("预期日期"),    // 14
        QString::fromUtf8("解决日期"),    // 15
        QString::fromUtf8("解决方案")     // 16
    });
    
    // 列宽
    int widths[] = {50, 120, 180, 120, 100, 90, 70, 75, 75, 80, 85, 70, 70, 90, 90, 90, 120};
    for (int i = 0; i < 17; i++) issueTableView->setColumnWidth(i, widths[i]);
    
    // 设置代理 - 特殊列使用特殊代理
    issueTableView->setItemDelegateForColumn(7, new IssueSeverityDelegate(this));
    issueTableView->setItemDelegateForColumn(8, new IssuePriorityDelegate(this));
    issueTableView->setItemDelegateForColumn(9, new IssueProgressDelegate(this));
    issueTableView->setItemDelegateForColumn(10, new IssueStatusDelegate(this));
    
    // 其他列使用通用代理（显示严重/致命行的淡红背景）
    CriticalRowDelegate *criticalDelegate = new CriticalRowDelegate(this);
    for (int col : {0, 1, 2, 3, 4, 5, 6, 11, 12, 13, 14, 15, 16}) {
        issueTableView->setItemDelegateForColumn(col, criticalDelegate);
    }
    
    layout->addWidget(issueTableView);
    
    connect(issueTableView, &QTableView::customContextMenuRequested, this, &Frm_Malfunction::onTableRightClicked);
    connect(issueTableView, &QTableView::doubleClicked, this, &Frm_Malfunction::onTableDoubleClicked);
    
    return section;
}

QWidget* Frm_Malfunction::createFooterSection()
{
    QWidget *footerSection = new QWidget();
    footerSection->setObjectName("FooterSection");
    QHBoxLayout *footerLayout = new QHBoxLayout(footerSection);
    footerLayout->setContentsMargins(0, 8, 0, 0);
    
    countLabel = new QLabel(QString::fromUtf8("共 0 条记录"), footerSection);
    footerLayout->addWidget(countLabel);
    
    footerLayout->addStretch();
    
    lastUpdateLabel = new QLabel(QString::fromUtf8("最后更新: --:--:--"), footerSection);
    footerLayout->addWidget(lastUpdateLabel);
    
    return footerSection;
}

void Frm_Malfunction::initConnections()
{
    // 搜索框实时过滤 - 使用ElaLineEdit的textChanged信号
    connect(searchEdit, &ElaLineEdit::textChanged, this, [this](const QString &t) {
        proxyModel->setKeyword(t);
        countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
    });
    
    // 下拉框实时过滤 - 使用currentTextChanged信号
    connect(statusFilterCombo, QOverload<const QString&>::of(&QComboBox::currentTextChanged), this, [this](const QString &t) {
        proxyModel->setStatus(t);
        countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
    });
    
    connect(priorityFilterCombo, QOverload<const QString&>::of(&QComboBox::currentTextChanged), this, [this](const QString &t) {
        proxyModel->setPriority(t);
        countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
    });
    
    connect(categoryFilterCombo, QOverload<const QString&>::of(&QComboBox::currentTextChanged), this, [this](const QString &t) {
        proxyModel->setCategory(t);
        countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
    });
    
    // 定时刷新
    refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &Frm_Malfunction::onAutoRefresh);
    
    flashTimer = new QTimer(this);
    connect(flashTimer, &QTimer::timeout, this, &Frm_Malfunction::onOverdueFlash);
    flashTimer->start(700);
}

void Frm_Malfunction::updateTheme()
{
    ElaTheme *themeInstance = ElaTheme::getInstance();
    m_isDark = themeInstance->isDarkMode();
    g_isDarkMode = m_isDark;
    
    QString bgColor = m_isDark ? "#1a1a1a" : "#fdf8e8";
    QString textColor = m_isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = m_isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = m_isDark ? "#404040" : "#e5e7eb";
    QString hoverColor = m_isDark ? "#3d3d3d" : "#f3f4f6";
    QString selectColor = m_isDark ? "#1e40af" : "#3b82f6";
    QString headerBg = m_isDark ? "#363636" : "#f8fafc";
    QString alternateBg = m_isDark ? "#262626" : "#f5f5f5";
    QString tableBg = m_isDark ? "#2d2d2d" : "#ffffff";
    
    // 主内容区背景
    if (m_contentWidget) {
        m_contentWidget->setStyleSheet(QString("QWidget#ContentWidget { background: %1; }").arg(bgColor));
    }
    
    // Header区域 - 透明背景
    QWidget *headerSection = findChild<QWidget*>("HeaderSection");
    if (headerSection) {
        headerSection->setStyleSheet("QWidget#HeaderSection { background: transparent; }");
    }
    
    // 统计区域 - 透明背景
    QWidget *statsSection = findChild<QWidget*>("StatsSection");
    if (statsSection) {
        statsSection->setStyleSheet("QWidget#StatsSection { background: transparent; }");
    }
    
    // 卡片容器 - 白色/暗色背景
    QWidget *cardsWidget = findChild<QWidget*>("CardsWidget");
    if (cardsWidget) {
        cardsWidget->setStyleSheet(QString("QWidget#CardsWidget { background: %1; border-radius: 12px; }").arg(tableBg));
    }
    
    // 统计卡片样式
    for (QFrame *card : m_statCards) {
        card->setStyleSheet("QFrame#StatCard { background: transparent; border-radius: 12px; border: none; }");
        QLabel *title = card->findChild<QLabel*>("CardTitle");
        if (title) title->setStyleSheet(QString("font-size: 13px; color: %1; background: transparent; border: none;").arg(subTextColor));
        QLabel *sub = card->findChild<QLabel*>("CardSubText");
        if (sub) sub->setStyleSheet(QString("font-size: 12px; color: %1; background: transparent; border: none;").arg(subTextColor));
    }
    
    // 更新统计卡片数值颜色（保持原有颜色，只添加透明背景）
    for (QLabel *label : m_statValueLabels) {
        if (label) {
            QString currentStyle = label->styleSheet();
            if (!currentStyle.contains("background")) {
                label->setStyleSheet(currentStyle + " background: transparent; border: none;");
            }
        }
    }
    
    // 筛选区域样式
    QWidget *filterSection = findChild<QWidget*>("FilterSection");
    if (filterSection) {
        filterSection->setStyleSheet(QString(
            "QWidget#FilterSection { background: %1; border-radius: 12px; }"
            "QLabel { color: %2; background: transparent; border: none; font-size: 13px; }"
        ).arg(tableBg).arg(textColor));
    }
    
    // 表格区域样式
    QWidget *tableSection = findChild<QWidget*>("TableSection");
    if (tableSection) {
        tableSection->setStyleSheet(QString("QWidget#TableSection { background: %1; border-radius: 12px; }").arg(tableBg));
    }
    
    // 表格完整样式
    if (issueTableView) {
        issueTableView->setStyleSheet(QString(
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
        ).arg(tableBg).arg(textColor).arg(hoverColor).arg(selectColor).arg(alternateBg).arg(headerBg).arg(borderColor).arg(m_isDark ? "#555555" : "#c0c0c0"));
        
        issueTableView->setAlternatingRowColors(true);
        
        // 强制刷新表格和代理
        issueTableView->viewport()->update();
        issueTableView->horizontalHeader()->viewport()->update();
        
        // 触发模型数据变化信号以刷新所有代理
        if (issueModel->rowCount() > 0 && issueModel->columnCount() > 0) {
            emit issueModel->dataChanged(
                issueModel->index(0, 0),
                issueModel->index(issueModel->rowCount() - 1, issueModel->columnCount() - 1)
            );
        }
    }
    
    // Footer区域样式
    QWidget *footerSection = findChild<QWidget*>("FooterSection");
    if (footerSection) {
        footerSection->setStyleSheet("QWidget#FooterSection { background: transparent; }");
    }
    
    // 底部标签
    if (countLabel) countLabel->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent; border: none;").arg(subTextColor));
    if (lastUpdateLabel) lastUpdateLabel->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent; border: none;").arg(subTextColor));
    
    // 更新所有ElaText文字颜色
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
    
    // 更新所有普通QLabel
    QList<QLabel*> labels = findChildren<QLabel*>();
    for (QLabel *label : labels) {
        QString objName = label->objectName();
        // 跳过已经设置过样式的特殊标签
        if (objName != "CardTitle" && objName != "CardSubText" && objName != "CardValue" &&
            !m_statValueLabels.contains(label)) {
            label->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
        }
    }
}

// ==================== 数据加载 ====================
void Frm_Malfunction::loadAllIssues()
{
    issueModel->removeRows(0, issueModel->rowCount());
    if (!db.isOpen()) {
        qDebug() << "loadAllIssues: 数据库未连接";
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("数据库未连接，无法加载数据"), 3000, window());
        return;
    }
    
    QSqlQuery query(db);
    QString sql = "SELECT id, issue_id, title, project_name, location, module, category, severity, priority, progress, status, "
                  "reporter, assignee, report_date, due_date, resolved_date, solution FROM Malfunction_main_table "
                  "WHERE is_deleted = 0 ORDER BY id DESC";
    
    if (!query.exec(sql)) {
        qDebug() << "loadAllIssues SQL错误:" << query.lastError().text();
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("查询错误"), QString::fromUtf8("加载问题数据失败"), 3000, window());
        return;
    }
    
    int rowNum = 0;
    while (query.next()) {
        MalfunctionInfo info;
        info.id = query.value(0).toInt();
        info.issueId = query.value(1).toString();
        info.title = query.value(2).toString();
        info.projectName = query.value(3).toString();
        info.location = query.value(4).toString();
        info.module = query.value(5).toString();
        info.category = query.value(6).toString();
        info.severity = query.value(7).toString();
        info.priority = query.value(8).toString();
        info.progress = query.value(9).toInt();
        info.status = query.value(10).toString();
        info.reporter = query.value(11).toString();
        info.assignee = query.value(12).toString();
        info.reportDate = query.value(13).toDate().toString("yyyy-MM-dd");
        info.dueDate = query.value(14).toDate().toString("yyyy-MM-dd");
        info.resolvedDate = query.value(15).toDate().toString("yyyy-MM-dd");
        info.solution = query.value(16).toString();
        addIssueToModel(info, ++rowNum);
    }
    
    updateStatistics();
    countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(issueModel->rowCount()));
    lastUpdateLabel->setText(QString::fromUtf8("最后更新: %1").arg(QTime::currentTime().toString("HH:mm:ss")));
    
    proxyModel->sort(0, Qt::AscendingOrder);
}

void Frm_Malfunction::addIssueToModel(const MalfunctionInfo &info, int rowNum)
{
    QList<QStandardItem*> row;
    
    QStandardItem *numItem = new QStandardItem(QString::number(rowNum));
    numItem->setData(info.id, Qt::UserRole + 1);
    numItem->setTextAlignment(Qt::AlignCenter);
    row.append(numItem);
    
    row.append(new QStandardItem(info.issueId));
    row.append(new QStandardItem(info.title));
    row.append(new QStandardItem(info.projectName));
    row.append(new QStandardItem(info.location));
    row.append(new QStandardItem(info.module));
    row.append(new QStandardItem(info.category));
    row.append(new QStandardItem(info.severity));
    row.append(new QStandardItem(info.priority));
    
    QStandardItem *progressItem = new QStandardItem(QString("%1%").arg(info.progress));
    progressItem->setData(info.progress, Qt::UserRole);
    progressItem->setTextAlignment(Qt::AlignCenter);
    row.append(progressItem);
    
    row.append(new QStandardItem(info.status));
    row.append(new QStandardItem(info.reporter));
    row.append(new QStandardItem(info.assignee));
    row.append(new QStandardItem(info.reportDate));
    row.append(new QStandardItem(info.dueDate));
    row.append(new QStandardItem(info.resolvedDate));
    row.append(new QStandardItem(info.solution));
    
    for (auto item : row) {
        item->setEditable(false);
    }
    
    issueModel->appendRow(row);
}

void Frm_Malfunction::updateStatistics()
{
    if (!db.isOpen()) return;
    
    QMap<QString, int> sc;
    int total = 0;
    
    QSqlQuery query(db);
    query.exec("SELECT status, COUNT(*) FROM Malfunction_main_table WHERE is_deleted = 0 GROUP BY status");
    while (query.next()) {
        sc[query.value(0).toString()] = query.value(1).toInt();
        total += query.value(1).toInt();
    }
    
    // 计算严重/致命数量
    int criticalCount = 0;
    query.exec("SELECT COUNT(*) FROM Malfunction_main_table WHERE is_deleted = 0 "
               "AND severity IN ('严重', '致命')");
    if (query.next()) {
        criticalCount = query.value(0).toInt();
    }
    
    if (m_statValueLabels.size() >= 6) {
        m_statValueLabels[0]->setText(QString::number(total));
        m_statValueLabels[1]->setText(QString::number(sc.value(QString::fromUtf8("待处理"), 0)));
        m_statValueLabels[2]->setText(QString::number(sc.value(QString::fromUtf8("处理中"), 0)));
        m_statValueLabels[3]->setText(QString::number(sc.value(QString::fromUtf8("待验证"), 0)));
        m_statValueLabels[4]->setText(QString::number(sc.value(QString::fromUtf8("已解决"), 0)));
        m_statValueLabels[5]->setText(QString::number(criticalCount));
    }
}

int Frm_Malfunction::calculateDaysOverdue(const QString &dueDate)
{
    if (dueDate.isEmpty()) return 0;
    QDate due = QDate::fromString(dueDate, "yyyy-MM-dd");
    if (!due.isValid()) return 0;
    return QDate::currentDate().daysTo(due);
}

// ==================== 搜索筛选 ====================
void Frm_Malfunction::onSearchClicked()
{
    proxyModel->setKeyword(searchEdit->text());
    proxyModel->setStatus(statusFilterCombo->currentText());
    proxyModel->setPriority(priorityFilterCombo->currentText());
    proxyModel->setCategory(categoryFilterCombo->currentText());
    proxyModel->setDateRange(dateFromEdit->selectedDate(), dateToEdit->selectedDate());
    countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
}

void Frm_Malfunction::onResetClicked()
{
    searchEdit->clear();
    statusFilterCombo->setCurrentIndex(0);
    priorityFilterCombo->setCurrentIndex(0);
    categoryFilterCombo->setCurrentIndex(0);
    dateFromEdit->setSelectedDate(QDate::currentDate().addMonths(-6));
    dateToEdit->setSelectedDate(QDate::currentDate().addMonths(6));
    
    proxyModel->setKeyword("");
    proxyModel->setStatus("");
    proxyModel->setPriority("");
    proxyModel->setCategory("");
    proxyModel->setDateRange(QDate(), QDate());
    countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
}

// ==================== CRUD操作 ====================
void Frm_Malfunction::onAddIssueClicked()
{
    MalfunctionEditDialog dialog(MalfunctionEditDialog::AddMode, this);
    dialog.setDatabase(db);
    
    if (dialog.exec() == QDialog::Accepted) {
        MalfunctionInfo p = dialog.getIssueData();
        p.issueId = generateIssueId();
        if (insertIssue(p)) {
            loadAllIssues();
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("问题添加成功"), 2000, window());
        } else {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("问题添加失败"), 3000, window());
        }
    }
}

void Frm_Malfunction::onEditIssueClicked()
{
    QModelIndex idx = issueTableView->currentIndex();
    if (!idx.isValid()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("提示"), QString::fromUtf8("请先选择问题"), 2000, window());
        return;
    }
    
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = issueModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    MalfunctionInfo info = getIssueFromDatabase(dbId);
    
    MalfunctionEditDialog dialog(MalfunctionEditDialog::EditMode, this);
    dialog.setDatabase(db);
    dialog.setIssueData(info);
    
    if (dialog.exec() == QDialog::Accepted) {
        MalfunctionInfo up = dialog.getIssueData();
        up.id = dbId;
        up.issueId = info.issueId;
        if (updateIssue(up)) {
            loadAllIssues();
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("问题更新成功"), 2000, window());
        } else {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("问题更新失败"), 3000, window());
        }
    }
}

void Frm_Malfunction::onDeleteIssueClicked()
{
    QModelIndex idx = issueTableView->currentIndex();
    if (!idx.isValid()) {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("提示"), QString::fromUtf8("请先选择问题"), 2000, window());
        return;
    }
    
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = issueModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    QString title = issueModel->item(srcIdx.row(), 2)->text();
    
    if (QMessageBox::question(this, QString::fromUtf8("确认删除"), 
        QString::fromUtf8("确定要删除问题 \"%1\" 吗？").arg(title)) == QMessageBox::Yes) {
        if (deleteIssue(dbId)) {
            loadAllIssues();
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("问题已删除"), 2000, window());
        }
    }
}

void Frm_Malfunction::onRefreshClicked()
{
    loadAllIssues();
    ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("数据已刷新"), 1500, window());
}

// ==================== 表格操作 ====================
void Frm_Malfunction::onTableDoubleClicked(const QModelIndex &index)
{
    Q_UNUSED(index)
    onEditIssueClicked();
}

void Frm_Malfunction::onTableRightClicked(const QPoint &pos)
{
    QModelIndex idx = issueTableView->indexAt(pos);
    if (idx.isValid()) {
        contextMenu->exec(issueTableView->viewport()->mapToGlobal(pos));
    }
}

void Frm_Malfunction::onViewIssueDetail()
{
    QModelIndex idx = issueTableView->currentIndex();
    if (!idx.isValid()) return;
    
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = issueModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    MalfunctionInfo info = getIssueFromDatabase(dbId);
    
    QString html = QString::fromUtf8(
        "<h2>问题详情</h2>"
        "<p><b>问题ID:</b> %1</p>"
        "<p><b>标题:</b> %2</p>"
        "<p><b>状态:</b> %3 | <b>优先级:</b> %4 | <b>严重程度:</b> %5</p>"
        "<p><b>进度:</b> %6%</p>"
        "<hr>"
        "<p><b>报告人:</b> %7 | <b>责任人:</b> %8</p>"
        "<p><b>报告日期:</b> %9 | <b>预期解决:</b> %10</p>"
        "<hr>"
        "<p><b>描述:</b><br>%11</p>"
        "<p><b>解决方案:</b><br>%12</p>"
    ).arg(info.issueId).arg(info.title).arg(info.status).arg(info.priority).arg(info.severity)
     .arg(info.progress).arg(info.reporter).arg(info.assignee)
     .arg(info.reportDate).arg(info.dueDate)
     .arg(info.description.isEmpty() ? QString::fromUtf8("无") : info.description)
     .arg(info.solution.isEmpty() ? QString::fromUtf8("无") : info.solution);
    
    QMessageBox::information(this, QString::fromUtf8("问题详情"), html);
}

void Frm_Malfunction::onUpdateProgress()
{
    QModelIndex idx = issueTableView->currentIndex();
    if (!idx.isValid()) return;
    
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = issueModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    int cur = issueModel->item(srcIdx.row(), 7)->data(Qt::UserRole).toInt();
    
    bool ok;
    int newP = QInputDialog::getInt(this, QString::fromUtf8("更新进度"), QString::fromUtf8("输入进度 (0-100):"), cur, 0, 100, 5, &ok);
    if (ok) {
        QSqlQuery q(db);
        q.prepare("UPDATE Malfunction_main_table SET progress = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
        q.addBindValue(newP);
        q.addBindValue(dbId);
        if (q.exec()) {
            loadAllIssues();
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("进度已更新"), 2000, window());
        } else {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("进度更新失败"), 3000, window());
        }
    }
}

void Frm_Malfunction::onUpdateStatus()
{
    QModelIndex idx = issueTableView->currentIndex();
    if (!idx.isValid()) return;
    
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = issueModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    
    QStringList sl = {QString::fromUtf8("待处理"), QString::fromUtf8("处理中"), QString::fromUtf8("待验证"), 
                      QString::fromUtf8("已解决"), QString::fromUtf8("已关闭"), QString::fromUtf8("已拒绝")};
    bool ok;
    QString newS = QInputDialog::getItem(this, QString::fromUtf8("更新状态"), QString::fromUtf8("选择状态:"), sl, 0, false, &ok);
    if (ok && !newS.isEmpty()) {
        QSqlQuery q(db);
        q.prepare("UPDATE Malfunction_main_table SET status = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
        q.addBindValue(newS);
        q.addBindValue(dbId);
        if (q.exec()) {
            loadAllIssues();
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("状态已更新"), 2000, window());
        } else {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("状态更新失败"), 3000, window());
        }
    }
}

void Frm_Malfunction::onAssignTo()
{
    QModelIndex idx = issueTableView->currentIndex();
    if (!idx.isValid()) return;
    
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = issueModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    QString cur = issueModel->item(srcIdx.row(), 10)->text();
    
    bool ok;
    QString newA = QInputDialog::getText(this, QString::fromUtf8("指派给"), QString::fromUtf8("输入责任人:"), QLineEdit::Normal, cur, &ok);
    if (ok && !newA.isEmpty()) {
        QSqlQuery q(db);
        q.prepare("UPDATE Malfunction_main_table SET assignee = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
        q.addBindValue(newA);
        q.addBindValue(dbId);
        if (q.exec()) {
            loadAllIssues();
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("已指派给 %1").arg(newA), 2000, window());
        }
    }
}

void Frm_Malfunction::onAutoRefresh()
{
    loadAllIssues();
}

void Frm_Malfunction::onOverdueFlash()
{
    flashState = !flashState;
    // 可以在这里添加逾期问题行的闪烁效果
}

// ==================== 数据库操作 ====================
bool Frm_Malfunction::insertIssue(const MalfunctionInfo &issue)
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO Malfunction_main_table (
            issue_id, title, description, project_name, location, priority, severity, status,
            reporter, assignee, report_date, due_date, resolved_date,
            category, module, source_type, source_id, solution,
            impact_assessment, related_docs, progress, labels, remarks,
            is_deleted, create_time, update_time
        ) VALUES (
            ?, ?, ?, ?, ?, ?, ?, ?,
            ?, ?, ?, ?, ?,
            ?, ?, ?, ?, ?,
            ?, ?, ?, ?, ?,
            0, datetime('now'), datetime('now')
        )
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
    
    return query.exec();
}

bool Frm_Malfunction::updateIssue(const MalfunctionInfo &issue)
{
    if (!db.isOpen()) return false;
    
    QSqlQuery query(db);
    query.prepare(R"(
        UPDATE Malfunction_main_table SET
            title = ?, description = ?, project_name = ?, location = ?, priority = ?, severity = ?, status = ?,
            assignee = ?, due_date = ?, resolved_date = ?,
            category = ?, module = ?, solution = ?,
            impact_assessment = ?, related_docs = ?, progress = ?,
            labels = ?, remarks = ?, update_time = datetime('now')
        WHERE id = ?
    )");
    
    query.addBindValue(issue.title);
    query.addBindValue(issue.description);
    query.addBindValue(issue.projectName);
    query.addBindValue(issue.location);
    query.addBindValue(issue.priority);
    query.addBindValue(issue.severity);
    query.addBindValue(issue.status);
    query.addBindValue(issue.assignee);
    query.addBindValue(issue.dueDate);
    query.addBindValue(issue.resolvedDate);
    query.addBindValue(issue.category);
    query.addBindValue(issue.module);
    query.addBindValue(issue.solution);
    query.addBindValue(issue.impactAssessment);
    query.addBindValue(issue.relatedDocs);
    query.addBindValue(issue.progress);
    query.addBindValue(issue.labels);
    query.addBindValue(issue.remarks);
    query.addBindValue(issue.id);
    
    return query.exec();
}

bool Frm_Malfunction::deleteIssue(int id)
{
    if (!db.isOpen() || id <= 0) return false;
    
    QSqlQuery query(db);
    query.prepare("UPDATE Malfunction_main_table SET is_deleted = 1, update_time = datetime('now') WHERE id = ?");
    query.addBindValue(id);
    return query.exec();
}

QString Frm_Malfunction::generateIssueId()
{
    QString prefix = "ISSUE";
    QString year = QDate::currentDate().toString("yyyy");
    int maxNum = 0;
    
    if (db.isOpen()) {
        QSqlQuery q(db);
        q.exec(QString("SELECT MAX(CAST(SUBSTR(issue_id, -4) AS INTEGER)) FROM Malfunction_main_table WHERE issue_id LIKE '%1-%2-%'").arg(prefix).arg(year));
        if (q.next()) maxNum = q.value(0).toInt();
    }
    
    return QString("%1-%2-%3").arg(prefix).arg(year).arg(maxNum + 1, 4, 10, QChar('0'));
}

MalfunctionInfo Frm_Malfunction::getIssueFromDatabase(int id)
{
    MalfunctionInfo issue;
    if (!db.isOpen() || id <= 0) return issue;
    
    QSqlQuery q(db);
    q.prepare("SELECT * FROM Malfunction_main_table WHERE id = ?");
    q.addBindValue(id);
    
    if (q.exec() && q.next()) {
        issue.id = q.value("id").toInt();
        issue.issueId = q.value("issue_id").toString();
        issue.title = q.value("title").toString();
        issue.description = q.value("description").toString();
        issue.projectName = q.value("project_name").toString();
        issue.location = q.value("location").toString();
        issue.priority = q.value("priority").toString();
        issue.severity = q.value("severity").toString();
        issue.status = q.value("status").toString();
        issue.reporter = q.value("reporter").toString();
        issue.assignee = q.value("assignee").toString();
        issue.reportDate = q.value("report_date").toDate().toString("yyyy-MM-dd");
        issue.dueDate = q.value("due_date").toDate().toString("yyyy-MM-dd");
        issue.resolvedDate = q.value("resolved_date").toDate().toString("yyyy-MM-dd");
        issue.category = q.value("category").toString();
        issue.module = q.value("module").toString();
        issue.sourceType = q.value("source_type").toString();
        issue.sourceId = q.value("source_id").toString();
        issue.solution = q.value("solution").toString();
        issue.impactAssessment = q.value("impact_assessment").toString();
        issue.relatedDocs = q.value("related_docs").toString();
        issue.progress = q.value("progress").toInt();
        issue.labels = q.value("labels").toString();
        issue.remarks = q.value("remarks").toString();
    }
    
    return issue;
}

// ==================== 导出Excel ====================
void Frm_Malfunction::onExportExcelClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, QString::fromUtf8("导出Excel"), 
        QDir::homePath() + QString::fromUtf8("/问题清单_%1.xlsx").arg(QDate::currentDate().toString("yyyyMMdd")),
        "Excel Files (*.xlsx)");
    if (fileName.isEmpty()) return;
    
    if (exportToExcel(fileName)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("导出Excel成功"), 2000, window());
        QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(fileName).absolutePath()));
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("导出Excel失败"), 3000, window());
    }
}

bool Frm_Malfunction::exportToExcel(const QString &fileName)
{
    QXlsx::Document xlsx;
    
    // 标题格式
    QXlsx::Format titleFormat;
    titleFormat.setFontBold(true);
    titleFormat.setFontSize(18);
    titleFormat.setFontColor(QColor("#1e40af"));
    titleFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    
    // 表头格式
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFontSize(11);
    headerFormat.setPatternBackgroundColor(QColor("#ef4444"));
    headerFormat.setFontColor(Qt::white);
    headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    headerFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
    headerFormat.setBorderStyle(QXlsx::Format::BorderThin);
    
    // 数据格式
    QXlsx::Format dataFormat;
    dataFormat.setFontSize(10);
    dataFormat.setVerticalAlignment(QXlsx::Format::AlignVCenter);
    dataFormat.setBorderStyle(QXlsx::Format::BorderThin);
    
    QXlsx::Format centerFormat = dataFormat;
    centerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    
    // 标题
    xlsx.mergeCells("A1:Q1");
    xlsx.write("A1", QString::fromUtf8("问题清单报表"), titleFormat);
    xlsx.setRowHeight(1, 30);
    
    // 生成时间
    QXlsx::Format timeFormat;
    timeFormat.setFontSize(10);
    timeFormat.setFontColor(QColor("#6b7280"));
    timeFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    xlsx.mergeCells("A2:Q2");
    xlsx.write("A2", QString::fromUtf8("生成时间: %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")), timeFormat);
    
    // 表头 - 新增故障项目、故障场地、解决方案
    QStringList headers = {QString::fromUtf8("序号"), QString::fromUtf8("问题ID"), QString::fromUtf8("标题"), 
        QString::fromUtf8("故障项目"), QString::fromUtf8("故障场地"), QString::fromUtf8("模块"), 
        QString::fromUtf8("分类"), QString::fromUtf8("严重程度"), QString::fromUtf8("优先级"), QString::fromUtf8("进度(%)"),
        QString::fromUtf8("状态"), QString::fromUtf8("报告人"), QString::fromUtf8("责任人"),
        QString::fromUtf8("报告日期"), QString::fromUtf8("预期日期"), QString::fromUtf8("解决日期"), QString::fromUtf8("解决方案")};
    
    for (int c = 0; c < headers.size(); ++c) {
        xlsx.write(4, c + 1, headers[c], headerFormat);
    }
    xlsx.setRowHeight(4, 28);
    
    // 列宽
    xlsx.setColumnWidth(1, 6);   // 序号
    xlsx.setColumnWidth(2, 18);  // 问题ID
    xlsx.setColumnWidth(3, 25);  // 标题
    xlsx.setColumnWidth(4, 15);  // 故障项目
    xlsx.setColumnWidth(5, 12);  // 故障场地
    xlsx.setColumnWidth(6, 12);  // 模块
    xlsx.setColumnWidth(7, 10);  // 分类
    xlsx.setColumnWidth(8, 10);  // 严重程度
    xlsx.setColumnWidth(9, 10);  // 优先级
    xlsx.setColumnWidth(10, 10); // 进度
    xlsx.setColumnWidth(11, 10); // 状态
    xlsx.setColumnWidth(12, 10); // 报告人
    xlsx.setColumnWidth(13, 10); // 责任人
    xlsx.setColumnWidth(14, 12); // 报告日期
    xlsx.setColumnWidth(15, 12); // 预期日期
    xlsx.setColumnWidth(16, 12); // 解决日期
    xlsx.setColumnWidth(17, 25); // 解决方案
    
    // 数据
    for (int i = 0; i < proxyModel->rowCount(); ++i) {
        int r = proxyModel->mapToSource(proxyModel->index(i, 0)).row();
        int row = i + 5;
        
        xlsx.write(row, 1, i + 1, centerFormat);
        xlsx.write(row, 2, issueModel->item(r, 1)->text(), dataFormat);   // 问题ID
        xlsx.write(row, 3, issueModel->item(r, 2)->text(), dataFormat);   // 标题
        xlsx.write(row, 4, issueModel->item(r, 3)->text(), dataFormat);   // 故障项目
        xlsx.write(row, 5, issueModel->item(r, 4)->text(), dataFormat);   // 故障场地
        xlsx.write(row, 6, issueModel->item(r, 5)->text(), dataFormat);   // 模块
        xlsx.write(row, 7, issueModel->item(r, 6)->text(), centerFormat); // 分类
        xlsx.write(row, 8, issueModel->item(r, 7)->text(), centerFormat); // 严重程度
        xlsx.write(row, 9, issueModel->item(r, 8)->text(), centerFormat); // 优先级
        xlsx.write(row, 10, issueModel->item(r, 9)->data(Qt::UserRole).toInt(), centerFormat); // 进度
        xlsx.write(row, 11, issueModel->item(r, 10)->text(), centerFormat); // 状态
        xlsx.write(row, 12, issueModel->item(r, 11)->text(), dataFormat);   // 报告人
        xlsx.write(row, 13, issueModel->item(r, 12)->text(), dataFormat);   // 责任人
        xlsx.write(row, 14, issueModel->item(r, 13)->text(), centerFormat); // 报告日期
        xlsx.write(row, 15, issueModel->item(r, 14)->text(), centerFormat); // 预期日期
        xlsx.write(row, 16, issueModel->item(r, 15)->text(), centerFormat); // 解决日期
        xlsx.write(row, 17, issueModel->item(r, 16)->text(), dataFormat);   // 解决方案
    }
    
    return xlsx.saveAs(fileName);
}

// ==================== 导出PDF ====================
void Frm_Malfunction::onExportPDFClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, QString::fromUtf8("导出PDF"), 
        QDir::homePath() + QString::fromUtf8("/问题清单_%1.pdf").arg(QDate::currentDate().toString("yyyyMMdd")),
        "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;
    
    if (exportToPDF(fileName)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("导出PDF成功"), 2000, window());
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("导出PDF失败"), 3000, window());
    }
}

bool Frm_Malfunction::exportToPDF(const QString &fileName)
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);
    
    QString html = "<html><head><style>"
        "body { font-family: Microsoft YaHei, sans-serif; }"
        "h1 { color: #ef4444; text-align: center; margin-bottom: 10px; }"
        "table { border-collapse: collapse; width: 100%; font-size: 8pt; }"
        "th { background: #ef4444; color: white; padding: 6px; text-align: left; }"
        "td { padding: 5px 6px; border: 1px solid #e5e7eb; }"
        "tr:nth-child(even) { background: #f9fafb; }"
        ".info { color: #6b7280; text-align: center; margin-bottom: 15px; }"
        "</style></head><body>";
    
    html += QString::fromUtf8("<h1>问题清单报表</h1>");
    html += QString::fromUtf8("<p class='info'>生成时间: %1 | 共 %2 条记录</p>")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm")).arg(proxyModel->rowCount());
    
    html += QString::fromUtf8("<table><tr><th>序号</th><th>问题ID</th><th>标题</th><th>故障项目</th><th>故障场地</th><th>严重程度</th><th>优先级</th><th>进度</th><th>状态</th><th>责任人</th><th>预期日期</th><th>解决方案</th></tr>");
    
    for (int i = 0; i < proxyModel->rowCount(); ++i) {
        int r = proxyModel->mapToSource(proxyModel->index(i, 0)).row();
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td><td>%8%</td><td>%9</td><td>%10</td><td>%11</td><td>%12</td></tr>")
            .arg(i + 1)
            .arg(issueModel->item(r, 1)->text())   // 问题ID
            .arg(issueModel->item(r, 2)->text())   // 标题
            .arg(issueModel->item(r, 3)->text())   // 故障项目
            .arg(issueModel->item(r, 4)->text())   // 故障场地
            .arg(issueModel->item(r, 7)->text())   // 严重程度
            .arg(issueModel->item(r, 8)->text())   // 优先级
            .arg(issueModel->item(r, 9)->data(Qt::UserRole).toInt()) // 进度
            .arg(issueModel->item(r, 10)->text())  // 状态
            .arg(issueModel->item(r, 12)->text())  // 责任人
            .arg(issueModel->item(r, 14)->text())  // 预期日期
            .arg(issueModel->item(r, 16)->text()); // 解决方案
    }
    html += "</table></body></html>";
    
    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);
    return true;
}

// ==================== 导入Excel ====================
void Frm_Malfunction::onImportExcelClicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, QString::fromUtf8("导入Excel"), 
        QDir::homePath(), "Excel Files (*.xlsx)");
    if (fileName.isEmpty()) return;
    
    if (importFromExcel(fileName)) {
        loadAllIssues();
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("导入成功"), 2000, window());
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("导入失败，请检查文件格式"), 3000, window());
    }
}

bool Frm_Malfunction::importFromExcel(const QString &fileName)
{
    QXlsx::Document xlsx(fileName);
    if (!xlsx.load()) return false;
    
    int imported = 0, skipped = 0;
    
    // 从第3行开始读取数据(第1行标题，第2行表头)
    for (int row = 3; row <= xlsx.dimension().lastRow(); ++row) {
        QString title = xlsx.read(row, 1).toString().trimmed();
        if (title.isEmpty()) continue;
        
        MalfunctionInfo p;
        p.issueId = generateIssueId();
        p.title = title;
        p.projectName = xlsx.read(row, 2).toString().trimmed();
        p.location = xlsx.read(row, 3).toString().trimmed();
        p.module = xlsx.read(row, 4).toString().trimmed();
        p.category = xlsx.read(row, 5).toString().trimmed();
        if (p.category.isEmpty()) p.category = QString::fromUtf8("Bug");
        p.severity = xlsx.read(row, 6).toString().trimmed();
        if (p.severity.isEmpty()) p.severity = QString::fromUtf8("一般");
        p.priority = xlsx.read(row, 7).toString().trimmed();
        if (p.priority.isEmpty()) p.priority = QString::fromUtf8("普通");
        p.status = xlsx.read(row, 8).toString().trimmed();
        if (p.status.isEmpty()) p.status = QString::fromUtf8("待处理");
        p.reporter = xlsx.read(row, 9).toString().trimmed();
        p.assignee = xlsx.read(row, 10).toString().trimmed();
        
        QVariant reportVar = xlsx.read(row, 11);
        QVariant dueVar = xlsx.read(row, 12);
        p.reportDate = reportVar.toDate().isValid() ? reportVar.toDate().toString("yyyy-MM-dd") : QDate::currentDate().toString("yyyy-MM-dd");
        p.dueDate = dueVar.toDate().isValid() ? dueVar.toDate().toString("yyyy-MM-dd") : QDate::currentDate().addDays(7).toString("yyyy-MM-dd");
        
        p.description = xlsx.read(row, 13).toString().trimmed();
        p.solution = xlsx.read(row, 14).toString().trimmed();
        p.progress = 0;
        
        if (insertIssue(p)) imported++;
        else skipped++;
    }
    
    qDebug() << QString::fromUtf8("导入完成: 成功 %1 条, 跳过 %2 条").arg(imported).arg(skipped);
    return imported > 0;
}

// ==================== 下载导入模板 ====================
void Frm_Malfunction::onDownloadTemplateClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, QString::fromUtf8("保存导入模板"), 
        QDir::homePath() + QString::fromUtf8("/故障导入模板.xlsx"),
        "Excel Files (*.xlsx)");
    if (fileName.isEmpty()) return;
    
    generateImportTemplate(fileName);
    ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("模板已保存"), 2000, window());
    QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
}

void Frm_Malfunction::generateImportTemplate(const QString &fileName)
{
    QXlsx::Document xlsx;
    
    // 标题格式
    QXlsx::Format titleFormat;
    titleFormat.setFontBold(true);
    titleFormat.setFontSize(16);
    titleFormat.setFontColor(QColor("#ef4444"));
    
    // 表头格式
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFontSize(11);
    headerFormat.setPatternBackgroundColor(QColor("#ef4444"));
    headerFormat.setFontColor(Qt::white);
    headerFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    headerFormat.setBorderStyle(QXlsx::Format::BorderThin);
    
    // 说明格式
    QXlsx::Format noteFormat;
    noteFormat.setFontSize(9);
    noteFormat.setFontColor(QColor("#6b7280"));
    noteFormat.setFontItalic(true);
    
    // 示例数据格式
    QXlsx::Format exampleFormat;
    exampleFormat.setFontSize(10);
    exampleFormat.setPatternBackgroundColor(QColor("#fef3c7"));
    exampleFormat.setBorderStyle(QXlsx::Format::BorderThin);
    
    // 标题
    xlsx.mergeCells("A1:N1");
    xlsx.write("A1", QString::fromUtf8("故障批量导入模板 - 请按照格式填写数据"), titleFormat);
    xlsx.setRowHeight(1, 28);
    
    // 表头 - 添加故障项目、故障场地、解决方案
    QStringList headers = {
        QString::fromUtf8("标题*"), QString::fromUtf8("故障项目"), QString::fromUtf8("故障场地"),
        QString::fromUtf8("模块"), QString::fromUtf8("分类"), 
        QString::fromUtf8("严重程度"), QString::fromUtf8("优先级"), QString::fromUtf8("状态"),
        QString::fromUtf8("报告人"), QString::fromUtf8("责任人"),
        QString::fromUtf8("报告日期"), QString::fromUtf8("预期解决日期"), QString::fromUtf8("问题描述"), QString::fromUtf8("解决方案")
    };
    for (int c = 0; c < headers.size(); ++c) {
        xlsx.write(2, c + 1, headers[c], headerFormat);
        if (c == 0 || c == 12 || c == 13) xlsx.setColumnWidth(c + 1, 25);
        else if (c == 1 || c == 2) xlsx.setColumnWidth(c + 1, 15);
        else xlsx.setColumnWidth(c + 1, 12);
    }
    
    // 示例数据
    xlsx.write(3, 1, QString::fromUtf8("示例-系统启动失败"), exampleFormat);
    xlsx.write(3, 2, QString::fromUtf8("襟翼控制器测试"), exampleFormat);
    xlsx.write(3, 3, QString::fromUtf8("三号厂房"), exampleFormat);
    xlsx.write(3, 4, QString::fromUtf8("启动模块"), exampleFormat);
    xlsx.write(3, 5, QString::fromUtf8("Bug"), exampleFormat);
    xlsx.write(3, 6, QString::fromUtf8("严重"), exampleFormat);
    xlsx.write(3, 7, QString::fromUtf8("高"), exampleFormat);
    xlsx.write(3, 8, QString::fromUtf8("待处理"), exampleFormat);
    xlsx.write(3, 9, QString::fromUtf8("张三"), exampleFormat);
    xlsx.write(3, 10, QString::fromUtf8("李四"), exampleFormat);
    xlsx.write(3, 11, QDate::currentDate().toString("yyyy-MM-dd"), exampleFormat);
    xlsx.write(3, 12, QDate::currentDate().addDays(7).toString("yyyy-MM-dd"), exampleFormat);
    xlsx.write(3, 13, QString::fromUtf8("系统启动时报错..."), exampleFormat);
    xlsx.write(3, 14, QString::fromUtf8(""), exampleFormat);
    
    // 说明
    xlsx.write(5, 1, QString::fromUtf8("填写说明:"), noteFormat);
    xlsx.write(6, 1, QString::fromUtf8("1. 带*号为必填项"), noteFormat);
    xlsx.write(7, 1, QString::fromUtf8("2. 分类可选: Bug/需求/优化/咨询"), noteFormat);
    xlsx.write(8, 1, QString::fromUtf8("3. 严重程度可选: 致命/严重/一般/轻微"), noteFormat);
    xlsx.write(9, 1, QString::fromUtf8("4. 优先级可选: 紧急/高/普通/低"), noteFormat);
    xlsx.write(10, 1, QString::fromUtf8("5. 状态可选: 待处理/处理中/待验证/已解决/已关闭/已拒绝"), noteFormat);
    xlsx.write(11, 1, QString::fromUtf8("6. 日期格式: yyyy-MM-dd (如2024-01-15)"), noteFormat);
    xlsx.write(12, 1, QString::fromUtf8("7. 请从第3行开始填写数据，删除示例行"), noteFormat);
    
    xlsx.saveAs(fileName);
}

// ==================== 统计报表 ====================
void Frm_Malfunction::onShowStatistics()
{
    ElaTheme *themeInstance = ElaTheme::getInstance();
    bool isDark = themeInstance->isDarkMode();
    
    QDialog *dlg = new QDialog(this);
    dlg->setWindowTitle(QString::fromUtf8("问题统计"));
    dlg->resize(550, 500);
    dlg->setModal(true);
    
    QString dialogBg = isDark ? "#1f1f1f" : "#fff8e8";
    dlg->setStyleSheet(QString("QDialog { background: %1; }").arg(dialogBg));
    
    QVBoxLayout *ml = new QVBoxLayout(dlg);
    ml->setContentsMargins(20, 20, 20, 20);
    
    QTextBrowser *b = new QTextBrowser(dlg);
    b->setOpenExternalLinks(false);
    b->setHtml(generateStatisticsHTML(isDark));
    ml->addWidget(b);
    
    ElaPushButton *closeBtn = new ElaPushButton(QString::fromUtf8("关闭"), dlg);
    closeBtn->setFixedWidth(100);
    connect(closeBtn, &ElaPushButton::clicked, dlg, &QDialog::accept);
    QHBoxLayout *btnL = new QHBoxLayout();
    btnL->addStretch();
    btnL->addWidget(closeBtn);
    ml->addLayout(btnL);
    
    dlg->exec();
    delete dlg;
}

QString Frm_Malfunction::generateStatisticsHTML(bool isDark)
{
    QString bgColor = isDark ? "#1f1f1f" : "#f8fafc";
    QString cardBg = isDark ? "#2d2d2d" : "white";
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = isDark ? "#374151" : "#e5e7eb";
    
    int total = issueModel->rowCount();
    int pending = 0, processing = 0, verifying = 0, resolved = 0, closed = 0;
    int urgent = 0, high = 0, normal = 0, low = 0;
    int overdue = 0;
    
    for (int row = 0; row < total; ++row) {
        QString status = issueModel->item(row, 8)->text();
        QString priority = issueModel->item(row, 6)->text();
        int days = calculateDaysOverdue(issueModel->item(row, 12)->text());
        
        if (status == QString::fromUtf8("待处理")) pending++;
        else if (status == QString::fromUtf8("处理中")) processing++;
        else if (status == QString::fromUtf8("待验证")) verifying++;
        else if (status == QString::fromUtf8("已解决")) resolved++;
        else if (status == QString::fromUtf8("已关闭")) closed++;
        
        if (priority == QString::fromUtf8("紧急")) urgent++;
        else if (priority == QString::fromUtf8("高")) high++;
        else if (priority == QString::fromUtf8("普通")) normal++;
        else low++;
        
        if (days < 0 && status != QString::fromUtf8("已解决") && status != QString::fromUtf8("已关闭")) overdue++;
    }
    
    int resolveRate = total > 0 ? ((resolved + closed) * 100 / total) : 0;
    
    return QString(R"(
        <html><head><style>
            body { font-family: 'Microsoft YaHei', sans-serif; background: %1; color: %2; padding: 20px; }
            h2 { color: #ef4444; border-bottom: 2px solid #ef4444; padding-bottom: 10px; }
            h3 { color: %2; margin-top: 20px; }
            .stat-item { padding: 8px 0; border-bottom: 1px solid %3; }
            .stat-label { display: inline-block; width: 120px; }
            .stat-value { font-weight: bold; }
            .dot { display: inline-block; width: 10px; height: 10px; border-radius: 50%%; margin-right: 8px; }
            .dot-gray { background: #9ca3af; }
            .dot-blue { background: #3b82f6; }
            .dot-yellow { background: #f59e0b; }
            .dot-green { background: #22c55e; }
            .dot-purple { background: #a855f7; }
            .dot-red { background: #ef4444; }
        </style></head><body>
            <h2>问题统计概览</h2>
            <p style="color: %4;">统计时间: %5</p>
            
            <h3>状态分布</h3>
            <div class="stat-item"><span class="stat-label">总问题数:</span><span class="stat-value">%6</span></div>
            <div class="stat-item"><span class="dot dot-gray"></span><span class="stat-label">待处理:</span><span class="stat-value">%7</span></div>
            <div class="stat-item"><span class="dot dot-blue"></span><span class="stat-label">处理中:</span><span class="stat-value">%8</span></div>
            <div class="stat-item"><span class="dot dot-yellow"></span><span class="stat-label">待验证:</span><span class="stat-value">%9</span></div>
            <div class="stat-item"><span class="dot dot-green"></span><span class="stat-label">已解决:</span><span class="stat-value">%10</span></div>
            <div class="stat-item"><span class="dot dot-purple"></span><span class="stat-label">已关闭:</span><span class="stat-value">%11</span></div>
            
            <h3>优先级分布</h3>
            <div class="stat-item"><span class="dot dot-red"></span><span class="stat-label">紧急:</span><span class="stat-value">%12</span></div>
            <div class="stat-item"><span class="dot" style="background:#f59e0b;"></span><span class="stat-label">高:</span><span class="stat-value">%13</span></div>
            <div class="stat-item"><span class="dot dot-green"></span><span class="stat-label">普通:</span><span class="stat-value">%14</span></div>
            <div class="stat-item"><span class="dot dot-blue"></span><span class="stat-label">低:</span><span class="stat-value">%15</span></div>
            
            <h3>关键指标</h3>
            <div class="stat-item"><span class="dot dot-red"></span><span class="stat-label">逾期问题:</span><span class="stat-value" style="color:#ef4444;">%16</span></div>
            <div class="stat-item"><span class="dot dot-green"></span><span class="stat-label">解决率:</span><span class="stat-value" style="color:#22c55e;">%17%%</span></div>
        </body></html>
    )")
    .arg(bgColor).arg(textColor).arg(borderColor).arg(subTextColor)
    .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm"))
    .arg(total).arg(pending).arg(processing).arg(verifying).arg(resolved).arg(closed)
    .arg(urgent).arg(high).arg(normal).arg(low)
    .arg(overdue).arg(resolveRate);
}
