#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "Frm_ProjectManagement.h"
#include "Dialogs/ProjectEditDialog.h"
#include "ElaWidgets.h"
#include "ElaTheme.h"
#include "ElaMessageBar.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QApplication>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QStyledItemDelegate>
#include <QPainter>
#include <QBrush>
#include <QDate>
#include <QTime>
#include <QDateTime>
#include <QTimer>
#include <QInputDialog>
#include <QMessageBox>
#include <QFileDialog>
#include <QTextBrowser>
#include <QMouseEvent>
#include <QFileInfo>
#include <QDir>
#include <QDebug>
#include <QScrollArea>
#include <QGraphicsDropShadowEffect>
#include <QFrame>
#include <QLabel>
#include <QDateEdit>
#include <QTableWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QPrinter>
#include <QPrintDialog>
#include <QTextDocument>
#include <QDesktopServices>
#include <QUrl>

// QXlsx
#include "xlsxdocument.h"
#include "xlsxformat.h"
#include "xlsxcellrange.h"
#include "xlsxworksheet.h"

// 全局闪烁状态和主题状态
static bool g_overdueFlashState = false;
static bool g_isDarkMode = false;

// 获取主题相关颜色
static QColor getTextColor() {
    return g_isDarkMode ? QColor("#e5e7eb") : QColor("#374151");
}

static QColor getFlashColor(bool state) {
    if (g_isDarkMode) {
        return state ? QColor(127, 29, 29) : QColor(45, 45, 45);  // 暗红 vs 深灰
    } else {
        return state ? QColor(254, 202, 202) : QColor(255, 255, 255);  // 淡红 vs 白
    }
}

// 获取交替行背景色
static QColor getAlternateColor() {
    return g_isDarkMode ? QColor("#262626") : QColor("#f5f5f5");
}

static QColor getNormalBgColor() {
    return g_isDarkMode ? QColor("#2d2d2d") : QColor("#ffffff");
}

// 检查行是否为已逾期
static bool isOverdueRow(const QModelIndex &index) {
    const QAbstractItemModel *model = index.model();
    if (!model) return false;
    QModelIndex statusIndex = model->index(index.row(), 11);  // 状态列
    return statusIndex.data().toString() == QString::fromUtf8("已逾期");
}

// 绘制闪烁背景或交替行背景
static void drawFlashBackground(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) {
    if (isOverdueRow(index)) {
        QColor bgColor = getFlashColor(g_overdueFlashState);
        painter->fillRect(option.rect, bgColor);
    } else {
        // 交替行背景
        if (index.row() % 2 == 1) {
            painter->fillRect(option.rect, getAlternateColor());
        } else {
            painter->fillRect(option.rect, getNormalBgColor());
        }
    }
}

// ========== 进度条代理 ==========
class ProgressDelegate : public QStyledItemDelegate {
public:
    ProgressDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        int progress = index.data(Qt::UserRole).toInt();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 先绘制闪烁背景
        drawFlashBackground(painter, option, index);
        
        if (option.state & QStyle::State_Selected) painter->fillRect(option.rect, option.palette.highlight());
        
        QRect barRect = option.rect.adjusted(12, 14, -12, -14);
        painter->setBrush(g_isDarkMode ? QColor(75, 85, 99) : QColor(229, 231, 235));
        painter->setPen(Qt::NoPen);
        painter->drawRoundedRect(barRect, 5, 5);
        
        if (progress > 0) {
            QRect fillRect = barRect;
            fillRect.setWidth(barRect.width() * progress / 100);
            QColor c = progress >= 100 ? QColor("#22c55e") : progress >= 60 ? QColor("#3b82f6") : progress >= 30 ? QColor("#f59e0b") : QColor("#ef4444");
            painter->setBrush(c);
            painter->drawRoundedRect(fillRect, 5, 5);
        }
        
        painter->setPen(progress > 50 ? Qt::white : getTextColor());
        QFont f = painter->font(); f.setPointSize(9); f.setBold(true); painter->setFont(f);
        painter->drawText(barRect, Qt::AlignCenter, QString("%1%").arg(progress));
        painter->restore();
    }
};

// ========== 状态代理（彩色圆点） ==========
class StatusDelegate : public QStyledItemDelegate {
public:
    StatusDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QString status = index.data().toString();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 先绘制闪烁背景
        drawFlashBackground(painter, option, index);
        
        if (option.state & QStyle::State_Selected) painter->fillRect(option.rect, option.palette.highlight());
        
        QColor dotColor;
        if (status == QString::fromUtf8("进行中")) dotColor = QColor("#3b82f6");      // 蓝色
        else if (status == QString::fromUtf8("已完成")) dotColor = QColor("#22c55e"); // 绿色
        else if (status == QString::fromUtf8("未开始")) dotColor = QColor("#9ca3af");
        else if (status == QString::fromUtf8("已暂停")) dotColor = QColor("#f59e0b");
        else if (status == QString::fromUtf8("已逾期")) dotColor = QColor("#ef4444");
        else if (status == QString::fromUtf8("推迟中")) dotColor = QColor("#a855f7");
        else if (status == QString::fromUtf8("已取消")) dotColor = QColor("#6b7280");
        else dotColor = QColor("#9ca3af");
        
        int dotX = option.rect.left() + 14, dotY = option.rect.center().y() - 5;
        painter->setBrush(dotColor);
        painter->setPen(Qt::NoPen);
        painter->drawEllipse(dotX, dotY, 10, 10);
        
        QRect textRect = option.rect.adjusted(dotX + 18 - option.rect.left(), 0, -8, 0);
        painter->setPen((option.state & QStyle::State_Selected) ? option.palette.highlightedText().color() : getTextColor());
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, status);
        painter->restore();
    }
};

// ========== 优先级代理（只有紧急标红） ==========
class PriorityDelegate : public QStyledItemDelegate {
public:
    PriorityDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QString priority = index.data().toString();
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 先绘制闪烁背景
        drawFlashBackground(painter, option, index);
        
        if (option.state & QStyle::State_Selected) painter->fillRect(option.rect, option.palette.highlight());
        
        QColor dotColor, textColor = getTextColor();
        if (priority == QString::fromUtf8("紧急")) { dotColor = QColor("#ef4444"); textColor = QColor("#ef4444"); }
        else if (priority == QString::fromUtf8("高")) dotColor = QColor("#f59e0b");
        else if (priority == QString::fromUtf8("普通")) dotColor = QColor("#22c55e");
        else dotColor = QColor("#3b82f6");
        
        int dotX = option.rect.left() + 14, dotY = option.rect.center().y() - 5;
        painter->setBrush(dotColor);
        painter->setPen(Qt::NoPen);
        painter->drawEllipse(dotX, dotY, 10, 10);
        
        QRect textRect = option.rect.adjusted(dotX + 18 - option.rect.left(), 0, -8, 0);
        if (option.state & QStyle::State_Selected) textColor = option.palette.highlightedText().color();
        painter->setPen(textColor);
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, priority);
        painter->restore();
    }
};

// ========== 展开按钮代理 ==========
class TimelineButtonDelegate : public QStyledItemDelegate {
public:
    TimelineButtonDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        Q_UNUSED(index)
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        
        // 先绘制闪烁背景
        drawFlashBackground(painter, option, index);
        
        if (option.state & QStyle::State_Selected) painter->fillRect(option.rect, option.palette.highlight());
        
        QRect btnRect = option.rect.adjusted(10, 12, -10, -12);
        painter->setPen(Qt::NoPen);
        painter->setBrush((option.state & QStyle::State_MouseOver) ? QColor("#2563eb") : QColor("#3b82f6"));
        painter->drawRoundedRect(btnRect, 6, 6);
        
        painter->setPen(Qt::white);
        QFont f = painter->font(); f.setPointSize(9); painter->setFont(f);
        painter->drawText(btnRect, Qt::AlignCenter, QString::fromUtf8("展开"));
        painter->restore();
    }
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override {
        Q_UNUSED(model) Q_UNUSED(option)
        if (event->type() == QEvent::MouseButtonRelease) {
            QMouseEvent *me = static_cast<QMouseEvent*>(event);
            if (me->button() == Qt::LeftButton) {
                Frm_ProjectManagement *p = qobject_cast<Frm_ProjectManagement*>(this->parent());
                if (p) p->showProjectTimeline(index.row());
                return true;
            }
        }
        return false;
    }
};

// ========== 闪烁背景代理（用于普通列） ==========
class FlashBackgroundDelegate : public QStyledItemDelegate {
public:
    FlashBackgroundDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        painter->save();
        
        // 绘制背景（闪烁或交替）
        drawFlashBackground(painter, option, index);
        
        if (option.state & QStyle::State_Selected) {
            painter->fillRect(option.rect, option.palette.highlight());
            painter->setPen(option.palette.highlightedText().color());
        } else {
            painter->setPen(getTextColor());
        }
        
        // 绘制文本
        QRect textRect = option.rect.adjusted(8, 0, -8, 0);
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, index.data().toString());
        
        painter->restore();
    }
};

// ========== 筛选模型（带自定义排序） ==========
class ProjectFilterModel : public QSortFilterProxyModel {
public:
    ProjectFilterModel(QObject *parent = nullptr) : QSortFilterProxyModel(parent) {}
    void setKeyword(const QString &k) { m_keyword = k; invalidateFilter(); }
    void setStatus(const QString &s) { m_status = s; invalidateFilter(); }
    void setPriority(const QString &p) { m_priority = p; invalidateFilter(); }
    void setDateRange(const QDate &from, const QDate &to) { m_dateFrom = from; m_dateTo = to; invalidateFilter(); }
protected:
    bool filterAcceptsRow(int row, const QModelIndex &parent) const override {
        Q_UNUSED(parent)
        QAbstractItemModel *m = sourceModel();
        if (!m) return true;
        if (!m_keyword.isEmpty()) {
            QString name = m->index(row, 2).data().toString();
            QString id = m->index(row, 1).data().toString();
            QString customer = m->index(row, 4).data().toString();
            QString contact = m->index(row, 13).data().toString();
            QString code = m->index(row, 3).data().toString();
            if (!name.contains(m_keyword, Qt::CaseInsensitive) && !id.contains(m_keyword, Qt::CaseInsensitive) && !customer.contains(m_keyword, Qt::CaseInsensitive) && !contact.contains(m_keyword, Qt::CaseInsensitive) && !code.contains(m_keyword, Qt::CaseInsensitive)) return false;
        }
        if (!m_status.isEmpty() && m_status != QString::fromUtf8("全部状态")) { if (m->index(row, 11).data().toString() != m_status) return false; }
        if (!m_priority.isEmpty() && m_priority != QString::fromUtf8("全部优先级")) { if (m->index(row, 12).data().toString() != m_priority) return false; }
        if (m_dateFrom.isValid() && m_dateTo.isValid()) {
            QDate startDate = QDate::fromString(m->index(row, 6).data().toString(), "yyyy-MM-dd");
            if (startDate.isValid() && (startDate < m_dateFrom || startDate > m_dateTo)) return false;
        }
        return true;
    }
    bool lessThan(const QModelIndex &left, const QModelIndex &right) const override {
        // 默认按序号排序（第0列）
        int col = sortColumn();
        if (col == 0) {
            // 序号列按数字排序
            int numL = sourceModel()->index(left.row(), 0).data().toInt();
            int numR = sourceModel()->index(right.row(), 0).data().toInt();
            return numL < numR;
        }
        // 其他列使用默认排序
        return QSortFilterProxyModel::lessThan(left, right);
    }
private:
    QString m_keyword, m_status, m_priority;
    QDate m_dateFrom, m_dateTo;
};

// ========== 构造函数 ==========
Frm_ProjectManagement::Frm_ProjectManagement(QWidget *parent)
    : QWidget(parent), projectModel(nullptr), proxyModel(nullptr), projectTableView(nullptr),
      searchEdit(nullptr), statusFilterCombo(nullptr), priorityFilterCombo(nullptr),
      dateFromEdit(nullptr), dateToEdit(nullptr), countLabel(nullptr), lastUpdateLabel(nullptr),
      refreshTimer(nullptr), flashTimer(nullptr), flashState(false), m_isDark(false), m_contentWidget(nullptr)
{
    initDatabase();
    initForm();
    initConnections();
    loadAllProjects();
    updateTheme();
    connect(eTheme, &ElaTheme::themeModeChanged, this, [this]() { updateTheme(); });
}

Frm_ProjectManagement::~Frm_ProjectManagement() { 
    // 先清空模型，断开与数据库的关联
    if (projectModel) projectModel->clear();
    
    // 关闭数据库连接
    if (db.isOpen()) db.close();
    db = QSqlDatabase();  // 释放连接引用
    
    // 移除连接
    if (!m_connName.isEmpty() && QSqlDatabase::contains(m_connName)) {
        QSqlDatabase::removeDatabase(m_connName);
    }
}

void Frm_ProjectManagement::setDatabase(QSqlDatabase database) {
    if (db.isOpen()) db.close();
    db = database;
    m_connName.clear();
    ensureTableExists();
    loadAllProjects();
}

void Frm_ProjectManagement::refreshData() {
    loadAllProjects();
}

void Frm_ProjectManagement::initDatabase() {
    // 数据库路径 - bin/db/Measurement_ControlManager.db
    QString dbPath = QApplication::applicationDirPath() + "/db/Measurement_ControlManager.db";
    
    // 检查文件是否存在
    QFileInfo fi(dbPath);
    if (!fi.exists()) {
        // 尝试当前目录
        dbPath = QDir::currentPath() + "/db/Measurement_ControlManager.db";
        fi.setFile(dbPath);
        if (!fi.exists()) {
            // 尝试上级目录的bin/db
            dbPath = QDir::currentPath() + "/bin/db/Measurement_ControlManager.db";
            fi.setFile(dbPath);
            if (!fi.exists()) {
                qDebug() << "项目管理: 数据库文件不存在，已尝试路径:";
                qDebug() << "  " << QApplication::applicationDirPath() + "/db/Measurement_ControlManager.db";
                qDebug() << "  " << QDir::currentPath() + "/db/Measurement_ControlManager.db";
                qDebug() << "  " << QDir::currentPath() + "/bin/db/Measurement_ControlManager.db";
                return;
            }
        }
    }
    
    qDebug() << "项目管理: 使用数据库路径:" << dbPath;
    
    // 创建唯一连接名
    m_connName = QString("ProjectMgmt_%1").arg(quintptr(this));
    
    // 如果连接已存在，先移除
    if (QSqlDatabase::contains(m_connName)) {
        QSqlDatabase::removeDatabase(m_connName);
    }
    
    // 创建新连接
    db = QSqlDatabase::addDatabase("QSQLITE", m_connName);
    db.setDatabaseName(dbPath);
    
    if (db.open()) {
        qDebug() << "项目管理: 数据库连接成功";
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("数据库"), QString::fromUtf8("数据库连接成功"), 2000, window());
        ensureTableExists();
    } else {
        qDebug() << "项目管理: 数据库连接失败:" << db.lastError().text();
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("数据库连接失败: %1").arg(db.lastError().text()), 5000, window());
    }
}

void Frm_ProjectManagement::ensureTableExists() {
    if (!db.isOpen()) return;
    
    QSqlQuery query(db);
    
    // 检查表是否存在
    query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='Project_main_table'");
    if (query.next()) {
        qDebug() << "项目管理: Project_main_table 表已存在";
        return;
    }
    
    qDebug() << "项目管理: 正在创建 Project_main_table 表...";
    
    // 创建表
    QString createSql = R"(
        CREATE TABLE IF NOT EXISTS Project_main_table (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            project_id TEXT NOT NULL UNIQUE,
            project_name TEXT NOT NULL,
            project_code TEXT,
            project_description TEXT,
            customer_id INTEGER,
            customer_name TEXT,
            contact_person TEXT,
            contact_phone TEXT,
            contact_email TEXT,
            acceptance_unit TEXT,
            project_location TEXT,
            province TEXT,
            city TEXT,
            address_detail TEXT,
            start_date DATE,
            end_date DATE,
            actual_start_date DATE,
            actual_end_date DATE,
            status TEXT DEFAULT '未开始',
            progress INTEGER DEFAULT 0,
            priority TEXT DEFAULT '普通',
            budget REAL DEFAULT 0,
            actual_cost REAL DEFAULT 0,
            contract_amount REAL DEFAULT 0,
            payment_received REAL DEFAULT 0,
            payment_pending REAL DEFAULT 0,
            category_id INTEGER,
            category_name TEXT,
            source_type TEXT,
            source_id TEXT,
            source_name TEXT,
            project_manager TEXT,
            project_manager_phone TEXT,
            team_members TEXT,
            tags TEXT,
            attachments TEXT,
            remarks TEXT,
            is_synced INTEGER DEFAULT 0,
            sync_source TEXT,
            sync_time DATETIME,
            version INTEGER DEFAULT 1,
            is_deleted INTEGER DEFAULT 0,
            create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            update_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            created_by TEXT,
            updated_by TEXT
        )
    )";
    
    if (!query.exec(createSql)) {
        qDebug() << "项目管理: 创建表失败:" << query.lastError().text();
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("创建项目表失败"), 3000, window());
        return;
    }
    
    // 创建时间线表
    QString timelineSql = R"(
        CREATE TABLE IF NOT EXISTS Project_timeline_table (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            project_id TEXT NOT NULL,
            step_name TEXT NOT NULL,
            step_order INTEGER DEFAULT 0,
            status TEXT DEFAULT '待开始',
            planned_date DATE,
            actual_date DATE,
            description TEXT,
            operator TEXT,
            remarks TEXT,
            is_milestone INTEGER DEFAULT 0,
            create_time DATETIME DEFAULT CURRENT_TIMESTAMP,
            update_time DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    if (!query.exec(timelineSql)) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("创建流程表失败"), 3000, window());
    }
    
    // 创建索引
    query.exec("CREATE INDEX IF NOT EXISTS idx_project_id ON Project_main_table(project_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_project_name ON Project_main_table(project_name)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_project_status ON Project_main_table(status)");
    
    qDebug() << "项目管理: 表创建完成";
    ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("数据库"), QString::fromUtf8("数据表初始化完成"), 2000, window());
}

void Frm_ProjectManagement::initForm() {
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
}

QWidget* Frm_ProjectManagement::createHeaderSection() {
    QWidget *section = new QWidget();
    section->setObjectName("HeaderSection");
    QHBoxLayout *layout = new QHBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 8);
    layout->setSpacing(10);
    
    ElaText *titleLabel = new ElaText(QString::fromUtf8("项目管理"), this);
    titleLabel->setTextPixelSize(22);
    layout->addWidget(titleLabel);
    layout->addStretch();
    
    ElaPushButton *btnAdd = new ElaPushButton(QString::fromUtf8("+ 新增"), this);
    btnAdd->setFixedHeight(32);
    btnAdd->setMinimumWidth(80);
    connect(btnAdd, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onAddProjectClicked);
    layout->addWidget(btnAdd);
    
    ElaPushButton *btnImport = new ElaPushButton(QString::fromUtf8("导入"), this);
    btnImport->setFixedHeight(32);
    connect(btnImport, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onImportExcelClicked);
    layout->addWidget(btnImport);
    
    ElaPushButton *btnTemplate = new ElaPushButton(QString::fromUtf8("模板"), this);
    btnTemplate->setFixedHeight(32);
    connect(btnTemplate, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onDownloadTemplateClicked);
    layout->addWidget(btnTemplate);
    
    ElaPushButton *btnExportExcel = new ElaPushButton(QString::fromUtf8("导出Excel"), this);
    btnExportExcel->setFixedHeight(32);
    connect(btnExportExcel, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onExportExcelClicked);
    layout->addWidget(btnExportExcel);
    
    ElaPushButton *btnExportPDF = new ElaPushButton(QString::fromUtf8("导出PDF"), this);
    btnExportPDF->setFixedHeight(32);
    connect(btnExportPDF, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onExportPDFClicked);
    layout->addWidget(btnExportPDF);
    
    ElaPushButton *btnRefresh = new ElaPushButton(QString::fromUtf8("刷新"), this);
    btnRefresh->setFixedHeight(32);
    connect(btnRefresh, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onRefreshClicked);
    layout->addWidget(btnRefresh);
    
    ElaPushButton *btnStats = new ElaPushButton(QString::fromUtf8("统计报表"), this);
    btnStats->setFixedHeight(32);
    connect(btnStats, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onShowStatistics);
    layout->addWidget(btnStats);
    
    return section;
}

QWidget* Frm_ProjectManagement::createStatisticsSection() {
    QWidget *section = new QWidget();
    section->setObjectName("StatsSection");
    QVBoxLayout *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 8);
    layout->setSpacing(12);
    
    ElaText *subtitle = new ElaText(QString::fromUtf8("项目概览"), this);
    subtitle->setTextPixelSize(16);
    layout->addWidget(subtitle);
    
    QWidget *cardsWidget = new QWidget();
    cardsWidget->setObjectName("CardsWidget");
    QHBoxLayout *cardsLayout = new QHBoxLayout(cardsWidget);
    cardsLayout->setSpacing(16);
    cardsLayout->setContentsMargins(12, 12, 12, 12);
    
    struct CardConfig { QString title; QString sub; QColor color; };
    QList<CardConfig> configs = {
        {QString::fromUtf8("项目总数"), QString::fromUtf8("所有项目"), QColor("#3b82f6")},
        {QString::fromUtf8("进行中"), QString::fromUtf8("正在执行"), QColor("#3b82f6")},
        {QString::fromUtf8("已完成"), QString::fromUtf8("完成交付"), QColor("#22c55e")},
        {QString::fromUtf8("未开始"), QString::fromUtf8("待启动"), QColor("#9ca3af")},
        {QString::fromUtf8("已逾期"), QString::fromUtf8("需关注"), QColor("#ef4444")},
        {QString::fromUtf8("推迟中"), QString::fromUtf8("延期处理"), QColor("#a855f7")}
    };
    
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

QWidget* Frm_ProjectManagement::createFilterSection() {
    QWidget *section = new QWidget();
    section->setObjectName("FilterSection");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(section);
    mainLayout->setContentsMargins(20, 16, 20, 16);
    mainLayout->setSpacing(12);
    
    // 第一行
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->setSpacing(12);
    
    searchEdit = new ElaLineEdit(this);
    searchEdit->setPlaceholderText(QString::fromUtf8("搜索项目名称、编号、客户名称、项目客户名..."));
    searchEdit->setFixedHeight(36);
    searchEdit->setMinimumWidth(300);
    row1->addWidget(searchEdit);
    
    QLabel *statusLbl = new QLabel(QString::fromUtf8("状态"));
    row1->addWidget(statusLbl);
    statusFilterCombo = new ElaComboBox(this);
    statusFilterCombo->addItems({QString::fromUtf8("全部状态"), QString::fromUtf8("未开始"), QString::fromUtf8("进行中"), QString::fromUtf8("已完成"), QString::fromUtf8("已暂停"), QString::fromUtf8("已逾期"), QString::fromUtf8("推迟中"), QString::fromUtf8("已取消")});
    statusFilterCombo->setFixedWidth(150);
    statusFilterCombo->setFixedHeight(36);
    row1->addWidget(statusFilterCombo);
    
    QLabel *priorityLbl = new QLabel(QString::fromUtf8("优先级"));
    row1->addWidget(priorityLbl);
    priorityFilterCombo = new ElaComboBox(this);
    priorityFilterCombo->addItems({QString::fromUtf8("全部优先级"), QString::fromUtf8("紧急"), QString::fromUtf8("高"), QString::fromUtf8("普通"), QString::fromUtf8("低")});
    priorityFilterCombo->setFixedWidth(140);
    priorityFilterCombo->setFixedHeight(36);
    row1->addWidget(priorityFilterCombo);
    
    row1->addStretch();
    mainLayout->addLayout(row1);
    
    // 第二行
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
    connect(btnSearch, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onSearchClicked);
    row2->addWidget(btnSearch);
    
    ElaPushButton *btnReset = new ElaPushButton(QString::fromUtf8("重置"), this);
    btnReset->setFixedSize(80, 36);
    connect(btnReset, &ElaPushButton::clicked, this, &Frm_ProjectManagement::onResetClicked);
    row2->addWidget(btnReset);
    
    mainLayout->addLayout(row2);
    return section;
}

QWidget* Frm_ProjectManagement::createTableSection() {
    QWidget *section = new QWidget();
    section->setObjectName("TableSection");
    section->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    section->setMinimumHeight(300);
    
    QVBoxLayout *layout = new QVBoxLayout(section);
    layout->setContentsMargins(12, 12, 12, 12);
    
    projectModel = new QStandardItemModel(this);
    projectModel->setHorizontalHeaderLabels({
        QString::fromUtf8("序号"), QString::fromUtf8("项目ID"), QString::fromUtf8("项目名称"), QString::fromUtf8("项目编号"),
        QString::fromUtf8("客户名称"), QString::fromUtf8("地点"), QString::fromUtf8("开始日期"), QString::fromUtf8("结束日期"),
        QString::fromUtf8("预算(万)"), QString::fromUtf8("合同(万)"), QString::fromUtf8("进度"), QString::fromUtf8("状态"),
        QString::fromUtf8("优先级"), QString::fromUtf8("项目客户名"), QString::fromUtf8("验收单位"), QString::fromUtf8("项目经理"),
        QString::fromUtf8("备注"), QString::fromUtf8("详细流程")
    });
    
    proxyModel = new ProjectFilterModel(this);
    proxyModel->setSourceModel(projectModel);
    
    projectTableView = new ElaTableView(this);
    projectTableView->setModel(proxyModel);
    projectTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    projectTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    projectTableView->setAlternatingRowColors(true);
    projectTableView->setSortingEnabled(true);
    projectTableView->horizontalHeader()->setStretchLastSection(true);
    projectTableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    projectTableView->verticalHeader()->setDefaultSectionSize(44);
    projectTableView->verticalHeader()->setVisible(false);
    projectTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    projectTableView->setContextMenuPolicy(Qt::CustomContextMenu);
    projectTableView->setShowGrid(false);
    
    int widths[] = {50, 90, 180, 90, 120, 70, 90, 90, 75, 75, 100, 85, 75, 100, 100, 80, 100, 75};
    for (int i = 0; i < 18; i++) projectTableView->setColumnWidth(i, widths[i]);
    
    // 为所有列设置代理以支持闪烁效果
    for (int i = 0; i < 18; i++) {
        if (i == 10) {
            projectTableView->setItemDelegateForColumn(i, new ProgressDelegate(this));
        } else if (i == 11) {
            projectTableView->setItemDelegateForColumn(i, new StatusDelegate(this));
        } else if (i == 12) {
            projectTableView->setItemDelegateForColumn(i, new PriorityDelegate(this));
        } else if (i == 17) {
            projectTableView->setItemDelegateForColumn(i, new TimelineButtonDelegate(this));
        } else {
            projectTableView->setItemDelegateForColumn(i, new FlashBackgroundDelegate(this));
        }
    }
    
    layout->addWidget(projectTableView);
    
    connect(projectTableView, &QTableView::customContextMenuRequested, this, &Frm_ProjectManagement::onTableRightClicked);
    connect(projectTableView, &QTableView::doubleClicked, this, &Frm_ProjectManagement::onTableDoubleClicked);
    
    return section;
}

QWidget* Frm_ProjectManagement::createFooterSection() {
    QWidget *section = new QWidget();
    section->setObjectName("FooterSection");
    QHBoxLayout *layout = new QHBoxLayout(section);
    layout->setContentsMargins(0, 8, 0, 0);
    
    countLabel = new QLabel(QString::fromUtf8("共 0 条记录"));
    countLabel->setObjectName("FooterLabel");
    layout->addWidget(countLabel);
    layout->addStretch();
    lastUpdateLabel = new QLabel(QString::fromUtf8("最后更新: --:--:--"));
    lastUpdateLabel->setObjectName("FooterLabel");
    layout->addWidget(lastUpdateLabel);
    
    return section;
}

void Frm_ProjectManagement::initConnections() {
    connect(searchEdit, &ElaLineEdit::textChanged, this, [this](const QString &t) {
        static_cast<ProjectFilterModel*>(proxyModel)->setKeyword(t);
        countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
    });
    connect(statusFilterCombo, QOverload<const QString&>::of(&QComboBox::currentTextChanged), this, [this](const QString &t) {
        static_cast<ProjectFilterModel*>(proxyModel)->setStatus(t);
        countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
    });
    connect(priorityFilterCombo, QOverload<const QString&>::of(&QComboBox::currentTextChanged), this, [this](const QString &t) {
        static_cast<ProjectFilterModel*>(proxyModel)->setPriority(t);
        countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
    });
    
    refreshTimer = new QTimer(this);
    connect(refreshTimer, &QTimer::timeout, this, &Frm_ProjectManagement::onAutoRefresh);
    
    flashTimer = new QTimer(this);
    connect(flashTimer, &QTimer::timeout, this, &Frm_ProjectManagement::onOverdueFlash);
    flashTimer->start(700);
}

void Frm_ProjectManagement::onOverdueFlash() {
    // 切换全局闪烁状态
    g_overdueFlashState = !g_overdueFlashState;
    
    // 刷新整个表格视图
    if (projectTableView) {
        projectTableView->viewport()->update();
    }
}

void Frm_ProjectManagement::updateTheme() {
    m_isDark = eTheme->isDarkMode();
    g_isDarkMode = m_isDark;  // 更新全局主题变量
    
    QString bgColor = m_isDark ? "#1a1a1a" : "#fdf8e8";
    QString textColor = m_isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = m_isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = m_isDark ? "#404040" : "#e5e7eb";
    QString hoverColor = m_isDark ? "#3d3d3d" : "#f3f4f6";
    QString selectColor = m_isDark ? "#1e40af" : "#3b82f6";
    QString headerBg = m_isDark ? "#363636" : "#f8fafc";
    QString alternateBg = m_isDark ? "#262626" : "#f5f5f5";
    QString tableBg = m_isDark ? "#2d2d2d" : "#ffffff";
    
    if (m_contentWidget) m_contentWidget->setStyleSheet(QString("QWidget#ContentWidget { background: %1; }").arg(bgColor));
    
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
    
    // 统计卡片 - 透明背景（因为容器已有背景）
    for (QFrame *card : m_statCards) {
        card->setStyleSheet("QFrame#StatCard { background: transparent; border-radius: 12px; border: none; }");
        QLabel *title = card->findChild<QLabel*>("CardTitle");
        if (title) title->setStyleSheet(QString("font-size: 13px; color: %1; background: transparent; border: none;").arg(subTextColor));
        QLabel *sub = card->findChild<QLabel*>("CardSubText");
        if (sub) sub->setStyleSheet(QString("font-size: 12px; color: %1; background: transparent; border: none;").arg(subTextColor));
    }
    
    // 更新统计卡片数值颜色
    for (QLabel *label : m_statValueLabels) {
        if (label) {
            QString currentStyle = label->styleSheet();
            if (!currentStyle.contains("background")) {
                label->setStyleSheet(currentStyle + " background: transparent; border: none;");
            }
        }
    }
    
    // 筛选区域 - 保持白色/暗色背景
    QWidget *filterSection = findChild<QWidget*>("FilterSection");
    if (filterSection) {
        filterSection->setStyleSheet(QString(
            "QWidget#FilterSection { background: %1; border-radius: 12px; }"
            "QLabel { color: %2; background: transparent; border: none; font-size: 13px; }"
        ).arg(tableBg).arg(textColor));
    }
    
    // 表格区域 - 保持白色/暗色背景
    QWidget *tableSection = findChild<QWidget*>("TableSection");
    if (tableSection) {
        tableSection->setStyleSheet(QString("QWidget#TableSection { background: %1; border-radius: 12px; }").arg(tableBg));
    }
    
    // 表格样式 - 启用交替行颜色
    if (projectTableView) {
        projectTableView->setStyleSheet(QString(
            "ElaTableView { background: %1; border: none; color: %2; gridline-color: transparent; }"
            "ElaTableView::item { padding: 6px 8px; border: none; }"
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
        
        // 启用交替行颜色
        projectTableView->setAlternatingRowColors(true);
    }
    
    // Footer区域 - 透明背景
    QWidget *footerSection = findChild<QWidget*>("FooterSection");
    if (footerSection) {
        footerSection->setStyleSheet("QWidget#FooterSection { background: transparent; }");
    }
    
    // 底部状态栏文字
    if (countLabel) countLabel->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent; border: none;").arg(subTextColor));
    if (lastUpdateLabel) lastUpdateLabel->setStyleSheet(QString("color: %1; font-size: 12px; background: transparent; border: none;").arg(subTextColor));
    
    // 更新标题文字
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
    
    // 刷新表格以应用新的代理颜色
    if (projectTableView) {
        projectTableView->viewport()->update();
    }
}

void Frm_ProjectManagement::loadAllProjects() {
    projectModel->removeRows(0, projectModel->rowCount());
    if (!db.isOpen()) {
        qDebug() << "loadAllProjects: 数据库未连接";
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("数据库未连接，无法加载数据"), 3000, window());
        return;
    }
    
    QSqlQuery query(db);
    QString sql = "SELECT id, project_id, project_name, project_code, customer_name, project_location, "
                  "start_date, end_date, budget, contract_amount, progress, status, priority, "
                  "contact_person, acceptance_unit, project_manager, remarks FROM Project_main_table WHERE is_deleted = 0 ORDER BY id DESC";
    
    if (!query.exec(sql)) {
        qDebug() << "loadAllProjects SQL错误:" << query.lastError().text();
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("查询错误"), QString::fromUtf8("加载项目数据失败"), 3000, window());
        return;
    }
    
    int rowNum = 0;
    while (query.next()) {
        ProjectInfo info;
        info.id = query.value(0).toInt();
        info.projectId = query.value(1).toString();
        info.projectName = query.value(2).toString();
        info.projectCode = query.value(3).toString();
        info.customerName = query.value(4).toString();
        info.projectLocation = query.value(5).toString();
        info.startDate = query.value(6).toDate().toString("yyyy-MM-dd");
        info.endDate = query.value(7).toDate().toString("yyyy-MM-dd");
        info.budget = query.value(8).toDouble();
        info.contractAmount = query.value(9).toDouble();
        info.progress = query.value(10).toInt();
        info.status = query.value(11).toString();
        info.priority = query.value(12).toString();
        info.customerContact = query.value(13).toString();
        info.acceptanceUnit = query.value(14).toString();
        info.projectManager = query.value(15).toString();
        info.remarks = query.value(16).toString();
        addProjectToModel(info, ++rowNum);
    }
    
    updateStatistics();
    countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(projectModel->rowCount()));
    lastUpdateLabel->setText(QString::fromUtf8("最后更新: %1").arg(QTime::currentTime().toString("HH:mm:ss")));
    
    // 触发自定义排序（已逾期优先，进度升序，已完成靠后）
    proxyModel->sort(0, Qt::AscendingOrder);
}

void Frm_ProjectManagement::addProjectToModel(const ProjectInfo &info, int rowNum) {
    QList<QStandardItem*> row;
    QStandardItem *numItem = new QStandardItem(QString::number(rowNum));
    numItem->setData(info.id, Qt::UserRole + 1);
    numItem->setTextAlignment(Qt::AlignCenter);
    row.append(numItem);
    row.append(new QStandardItem(info.projectId));
    row.append(new QStandardItem(info.projectName));
    row.append(new QStandardItem(info.projectCode));
    row.append(new QStandardItem(info.customerName));
    row.append(new QStandardItem(info.projectLocation));
    row.append(new QStandardItem(info.startDate));
    row.append(new QStandardItem(info.endDate));
    QStandardItem *budgetItem = new QStandardItem(QString::number(info.budget / 10000.0, 'f', 2));
    budgetItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    row.append(budgetItem);
    QStandardItem *contractItem = new QStandardItem(QString::number(info.contractAmount / 10000.0, 'f', 2));
    contractItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    row.append(contractItem);
    QStandardItem *progressItem = new QStandardItem(QString::number(info.progress) + "%");
    progressItem->setData(info.progress, Qt::UserRole);
    progressItem->setTextAlignment(Qt::AlignCenter);
    row.append(progressItem);
    row.append(new QStandardItem(info.status));
    row.append(new QStandardItem(info.priority));
    row.append(new QStandardItem(info.customerContact));
    row.append(new QStandardItem(info.acceptanceUnit));
    row.append(new QStandardItem(info.projectManager));  // 列15: 项目经理
    row.append(new QStandardItem(info.remarks));         // 列16: 备注
    QStandardItem *btnItem = new QStandardItem();
    btnItem->setData(info.projectId, Qt::UserRole);
    row.append(btnItem);                                  // 列17: 按钮
    projectModel->appendRow(row);
}

void Frm_ProjectManagement::updateStatistics() {
    if (!db.isOpen()) return;
    QMap<QString, int> sc;
    int total = 0;
    QSqlQuery query(db);
    query.exec("SELECT status, COUNT(*) FROM Project_main_table WHERE is_deleted = 0 GROUP BY status");
    while (query.next()) { sc[query.value(0).toString()] = query.value(1).toInt(); total += query.value(1).toInt(); }
    if (m_statValueLabels.size() >= 6) {
        m_statValueLabels[0]->setText(QString::number(total));
        m_statValueLabels[1]->setText(QString::number(sc.value(QString::fromUtf8("进行中"), 0)));
        m_statValueLabels[2]->setText(QString::number(sc.value(QString::fromUtf8("已完成"), 0)));
        m_statValueLabels[3]->setText(QString::number(sc.value(QString::fromUtf8("未开始"), 0)));
        m_statValueLabels[4]->setText(QString::number(sc.value(QString::fromUtf8("已逾期"), 0)));
        m_statValueLabels[5]->setText(QString::number(sc.value(QString::fromUtf8("推迟中"), 0)));
    }
}

void Frm_ProjectManagement::onSearchClicked() {
    ProjectFilterModel *f = static_cast<ProjectFilterModel*>(proxyModel);
    f->setKeyword(searchEdit->text());
    f->setStatus(statusFilterCombo->currentText());
    f->setPriority(priorityFilterCombo->currentText());
    f->setDateRange(dateFromEdit->date(), dateToEdit->date());
    countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
}

void Frm_ProjectManagement::onResetClicked() {
    searchEdit->clear();
    statusFilterCombo->setCurrentIndex(0);
    priorityFilterCombo->setCurrentIndex(0);
    dateFromEdit->setSelectedDate(QDate::currentDate().addMonths(-6));
    dateToEdit->setSelectedDate(QDate::currentDate().addMonths(6));
    ProjectFilterModel *f = static_cast<ProjectFilterModel*>(proxyModel);
    f->setKeyword(""); f->setStatus(""); f->setPriority(""); f->setDateRange(QDate(), QDate());
    countLabel->setText(QString::fromUtf8("共 %1 条记录").arg(proxyModel->rowCount()));
}

void Frm_ProjectManagement::onAddProjectClicked() {
    ProjectEditDialog dialog(ProjectEditDialog::AddMode, this);
    dialog.setDatabase(db);
    if (dialog.exec() == QDialog::Accepted) {
        ProjectInfo p = dialog.getProjectData();
        p.projectId = generateProjectId();
        if (insertProject(p)) { loadAllProjects(); ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("项目添加成功"), 2000, window()); }
        else ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("项目添加失败"), 3000, window());
    }
}

void Frm_ProjectManagement::onEditProjectClicked() {
    QModelIndex idx = projectTableView->currentIndex();
    if (!idx.isValid()) { ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("提示"), QString::fromUtf8("请先选择项目"), 2000, window()); return; }
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = projectModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    ProjectInfo p = getProjectFromDatabase(dbId);
    if (p.id <= 0) return;
    ProjectEditDialog dialog(ProjectEditDialog::EditMode, this);
    dialog.setDatabase(db);
    dialog.setProjectData(p);
    if (dialog.exec() == QDialog::Accepted) {
        ProjectInfo up = dialog.getProjectData();
        if (updateProject(up)) { loadAllProjects(); ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("项目更新成功"), 2000, window()); }
        else ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("项目更新失败"), 3000, window());
    }
}

void Frm_ProjectManagement::onDeleteProjectClicked() {
    QModelIndex idx = projectTableView->currentIndex();
    if (!idx.isValid()) { ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("提示"), QString::fromUtf8("请先选择项目"), 2000, window()); return; }
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = projectModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    QString name = projectModel->item(srcIdx.row(), 2)->text();
    if (QMessageBox::question(this, QString::fromUtf8("确认删除"), QString::fromUtf8("确定删除项目 \"%1\" 吗？").arg(name), QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        if (deleteProject(dbId)) { loadAllProjects(); ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("项目已删除"), 2000, window()); }
    }
}

void Frm_ProjectManagement::onRefreshClicked() { loadAllProjects(); ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("数据已刷新"), 1500, window()); }
void Frm_ProjectManagement::onTableDoubleClicked(const QModelIndex &idx) { Q_UNUSED(idx) onEditProjectClicked(); }
void Frm_ProjectManagement::onAutoRefresh() { loadAllProjects(); }
void Frm_ProjectManagement::onExportClicked() { onExportExcelClicked(); }  // 兼容旧接口

void Frm_ProjectManagement::onTableRightClicked(const QPoint &pos) {
    QModelIndex idx = projectTableView->indexAt(pos);
    if (!idx.isValid()) return;
    ElaMenu *menu = new ElaMenu(this);
    QAction *actView = menu->addAction(QString::fromUtf8("查看详情"));
    QAction *actEdit = menu->addAction(QString::fromUtf8("编辑项目"));
    menu->addSeparator();
    QAction *actProgress = menu->addAction(QString::fromUtf8("更新进度"));
    QAction *actStatus = menu->addAction(QString::fromUtf8("更新状态"));
    QAction *actTimeline = menu->addAction(QString::fromUtf8("编辑时间线"));
    menu->addSeparator();
    QAction *actDelete = menu->addAction(QString::fromUtf8("删除项目"));
    connect(actView, &QAction::triggered, this, &Frm_ProjectManagement::onViewProjectDetail);
    connect(actEdit, &QAction::triggered, this, &Frm_ProjectManagement::onEditProjectClicked);
    connect(actProgress, &QAction::triggered, this, &Frm_ProjectManagement::onUpdateProgress);
    connect(actStatus, &QAction::triggered, this, &Frm_ProjectManagement::onUpdateStatus);
    connect(actTimeline, &QAction::triggered, this, [this, idx]() { showTimelineEditDialog(idx.row()); });
    connect(actDelete, &QAction::triggered, this, &Frm_ProjectManagement::onDeleteProjectClicked);
    menu->exec(projectTableView->viewport()->mapToGlobal(pos));
    menu->deleteLater();
}

void Frm_ProjectManagement::onViewProjectDetail() {
    QModelIndex idx = projectTableView->currentIndex();
    if (!idx.isValid()) return;
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = projectModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    ProjectInfo p = getProjectFromDatabase(dbId);
    if (p.id <= 0) return;
    QString html = QString::fromUtf8("<h2 style='color:#3b82f6;'>%1</h2><table cellpadding='8' style='font-size:14px;'><tr><td><b>项目ID:</b></td><td>%2</td></tr><tr><td><b>项目编号:</b></td><td>%3</td></tr><tr><td><b>客户名称:</b></td><td>%4</td></tr><tr><td><b>项目客户名:</b></td><td>%5</td></tr><tr><td><b>验收单位:</b></td><td>%6</td></tr><tr><td><b>地点:</b></td><td>%7</td></tr><tr><td><b>开始日期:</b></td><td>%8</td></tr><tr><td><b>结束日期:</b></td><td>%9</td></tr><tr><td><b>状态:</b></td><td>%10</td></tr><tr><td><b>进度:</b></td><td>%11%</td></tr><tr><td><b>优先级:</b></td><td>%12</td></tr><tr><td><b>预算:</b></td><td>%13 元</td></tr><tr><td><b>合同金额:</b></td><td>%14 元</td></tr><tr><td><b>备注:</b></td><td>%15</td></tr></table>").arg(p.projectName).arg(p.projectId).arg(p.projectCode).arg(p.customerName).arg(p.customerContact).arg(p.acceptanceUnit).arg(p.projectLocation).arg(p.startDate).arg(p.endDate).arg(p.status).arg(p.progress).arg(p.priority).arg(p.budget, 0, 'f', 2).arg(p.contractAmount, 0, 'f', 2).arg(p.remarks);
    QMessageBox::information(this, QString::fromUtf8("项目详情"), html);
}

void Frm_ProjectManagement::onUpdateProgress() {
    QModelIndex idx = projectTableView->currentIndex();
    if (!idx.isValid()) return;
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = projectModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    int cur = projectModel->item(srcIdx.row(), 10)->data(Qt::UserRole).toInt();
    bool ok;
    int newP = QInputDialog::getInt(this, QString::fromUtf8("更新进度"), QString::fromUtf8("输入进度 (0-100):"), cur, 0, 100, 5, &ok);
    if (ok) {
        QSqlQuery q(db);
        q.prepare("UPDATE Project_main_table SET progress = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
        q.addBindValue(newP);
        q.addBindValue(dbId);
        if (q.exec()) { 
            loadAllProjects(); 
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("进度已更新"), 2000, window()); 
        } else {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("进度更新失败"), 3000, window());
        }
    }
}

void Frm_ProjectManagement::onUpdateStatus() {
    QModelIndex idx = projectTableView->currentIndex();
    if (!idx.isValid()) return;
    QModelIndex srcIdx = proxyModel->mapToSource(idx);
    int dbId = projectModel->item(srcIdx.row(), 0)->data(Qt::UserRole + 1).toInt();
    QStringList sl = {QString::fromUtf8("未开始"), QString::fromUtf8("进行中"), QString::fromUtf8("已完成"), QString::fromUtf8("已暂停"), QString::fromUtf8("已逾期"), QString::fromUtf8("推迟中"), QString::fromUtf8("已取消")};
    bool ok;
    QString newS = QInputDialog::getItem(this, QString::fromUtf8("更新状态"), QString::fromUtf8("选择状态:"), sl, 0, false, &ok);
    if (ok && !newS.isEmpty()) {
        QSqlQuery q(db);
        q.prepare("UPDATE Project_main_table SET status = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
        q.addBindValue(newS);
        q.addBindValue(dbId);
        if (q.exec()) { 
            loadAllProjects(); 
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("状态已更新"), 2000, window()); 
        } else {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("状态更新失败"), 3000, window());
        }
    }
}

void Frm_ProjectManagement::showProjectTimeline(int row) {
    QModelIndex srcIdx = proxyModel->mapToSource(proxyModel->index(row, 0));
    QString projectId = projectModel->item(srcIdx.row(), 1)->text();
    QString projectName = projectModel->item(srcIdx.row(), 2)->text();
    QList<ProjectTimelineItem> items = getProjectTimeline(projectId);
    if (items.isEmpty()) items = getDefaultTimeline(projectId);
    
    bool isDark = eTheme->isDarkMode();
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString lineColor = isDark ? "#4b5563" : "#d1d5db";
    QString borderColor = isDark ? "#374151" : "#e5e7eb";
    QString dialogBg = isDark ? "#1f1f1f" : "#fdf8e8";  // 淡黄色背景
    
    QDialog *dlg = new QDialog(this);
    dlg->setWindowTitle(QString::fromUtf8("项目流程 - %1").arg(projectName));
    dlg->setMinimumSize(680, 580);
    dlg->resize(750, 650);
    dlg->setStyleSheet(QString("QDialog { background: %1; }").arg(dialogBg));
    
    QVBoxLayout *ml = new QVBoxLayout(dlg);
    ml->setSpacing(16);
    ml->setContentsMargins(32, 28, 32, 24);
    
    // 标题区域
    QHBoxLayout *headerLayout = new QHBoxLayout();
    ElaText *ttl = new ElaText(QString::fromUtf8("项目流程时间线"), dlg);
    ttl->setTextPixelSize(22);
    ttl->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    headerLayout->addWidget(ttl);
    headerLayout->addStretch();
    ElaText *pn = new ElaText(projectName, dlg);
    pn->setStyleSheet(QString("font-size: 14px; color: %1; background: transparent; border: none;").arg(subTextColor));
    headerLayout->addWidget(pn);
    ml->addLayout(headerLayout);
    
    // 分隔线
    QFrame *sep = new QFrame(dlg);
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet(QString("background: %1; border: none;").arg(borderColor));
    sep->setFixedHeight(1);
    ml->addWidget(sep);
    
    QScrollArea *sa = new QScrollArea(dlg);
    sa->setWidgetResizable(true);
    sa->setStyleSheet(QString("QScrollArea { border: none; background: transparent; } QScrollBar:vertical { background: %1; width: 8px; } QScrollBar::handle:vertical { background: %2; border-radius: 4px; }").arg(dialogBg).arg(isDark ? "#555" : "#ccc"));
    QWidget *tw = new QWidget();
    tw->setStyleSheet("background: transparent;");
    QVBoxLayout *tl = new QVBoxLayout(tw);
    tl->setSpacing(0);
    tl->setContentsMargins(20, 20, 20, 20);
    
    for (int i = 0; i < items.size(); i++) {
        const ProjectTimelineItem &it = items[i];
        QFrame *nf = new QFrame(tw);
        nf->setStyleSheet("background: transparent; border: none;");
        QHBoxLayout *nl = new QHBoxLayout(nf);
        nl->setContentsMargins(0, 0, 0, 0);
        nl->setSpacing(20);
        
        // 左侧时间轴
        QFrame *af = new QFrame(nf);
        af->setFixedWidth(40);
        af->setStyleSheet("background: transparent; border: none;");
        QVBoxLayout *al = new QVBoxLayout(af);
        al->setContentsMargins(0, 0, 0, 0);
        al->setSpacing(0);
        if (i > 0) { 
            QFrame *topLine = new QFrame(af); 
            topLine->setFixedSize(2, 16); 
            topLine->setStyleSheet(QString("background: %1; border: none;").arg(lineColor)); 
            al->addWidget(topLine, 0, Qt::AlignHCenter); 
        } else {
            al->addSpacing(16);
        }
        
        // 根据状态设置圆点颜色
        QString dc = lineColor;
        if (it.status == QString::fromUtf8("已完成")) dc = "#22c55e";       // 绿色
        else if (it.status == QString::fromUtf8("进行中")) dc = "#3b82f6";  // 蓝色
        else if (it.status == QString::fromUtf8("已拒绝")) dc = "#ef4444";  // 红色
        else if (it.status == QString::fromUtf8("已延期")) dc = "#a855f7";  // 紫色
        else if (it.status == QString::fromUtf8("已取消")) dc = "#6b7280";  // 灰色
        
        QFrame *dot = new QFrame(af);
        dot->setFixedSize(14, 14);
        dot->setStyleSheet(QString("background: %1; border-radius: 7px; border: none;").arg(dc));
        al->addWidget(dot, 0, Qt::AlignHCenter);
        
        if (i < items.size() - 1) { 
            QFrame *bottomLine = new QFrame(af); 
            bottomLine->setFixedSize(2, 50); 
            bottomLine->setStyleSheet(QString("background: %1; border: none;").arg(lineColor)); 
            al->addWidget(bottomLine, 0, Qt::AlignHCenter); 
        } else {
            al->addSpacing(50);
        }
        nl->addWidget(af);
        
        // 右侧内容区
        QFrame *cf = new QFrame(nf);
        cf->setStyleSheet("background: transparent; border: none;");
        cf->setMinimumHeight(70);
        QVBoxLayout *cl = new QVBoxLayout(cf);
        cl->setContentsMargins(0, 8, 0, 8);
        cl->setSpacing(6);
        
        // 步骤名称和状态
        QHBoxLayout *tr = new QHBoxLayout();
        ElaText *st = new ElaText(it.stepName, cf);
        st->setTextPixelSize(15);
        st->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
        tr->addWidget(st);
        
        // 根据状态设置文字颜色
        QString statusColor = subTextColor;
        if (it.status == QString::fromUtf8("已完成")) statusColor = "#16a34a";       // 深绿
        else if (it.status == QString::fromUtf8("进行中")) statusColor = "#2563eb";  // 深蓝
        else if (it.status == QString::fromUtf8("已拒绝")) statusColor = "#dc2626";  // 深红
        else if (it.status == QString::fromUtf8("已延期")) statusColor = "#9333ea";  // 深紫
        else if (it.status == QString::fromUtf8("已取消")) statusColor = "#4b5563";  // 深灰
        
        ElaText *stt = new ElaText(QString::fromUtf8("[ %1 ]").arg(it.status), cf);
        stt->setStyleSheet(QString("font-size: 13px; color: %1; background: transparent; border: none;").arg(statusColor));
        tr->addWidget(stt);
        tr->addStretch();
        cl->addLayout(tr);
        
        // 日期
        QString ds = it.actualDate.isEmpty() ? it.plannedDate : it.actualDate;
        ElaText *dt = new ElaText(ds.isEmpty() ? QString::fromUtf8("日期待定") : ds, cf);
        dt->setStyleSheet(QString("font-size: 13px; color: %1; background: transparent; border: none;").arg(subTextColor));
        cl->addWidget(dt);
        
        // 负责人
        if (!it.operator_.isEmpty()) { 
            ElaText *op = new ElaText(QString::fromUtf8("负责人: %1").arg(it.operator_), cf);
            op->setStyleSheet(QString("font-size: 12px; color: %1; background: transparent; border: none;").arg(isDark ? "#6b7280" : "#9ca3af"));
            cl->addWidget(op); 
        }
        nl->addWidget(cf, 1);
        tl->addWidget(nf);
    }
    tl->addStretch();
    sa->setWidget(tw);
    ml->addWidget(sa, 1);
    
    // 底部按钮
    QHBoxLayout *fl = new QHBoxLayout();
    fl->setContentsMargins(0, 8, 0, 0);
    ElaPushButton *eb = new ElaPushButton(QString::fromUtf8("编辑流程"), dlg);
    eb->setMinimumWidth(100);
    connect(eb, &ElaPushButton::clicked, [this, dlg, row]() { dlg->close(); showTimelineEditDialog(row); });
    fl->addWidget(eb);
    fl->addStretch();
    ElaPushButton *cb = new ElaPushButton(QString::fromUtf8("关闭"), dlg);
    cb->setMinimumWidth(80);
    connect(cb, &ElaPushButton::clicked, dlg, &QDialog::accept);
    fl->addWidget(cb);
    ml->addLayout(fl);
    
    dlg->exec();
    delete dlg;
}

void Frm_ProjectManagement::showTimelineEditDialog(int row) {
    QModelIndex srcIdx = proxyModel->mapToSource(proxyModel->index(row, 0));
    QString projectId = projectModel->item(srcIdx.row(), 1)->text();
    QString projectName = projectModel->item(srcIdx.row(), 2)->text();
    QList<ProjectTimelineItem> items = getProjectTimeline(projectId);
    if (items.isEmpty()) items = getDefaultTimeline(projectId);
    
    bool isDark = eTheme->isDarkMode();
    QString dialogBg = isDark ? "#1f1f1f" : "#fdf8e8";  // 淡黄色背景
    QString cardBg = isDark ? "#2d2d2d" : "#ffffff";
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = isDark ? "#404040" : "#e5e7eb";
    QString headerBg = isDark ? "#374151" : "#3b82f6";
    QString alternateBg = isDark ? "#262626" : "#f9fafb";
    
    QDialog *dlg = new QDialog(this);
    dlg->setWindowTitle(QString::fromUtf8("编辑项目流程 - %1").arg(projectName));
    dlg->setMinimumSize(950, 680);
    dlg->resize(1050, 780);
    dlg->setStyleSheet(QString("QDialog { background: %1; }").arg(dialogBg));
    
    QVBoxLayout *ml = new QVBoxLayout(dlg);
    ml->setSpacing(20);
    ml->setContentsMargins(28, 28, 28, 28);
    
    // 标题
    ElaText *ttl = new ElaText(QString::fromUtf8("编辑项目流程节点"), dlg);
    ttl->setTextPixelSize(20);
    ttl->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    ml->addWidget(ttl);
    
    // 提示
    ElaText *hint = new ElaText(QString::fromUtf8("提示：双击单元格编辑，状态列使用下拉菜单选择"), dlg);
    hint->setStyleSheet(QString("font-size: 12px; color: %1; background: transparent; border: none;").arg(subTextColor));
    ml->addWidget(hint);
    
    // 使用QTableWidget以便放置控件
    QTableWidget *tb = new QTableWidget(dlg);
    tb->setColumnCount(5);
    tb->setHorizontalHeaderLabels({QString::fromUtf8("步骤名称"), QString::fromUtf8("状态"), QString::fromUtf8("计划日期"), QString::fromUtf8("实际日期"), QString::fromUtf8("负责人")});
    tb->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    tb->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    tb->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    tb->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    tb->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    tb->setColumnWidth(1, 140);  // 状态列加宽
    tb->setColumnWidth(2, 130);
    tb->setColumnWidth(3, 130);
    tb->setColumnWidth(4, 110);
    tb->setAlternatingRowColors(true);
    tb->verticalHeader()->setDefaultSectionSize(50);  // 行高增加
    tb->setSelectionBehavior(QAbstractItemView::SelectRows);
    tb->setStyleSheet(QString(
        "QTableWidget { background: %1; border: 1px solid %2; border-radius: 8px; gridline-color: %2; color: %3; }"
        "QTableWidget::item { padding: 8px; border: none; }"
        "QTableWidget::item:selected { background: #3b82f6; color: white; }"
        "QTableWidget::item:alternate { background: %4; }"
        "QHeaderView::section { background: %5; color: white; font-weight: bold; padding: 10px; border: none; }"
    ).arg(cardBg).arg(borderColor).arg(textColor).arg(alternateBg).arg(headerBg));
    
    // 状态选项列表（新增已取消、已拒绝、已延期）
    QStringList statusOptions = {
        QString::fromUtf8("待开始"), 
        QString::fromUtf8("进行中"), 
        QString::fromUtf8("已完成"),
        QString::fromUtf8("已取消"),
        QString::fromUtf8("已拒绝"),
        QString::fromUtf8("已延期")
    };
    
    // 添加行的函数
    auto addRowToTable = [tb, statusOptions, isDark, textColor, borderColor, cardBg](int rowIdx, const QString &stepName, const QString &status, const QString &plannedDate, const QString &actualDate, const QString &op) {
        tb->insertRow(rowIdx);
        
        // 步骤名称 - 使用ElaLineEdit
        ElaLineEdit *nameEdit = new ElaLineEdit();
        nameEdit->setText(stepName);
        nameEdit->setPlaceholderText(QString::fromUtf8("输入步骤名称"));
        tb->setCellWidget(rowIdx, 0, nameEdit);
        
        // 状态 - 使用ElaComboBox
        ElaComboBox *statusCombo = new ElaComboBox();
        statusCombo->addItems(statusOptions);
        int idx = statusOptions.indexOf(status);
        statusCombo->setCurrentIndex(idx >= 0 ? idx : 0);
        tb->setCellWidget(rowIdx, 1, statusCombo);
        
        // 计划日期 - 使用ElaLineEdit
        ElaLineEdit *plannedEdit = new ElaLineEdit();
        plannedEdit->setText(plannedDate);
        plannedEdit->setPlaceholderText("yyyy-MM-dd");
        tb->setCellWidget(rowIdx, 2, plannedEdit);
        
        // 实际日期 - 使用ElaLineEdit
        ElaLineEdit *actualEdit = new ElaLineEdit();
        actualEdit->setText(actualDate);
        actualEdit->setPlaceholderText("yyyy-MM-dd");
        tb->setCellWidget(rowIdx, 3, actualEdit);
        
        // 负责人 - 使用ElaLineEdit
        ElaLineEdit *opEdit = new ElaLineEdit();
        opEdit->setText(op);
        opEdit->setPlaceholderText(QString::fromUtf8("负责人"));
        tb->setCellWidget(rowIdx, 4, opEdit);
    };
    
    // 填充现有数据
    tb->setRowCount(0);
    for (int i = 0; i < items.size(); i++) {
        const ProjectTimelineItem &it = items[i];
        addRowToTable(i, it.stepName, it.status, it.plannedDate, it.actualDate, it.operator_);
    }
    ml->addWidget(tb, 1);
    
    // 操作按钮行
    QHBoxLayout *actionLayout = new QHBoxLayout();
    
    // 添加节点按钮
    ElaPushButton *addBtn = new ElaPushButton(QString::fromUtf8("+ 添加节点"), dlg);
    addBtn->setMinimumWidth(120);
    addBtn->setFixedHeight(36);
    connect(addBtn, &ElaPushButton::clicked, [tb, addRowToTable]() {
        int newRow = tb->rowCount();
        addRowToTable(newRow, QString::fromUtf8("新步骤"), QString::fromUtf8("待开始"), 
            QDate::currentDate().toString("yyyy-MM-dd"), "", "");
        tb->scrollToBottom();
    });
    actionLayout->addWidget(addBtn);
    
    // 删除选中节点按钮
    ElaPushButton *delBtn = new ElaPushButton(QString::fromUtf8("删除选中"), dlg);
    delBtn->setMinimumWidth(100);
    delBtn->setFixedHeight(36);
    connect(delBtn, &ElaPushButton::clicked, [tb, this]() {
        int currentRow = tb->currentRow();
        if (currentRow >= 0) {
            tb->removeRow(currentRow);
        } else {
            ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("提示"), QString::fromUtf8("请先选择要删除的节点"), 2000, window());
        }
    });
    actionLayout->addWidget(delBtn);
    
    // 重置为默认流程按钮
    ElaPushButton *defaultBtn = new ElaPushButton(QString::fromUtf8("重置为默认"), dlg);
    defaultBtn->setMinimumWidth(120);
    defaultBtn->setFixedHeight(36);
    connect(defaultBtn, &ElaPushButton::clicked, [this, tb, projectId, addRowToTable]() {
        if (QMessageBox::question(this, QString::fromUtf8("确认"), QString::fromUtf8("将清空当前流程并重置为默认流程，确定吗？")) == QMessageBox::Yes) {
            tb->setRowCount(0);
            QList<ProjectTimelineItem> defaultItems = getDefaultTimeline(projectId);
            for (int i = 0; i < defaultItems.size(); i++) {
                const ProjectTimelineItem &it = defaultItems[i];
                addRowToTable(i, it.stepName, it.status, it.plannedDate, it.actualDate, it.operator_);
            }
        }
    });
    actionLayout->addWidget(defaultBtn);
    
    actionLayout->addStretch();
    
    // 状态说明
    ElaText *statusHint = new ElaText(QString::fromUtf8("状态选项：待开始/进行中/已完成/已取消/已拒绝/已延期"), dlg);
    statusHint->setStyleSheet(QString("font-size: 11px; color: %1; background: transparent; border: none;").arg(subTextColor));
    actionLayout->addWidget(statusHint);
    
    ml->addLayout(actionLayout);
    
    // 底部按钮
    QHBoxLayout *bl = new QHBoxLayout();
    bl->addStretch();
    
    ElaPushButton *sv = new ElaPushButton(QString::fromUtf8("保存"), dlg);
    sv->setMinimumWidth(110);
    sv->setFixedHeight(38);
    connect(sv, &ElaPushButton::clicked, [this, dlg, tb, projectId]() {
        if (tb->rowCount() == 0) {
            ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("提示"), QString::fromUtf8("至少需要一个流程节点"), 2000, window());
            return;
        }
        
        if (!db.isOpen()) {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("数据库错误"), QString::fromUtf8("数据库未连接，无法保存"), 3000, window());
            return;
        }
        
        QSqlQuery q(db);
        if (!q.exec(QString("DELETE FROM Project_timeline_table WHERE project_id = '%1'").arg(projectId))) {
            ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("清除旧流程失败"), 3000, window());
            return;
        }
        
        bool allSuccess = true;
        for (int i = 0; i < tb->rowCount(); i++) {
            ElaLineEdit *nameEdit = qobject_cast<ElaLineEdit*>(tb->cellWidget(i, 0));
            ElaComboBox *statusCombo = qobject_cast<ElaComboBox*>(tb->cellWidget(i, 1));
            ElaLineEdit *plannedEdit = qobject_cast<ElaLineEdit*>(tb->cellWidget(i, 2));
            ElaLineEdit *actualEdit = qobject_cast<ElaLineEdit*>(tb->cellWidget(i, 3));
            ElaLineEdit *opEdit = qobject_cast<ElaLineEdit*>(tb->cellWidget(i, 4));
            
            QString sn = nameEdit ? nameEdit->text().trimmed() : "";
            if (sn.isEmpty()) sn = QString::fromUtf8("步骤 %1").arg(i + 1);
            QString status = statusCombo ? statusCombo->currentText() : QString::fromUtf8("待开始");
            QString plannedDate = plannedEdit ? plannedEdit->text().trimmed() : "";
            QString actualDate = actualEdit ? actualEdit->text().trimmed() : "";
            QString op = opEdit ? opEdit->text().trimmed() : "";
            
            q.prepare("INSERT INTO Project_timeline_table (project_id, step_name, step_order, status, planned_date, actual_date, operator) VALUES (?, ?, ?, ?, ?, ?, ?)");
            q.addBindValue(projectId);
            q.addBindValue(sn);
            q.addBindValue(i + 1);
            q.addBindValue(status);
            q.addBindValue(plannedDate);
            q.addBindValue(actualDate);
            q.addBindValue(op);
            if (!q.exec()) allSuccess = false;
        }
        
        if (allSuccess) {
            ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("流程已保存"), 2000, window());
        } else {
            ElaMessageBar::warning(ElaMessageBarType::TopRight, QString::fromUtf8("警告"), QString::fromUtf8("部分流程节点保存失败"), 3000, window());
        }
        dlg->accept();
    });
    bl->addWidget(sv);
    
    ElaPushButton *cn = new ElaPushButton(QString::fromUtf8("取消"), dlg);
    cn->setMinimumWidth(90);
    cn->setFixedHeight(38);
    connect(cn, &ElaPushButton::clicked, dlg, &QDialog::reject);
    bl->addWidget(cn);
    ml->addLayout(bl);
    
    dlg->exec();
    delete dlg;
}

QList<ProjectTimelineItem> Frm_ProjectManagement::getProjectTimeline(const QString &projectId) {
    QList<ProjectTimelineItem> items;
    if (!db.isOpen()) return items;
    QSqlQuery q(db);
    q.prepare("SELECT id, step_name, step_order, status, planned_date, actual_date, description, operator FROM Project_timeline_table WHERE project_id = ? ORDER BY step_order ASC");
    q.addBindValue(projectId);
    if (q.exec()) {
        while (q.next()) {
            ProjectTimelineItem it;
            it.id = q.value(0).toInt();
            it.projectId = projectId;
            it.stepName = q.value(1).toString();
            it.stepOrder = q.value(2).toInt();
            it.status = q.value(3).toString();
            it.plannedDate = q.value(4).toString();
            it.actualDate = q.value(5).toString();
            it.description = q.value(6).toString();
            it.operator_ = q.value(7).toString();
            items.append(it);
        }
    }
    return items;
}

QList<ProjectTimelineItem> Frm_ProjectManagement::getDefaultTimeline(const QString &projectId) {
    Q_UNUSED(projectId)
    QList<ProjectTimelineItem> items;
    QStringList ds = {QString::fromUtf8("项目立项"), QString::fromUtf8("需求分析"), QString::fromUtf8("方案设计"), QString::fromUtf8("技术评审"), QString::fromUtf8("开发实施"), QString::fromUtf8("内部测试"), QString::fromUtf8("客户验收"), QString::fromUtf8("项目交付"), QString::fromUtf8("售后服务")};
    for (int i = 0; i < ds.size(); i++) { ProjectTimelineItem it; it.stepName = ds[i]; it.stepOrder = i + 1; it.status = QString::fromUtf8("待开始"); items.append(it); }
    return items;
}

void Frm_ProjectManagement::onShowStatistics() {
    bool isDark = eTheme->isDarkMode();
    QString dialogBg = isDark ? "#1f1f1f" : "#fdf8e8";
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    
    QDialog *dlg = new QDialog(this);
    dlg->setWindowTitle(QString::fromUtf8("项目统计"));
    dlg->resize(660, 560);
    dlg->setStyleSheet(QString("QDialog { background: %1; }").arg(dialogBg));
    
    QVBoxLayout *l = new QVBoxLayout(dlg);
    QTextBrowser *b = new QTextBrowser(dlg);
    b->setHtml(generateStatisticsHTML(isDark));
    b->setStyleSheet(QString("QTextBrowser { border: none; background: transparent; color: %1; }").arg(textColor));
    l->addWidget(b);
    ElaPushButton *cb = new ElaPushButton(QString::fromUtf8("关闭"), dlg);
    connect(cb, &ElaPushButton::clicked, dlg, &QDialog::accept);
    l->addWidget(cb, 0, Qt::AlignRight);
    dlg->exec();
    delete dlg;
}

QString Frm_ProjectManagement::generateStatisticsHTML(bool isDark) {
    QString bgColor = isDark ? "#1f1f1f" : "#f8fafc";
    QString cardBg = isDark ? "#2d2d2d" : "white";
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = isDark ? "#404040" : "#e5e7eb";
    QString headerBg = isDark ? "#374151" : "#3b82f6";
    QString hoverBg = isDark ? "#374151" : "#f1f5f9";
    
    QString html = QString("<html><head><style>"
        "body { font-family: Microsoft YaHei, sans-serif; padding: 30px; background: %1; color: %2; }"
        "h1 { color: #3b82f6; margin-bottom: 10px; }"
        "h2 { color: %2; margin-top: 30px; margin-bottom: 15px; border-left: 4px solid #3b82f6; padding-left: 12px; }"
        "table { border-collapse: collapse; width: 100%%; margin-bottom: 25px; background: %3; border-radius: 8px; overflow: hidden; border: 1px solid %4; }"
        "th { background: %5; color: white; padding: 14px; text-align: left; }"
        "td { padding: 12px 14px; border-bottom: 1px solid %4; color: %2; }"
        "tr:hover { background: %6; }"
        ".summary-card { display: inline-block; background: %3; padding: 20px 30px; margin: 10px; border-radius: 10px; text-align: center; box-shadow: 0 2px 8px rgba(0,0,0,0.1); border: 1px solid %4; }"
        ".card-value { font-size: 32px; font-weight: bold; color: #3b82f6; }"
        ".card-label { color: %7; margin-top: 5px; }"
        ".highlight { color: #ef4444; font-weight: bold; }"
        ".green { color: #22c55e; }"
        ".blue { color: #3b82f6; }"
        ".orange { color: #f59e0b; }"
        ".red { color: #ef4444; }"
        "</style></head><body>").arg(bgColor).arg(textColor).arg(cardBg).arg(borderColor).arg(headerBg).arg(hoverBg).arg(subTextColor);
    
    html += "<h1>项目管理统计报表</h1>";
    html += QString("<p style='color:%1;margin-bottom:30px;'>报表生成时间: %2</p>").arg(subTextColor).arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    
    if (db.isOpen()) {
        QSqlQuery q(db);
        
        // 汇总统计
        int total = 0, ongoing = 0, completed = 0, notStarted = 0, overdue = 0, paused = 0;
        double totalBudget = 0, totalContract = 0, totalReceived = 0;
        
        q.exec("SELECT COUNT(*) FROM Project_main_table WHERE is_deleted = 0");
        if (q.next()) total = q.value(0).toInt();
        
        q.exec("SELECT status, COUNT(*) FROM Project_main_table WHERE is_deleted = 0 GROUP BY status");
        while (q.next()) {
            QString s = q.value(0).toString();
            int c = q.value(1).toInt();
            if (s == QString::fromUtf8("进行中")) ongoing = c;
            else if (s == QString::fromUtf8("已完成")) completed = c;
            else if (s == QString::fromUtf8("未开始")) notStarted = c;
            else if (s == QString::fromUtf8("已逾期")) overdue = c;
            else if (s == QString::fromUtf8("已暂停")) paused = c;
        }
        
        q.exec("SELECT SUM(budget), SUM(contract_amount), SUM(payment_received) FROM Project_main_table WHERE is_deleted = 0");
        if (q.next()) {
            totalBudget = q.value(0).toDouble();
            totalContract = q.value(1).toDouble();
            totalReceived = q.value(2).toDouble();
        }
        
        // 概览卡片
        html += "<h2>项目概览</h2><div style='margin-bottom:30px;'>";
        html += QString("<div class='summary-card'><div class='card-value blue'>%1</div><div class='card-label'>项目总数</div></div>").arg(total);
        html += QString("<div class='summary-card'><div class='card-value green'>%1</div><div class='card-label'>进行中</div></div>").arg(ongoing);
        html += QString("<div class='summary-card'><div class='card-value blue'>%1</div><div class='card-label'>已完成</div></div>").arg(completed);
        html += QString("<div class='summary-card'><div class='card-value red'>%1</div><div class='card-label'>已逾期</div></div>").arg(overdue);
        html += "</div>";
        
        // 财务统计
        html += "<h2>财务统计</h2><table><tr><th>统计项</th><th style='text-align:right;'>金额(万元)</th></tr>";
        html += QString("<tr><td>项目预算总额</td><td style='text-align:right;font-weight:bold;'>%1</td></tr>").arg(totalBudget / 10000, 0, 'f', 2);
        html += QString("<tr><td>合同金额总额</td><td style='text-align:right;font-weight:bold;'>%1</td></tr>").arg(totalContract / 10000, 0, 'f', 2);
        html += QString("<tr><td>已收款总额</td><td style='text-align:right;font-weight:bold;color:#22c55e;'>%1</td></tr>").arg(totalReceived / 10000, 0, 'f', 2);
        html += QString("<tr><td>待收款总额</td><td style='text-align:right;font-weight:bold;color:#f59e0b;'>%1</td></tr>").arg((totalContract - totalReceived) / 10000, 0, 'f', 2);
        html += "</table>";
        
        // 按状态统计
        html += "<h2>按状态统计</h2><table><tr><th>状态</th><th style='text-align:center;'>项目数</th><th style='text-align:right;'>占比</th></tr>";
        q.exec("SELECT status, COUNT(*) FROM Project_main_table WHERE is_deleted = 0 GROUP BY status ORDER BY COUNT(*) DESC");
        while (q.next()) {
            QString s = q.value(0).toString();
            int c = q.value(1).toInt();
            double pct = total > 0 ? (c * 100.0 / total) : 0;
            QString cls = (s == QString::fromUtf8("已逾期")) ? " class='red'" : (s == QString::fromUtf8("进行中")) ? " class='green'" : "";
            html += QString("<tr><td%3>%1</td><td style='text-align:center;font-weight:bold;'>%2</td><td style='text-align:right;'>%4%</td></tr>").arg(s).arg(c).arg(cls).arg(pct, 0, 'f', 1);
        }
        html += "</table>";
        
        // 按优先级统计
        html += "<h2>按优先级统计</h2><table><tr><th>优先级</th><th style='text-align:center;'>项目数</th><th style='text-align:right;'>占比</th></tr>";
        q.exec("SELECT priority, COUNT(*) FROM Project_main_table WHERE is_deleted = 0 GROUP BY priority ORDER BY CASE priority WHEN '紧急' THEN 1 WHEN '高' THEN 2 WHEN '普通' THEN 3 WHEN '低' THEN 4 END");
        while (q.next()) {
            QString p = q.value(0).toString();
            int c = q.value(1).toInt();
            double pct = total > 0 ? (c * 100.0 / total) : 0;
            QString cls = (p == QString::fromUtf8("紧急")) ? " class='red'" : "";
            html += QString("<tr><td%3>%1</td><td style='text-align:center;font-weight:bold;'>%2</td><td style='text-align:right;'>%4%</td></tr>").arg(p).arg(c).arg(cls).arg(pct, 0, 'f', 1);
        }
        html += "</table>";
        
        // 按客户统计
        html += "<h2>按客户统计 (Top 10)</h2><table><tr><th>客户名称</th><th style='text-align:center;'>项目数</th><th style='text-align:right;'>合同金额(万)</th></tr>";
        q.exec("SELECT customer_name, COUNT(*), SUM(contract_amount) FROM Project_main_table WHERE is_deleted = 0 AND customer_name IS NOT NULL AND customer_name != '' GROUP BY customer_name ORDER BY COUNT(*) DESC LIMIT 10");
        while (q.next()) {
            html += QString("<tr><td>%1</td><td style='text-align:center;'>%2</td><td style='text-align:right;'>%3</td></tr>")
                .arg(q.value(0).toString()).arg(q.value(1).toInt()).arg(q.value(2).toDouble() / 10000, 0, 'f', 2);
        }
        html += "</table>";
        
        // 按项目经理统计
        html += "<h2>按项目经理统计</h2><table><tr><th>项目经理</th><th style='text-align:center;'>负责项目数</th><th style='text-align:center;'>进行中</th><th style='text-align:center;'>已完成</th></tr>";
        q.exec("SELECT project_manager, COUNT(*), SUM(CASE WHEN status='进行中' THEN 1 ELSE 0 END), SUM(CASE WHEN status='已完成' THEN 1 ELSE 0 END) FROM Project_main_table WHERE is_deleted = 0 AND project_manager IS NOT NULL AND project_manager != '' GROUP BY project_manager ORDER BY COUNT(*) DESC");
        while (q.next()) {
            html += QString("<tr><td>%1</td><td style='text-align:center;'>%2</td><td style='text-align:center;color:#22c55e;'>%3</td><td style='text-align:center;color:#3b82f6;'>%4</td></tr>")
                .arg(q.value(0).toString()).arg(q.value(1).toInt()).arg(q.value(2).toInt()).arg(q.value(3).toInt());
        }
        html += "</table>";
        
        // 进度分布
        html += "<h2>进度分布</h2><table><tr><th>进度区间</th><th style='text-align:center;'>项目数</th></tr>";
        q.exec("SELECT CASE WHEN progress = 0 THEN '0% (未开始)' WHEN progress < 30 THEN '1-29%' WHEN progress < 60 THEN '30-59%' WHEN progress < 100 THEN '60-99%' ELSE '100% (完成)' END AS range, COUNT(*) FROM Project_main_table WHERE is_deleted = 0 GROUP BY range ORDER BY MIN(progress)");
        while (q.next()) {
            html += QString("<tr><td>%1</td><td style='text-align:center;font-weight:bold;'>%2</td></tr>").arg(q.value(0).toString()).arg(q.value(1).toInt());
        }
        html += "</table>";
        
        // 近期项目（即将到期）
        html += "<h2>即将到期项目 (30天内)</h2><table><tr><th>项目名称</th><th>客户</th><th style='text-align:center;'>结束日期</th><th style='text-align:center;'>剩余天数</th><th style='text-align:center;'>进度</th></tr>";
        q.exec("SELECT project_name, customer_name, end_date, julianday(end_date) - julianday('now'), progress FROM Project_main_table WHERE is_deleted = 0 AND status != '已完成' AND julianday(end_date) - julianday('now') BETWEEN 0 AND 30 ORDER BY end_date LIMIT 10");
        while (q.next()) {
            int days = q.value(3).toInt();
            QString cls = days <= 7 ? " class='red'" : days <= 14 ? " class='orange'" : "";
            html += QString("<tr><td>%1</td><td>%2</td><td style='text-align:center;'>%3</td><td style='text-align:center;'%5>%4天</td><td style='text-align:center;'>%6%</td></tr>")
                .arg(q.value(0).toString()).arg(q.value(1).toString()).arg(q.value(2).toString()).arg(days).arg(cls).arg(q.value(4).toInt());
        }
        html += "</table>";
    }
    
    html += "<p style='margin-top:40px;color:#9ca3af;text-align:center;'>--- 报表结束 ---</p></body></html>";
    return html;
}

bool Frm_ProjectManagement::insertProject(const ProjectInfo &p) {
    if (!db.isOpen()) return false;
    QSqlQuery q(db);
    q.prepare("INSERT INTO Project_main_table (project_id, project_name, project_code, project_description, customer_name, contact_person, contact_phone, acceptance_unit, project_location, start_date, end_date, status, progress, priority, budget, actual_cost, contract_amount, payment_received, category_name, project_manager, team_members, tags, remarks, create_time, update_time) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, CURRENT_TIMESTAMP, CURRENT_TIMESTAMP)");
    q.addBindValue(p.projectId); q.addBindValue(p.projectName); q.addBindValue(p.projectCode); q.addBindValue(p.projectDescription); q.addBindValue(p.customerName); q.addBindValue(p.customerContact); q.addBindValue(p.contactPhone); q.addBindValue(p.acceptanceUnit); q.addBindValue(p.projectLocation); q.addBindValue(p.startDate); q.addBindValue(p.endDate); q.addBindValue(p.status.isEmpty() ? QString::fromUtf8("未开始") : p.status); q.addBindValue(p.progress); q.addBindValue(p.priority.isEmpty() ? QString::fromUtf8("普通") : p.priority); q.addBindValue(p.budget); q.addBindValue(p.actualCost); q.addBindValue(p.contractAmount); q.addBindValue(p.paymentReceived); q.addBindValue(p.categoryName); q.addBindValue(p.projectManager); q.addBindValue(p.teamMembers); q.addBindValue(p.tags); q.addBindValue(p.remarks);
    return q.exec();
}

bool Frm_ProjectManagement::updateProject(const ProjectInfo &p) {
    if (!db.isOpen() || p.id <= 0) return false;
    QSqlQuery q(db);
    q.prepare("UPDATE Project_main_table SET project_name = ?, project_code = ?, project_description = ?, customer_name = ?, contact_person = ?, contact_phone = ?, acceptance_unit = ?, project_location = ?, start_date = ?, end_date = ?, status = ?, progress = ?, priority = ?, budget = ?, actual_cost = ?, contract_amount = ?, payment_received = ?, category_name = ?, project_manager = ?, team_members = ?, tags = ?, remarks = ?, update_time = CURRENT_TIMESTAMP WHERE id = ?");
    q.addBindValue(p.projectName); q.addBindValue(p.projectCode); q.addBindValue(p.projectDescription); q.addBindValue(p.customerName); q.addBindValue(p.customerContact); q.addBindValue(p.contactPhone); q.addBindValue(p.acceptanceUnit); q.addBindValue(p.projectLocation); q.addBindValue(p.startDate); q.addBindValue(p.endDate); q.addBindValue(p.status); q.addBindValue(p.progress); q.addBindValue(p.priority); q.addBindValue(p.budget); q.addBindValue(p.actualCost); q.addBindValue(p.contractAmount); q.addBindValue(p.paymentReceived); q.addBindValue(p.categoryName); q.addBindValue(p.projectManager); q.addBindValue(p.teamMembers); q.addBindValue(p.tags); q.addBindValue(p.remarks); q.addBindValue(p.id);
    return q.exec();
}

bool Frm_ProjectManagement::deleteProject(int id) {
    if (!db.isOpen() || id <= 0) return false;
    QSqlQuery q(db);
    q.prepare("UPDATE Project_main_table SET is_deleted = 1, update_time = CURRENT_TIMESTAMP WHERE id = ?");
    q.addBindValue(id);
    return q.exec();
}

QString Frm_ProjectManagement::generateProjectId() {
    QString year = QDate::currentDate().toString("yyyy");
    int seq = 1;
    if (db.isOpen()) {
        QSqlQuery q(db);
        q.exec(QString("SELECT MAX(CAST(SUBSTR(project_id, 8) AS INTEGER)) FROM Project_main_table WHERE project_id LIKE 'PRJ%1%%'").arg(year));
        if (q.next() && !q.value(0).isNull()) seq = q.value(0).toInt() + 1;
    }
    return QString("PRJ%1%2").arg(year).arg(seq, 3, 10, QChar('0'));
}

ProjectInfo Frm_ProjectManagement::getProjectFromDatabase(int id) {
    ProjectInfo p;
    p.id = -1;
    if (!db.isOpen() || id <= 0) return p;
    QSqlQuery q(db);
    q.prepare("SELECT id, project_id, project_name, project_code, project_description, customer_name, contact_person, contact_phone, acceptance_unit, project_location, start_date, end_date, status, progress, priority, budget, actual_cost, contract_amount, payment_received, category_name, project_manager, team_members, tags, remarks FROM Project_main_table WHERE id = ?");
    q.addBindValue(id);
    if (q.exec() && q.next()) {
        p.id = q.value(0).toInt(); p.projectId = q.value(1).toString(); p.projectName = q.value(2).toString(); p.projectCode = q.value(3).toString(); p.projectDescription = q.value(4).toString(); p.customerName = q.value(5).toString(); p.customerContact = q.value(6).toString(); p.contactPhone = q.value(7).toString(); p.acceptanceUnit = q.value(8).toString(); p.projectLocation = q.value(9).toString(); p.startDate = q.value(10).toString(); p.endDate = q.value(11).toString(); p.status = q.value(12).toString(); p.progress = q.value(13).toInt(); p.priority = q.value(14).toString(); p.budget = q.value(15).toDouble(); p.actualCost = q.value(16).toDouble(); p.contractAmount = q.value(17).toDouble(); p.paymentReceived = q.value(18).toDouble(); p.categoryName = q.value(19).toString(); p.projectManager = q.value(20).toString(); p.teamMembers = q.value(21).toString(); p.tags = q.value(22).toString(); p.remarks = q.value(23).toString();
    }
    return p;
}

// ==================== 导出Excel ====================
void Frm_ProjectManagement::onExportExcelClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, QString::fromUtf8("导出Excel"), 
        QDir::homePath() + QString::fromUtf8("/项目清单_%1.xlsx").arg(QDate::currentDate().toString("yyyyMMdd")),
        "Excel Files (*.xlsx)");
    if (fileName.isEmpty()) return;
    
    if (exportToExcel(fileName)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("导出Excel成功"), 2000, window());
        QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(fileName).absolutePath()));
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("导出Excel失败"), 3000, window());
    }
}

bool Frm_ProjectManagement::exportToExcel(const QString &fileName) {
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
    headerFormat.setPatternBackgroundColor(QColor("#3b82f6"));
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
    
    QXlsx::Format numFormat = dataFormat;
    numFormat.setHorizontalAlignment(QXlsx::Format::AlignRight);
    numFormat.setNumberFormat("#,##0.00");
    
    // 标题
    xlsx.mergeCells("A1:P1");
    xlsx.write("A1", QString::fromUtf8("项目清单报表"), titleFormat);
    xlsx.setRowHeight(1, 30);
    
    // 生成时间
    QXlsx::Format timeFormat;
    timeFormat.setFontSize(10);
    timeFormat.setFontColor(QColor("#6b7280"));
    timeFormat.setHorizontalAlignment(QXlsx::Format::AlignHCenter);
    xlsx.mergeCells("A2:P2");
    xlsx.write("A2", QString::fromUtf8("生成时间: %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")), timeFormat);
    
    // 表头
    QStringList headers = {QString::fromUtf8("序号"), QString::fromUtf8("项目ID"), QString::fromUtf8("项目名称"), QString::fromUtf8("项目编号"), 
        QString::fromUtf8("客户名称"), QString::fromUtf8("项目客户名"), QString::fromUtf8("验收单位"), QString::fromUtf8("项目地点"),
        QString::fromUtf8("开始日期"), QString::fromUtf8("结束日期"), QString::fromUtf8("预算(万)"), QString::fromUtf8("合同额(万)"),
        QString::fromUtf8("进度(%)"), QString::fromUtf8("状态"), QString::fromUtf8("优先级"), QString::fromUtf8("项目经理")};
    for (int c = 0; c < headers.size(); ++c) {
        xlsx.write(4, c + 1, headers[c], headerFormat);
    }
    xlsx.setRowHeight(4, 25);
    
    // 设置列宽
    QList<int> widths = {6, 14, 28, 14, 18, 12, 18, 12, 12, 12, 10, 10, 8, 10, 8, 10};
    for (int i = 0; i < widths.size(); ++i) xlsx.setColumnWidth(i + 1, widths[i]);
    
    // 写入数据
    int rowCount = proxyModel->rowCount();
    for (int i = 0; i < rowCount; ++i) {
        int r = proxyModel->mapToSource(proxyModel->index(i, 0)).row();
        int excelRow = i + 5;
        
        xlsx.write(excelRow, 1, i + 1, centerFormat);
        xlsx.write(excelRow, 2, projectModel->item(r, 1)->text(), dataFormat);
        xlsx.write(excelRow, 3, projectModel->item(r, 2)->text(), dataFormat);
        xlsx.write(excelRow, 4, projectModel->item(r, 3)->text(), dataFormat);
        xlsx.write(excelRow, 5, projectModel->item(r, 4)->text(), dataFormat);
        xlsx.write(excelRow, 6, projectModel->item(r, 13)->text(), dataFormat);
        xlsx.write(excelRow, 7, projectModel->item(r, 14)->text(), dataFormat);
        xlsx.write(excelRow, 8, projectModel->item(r, 5)->text(), dataFormat);
        xlsx.write(excelRow, 9, projectModel->item(r, 6)->text(), centerFormat);
        xlsx.write(excelRow, 10, projectModel->item(r, 7)->text(), centerFormat);
        xlsx.write(excelRow, 11, projectModel->item(r, 8)->text().toDouble(), numFormat);
        xlsx.write(excelRow, 12, projectModel->item(r, 9)->text().toDouble(), numFormat);
        xlsx.write(excelRow, 13, projectModel->item(r, 10)->data(Qt::UserRole).toInt(), centerFormat);
        xlsx.write(excelRow, 14, projectModel->item(r, 11)->text(), centerFormat);
        xlsx.write(excelRow, 15, projectModel->item(r, 12)->text(), centerFormat);
        xlsx.write(excelRow, 16, projectModel->item(r, 15)->text(), dataFormat);
        
        xlsx.setRowHeight(excelRow, 22);
    }
    
    return xlsx.saveAs(fileName);
}

// ==================== 导出PDF ====================
void Frm_ProjectManagement::onExportPDFClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, QString::fromUtf8("导出PDF"), 
        QDir::homePath() + QString::fromUtf8("/项目清单_%1.pdf").arg(QDate::currentDate().toString("yyyyMMdd")),
        "PDF Files (*.pdf)");
    if (fileName.isEmpty()) return;
    
    if (exportToPDF(fileName)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("导出PDF成功"), 2000, window());
        QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("导出PDF失败"), 3000, window());
    }
}

bool Frm_ProjectManagement::exportToPDF(const QString &fileName) {
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Landscape);
    
    QString html = "<html><head><style>"
        "body { font-family: Microsoft YaHei, sans-serif; }"
        "h1 { color: #1e40af; text-align: center; margin-bottom: 10px; }"
        "table { border-collapse: collapse; width: 100%; font-size: 9pt; }"
        "th { background: #3b82f6; color: white; padding: 8px; text-align: left; }"
        "td { padding: 6px 8px; border: 1px solid #e5e7eb; }"
        "tr:nth-child(even) { background: #f9fafb; }"
        ".info { color: #6b7280; text-align: center; margin-bottom: 15px; }"
        "</style></head><body>";
    
    html += QString::fromUtf8("<h1>项目清单报表</h1>");
    html += QString::fromUtf8("<p class='info'>生成时间: %1 | 共 %2 条记录</p>").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm")).arg(proxyModel->rowCount());
    
    html += "<table><tr><th>序号</th><th>项目名称</th><th>客户名称</th><th>开始日期</th><th>结束日期</th><th>预算(万)</th><th>合同(万)</th><th>进度</th><th>状态</th><th>优先级</th><th>项目经理</th></tr>";
    
    for (int i = 0; i < proxyModel->rowCount(); ++i) {
        int r = proxyModel->mapToSource(proxyModel->index(i, 0)).row();
        html += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td><td>%8%</td><td>%9</td><td>%10</td><td>%11</td></tr>")
            .arg(i + 1)
            .arg(projectModel->item(r, 2)->text())
            .arg(projectModel->item(r, 4)->text())
            .arg(projectModel->item(r, 6)->text())
            .arg(projectModel->item(r, 7)->text())
            .arg(projectModel->item(r, 8)->text())
            .arg(projectModel->item(r, 9)->text())
            .arg(projectModel->item(r, 10)->data(Qt::UserRole).toInt())
            .arg(projectModel->item(r, 11)->text())
            .arg(projectModel->item(r, 12)->text())
            .arg(projectModel->item(r, 15)->text());
    }
    html += "</table></body></html>";
    
    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);
    return true;
}

// ==================== 导入Excel ====================
void Frm_ProjectManagement::onImportExcelClicked() {
    QString fileName = QFileDialog::getOpenFileName(this, QString::fromUtf8("导入Excel"), 
        QDir::homePath(), "Excel Files (*.xlsx)");
    if (fileName.isEmpty()) return;
    
    if (importFromExcel(fileName)) {
        loadAllProjects();
        ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("导入成功"), 2000, window());
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, QString::fromUtf8("错误"), QString::fromUtf8("导入失败，请检查文件格式"), 3000, window());
    }
}

bool Frm_ProjectManagement::importFromExcel(const QString &fileName) {
    QXlsx::Document xlsx(fileName);
    if (!xlsx.load()) return false;
    
    int imported = 0, skipped = 0;
    
    // 从第3行开始读取数据(第1行标题，第2行表头)
    for (int row = 3; row <= xlsx.dimension().lastRow(); ++row) {
        QString projectName = xlsx.read(row, 1).toString().trimmed();
        if (projectName.isEmpty()) continue;
        
        ProjectInfo p;
        p.projectId = generateProjectId();
        p.projectName = projectName;
        p.projectCode = xlsx.read(row, 2).toString().trimmed();
        p.customerName = xlsx.read(row, 3).toString().trimmed();
        p.customerContact = xlsx.read(row, 4).toString().trimmed();
        p.acceptanceUnit = xlsx.read(row, 5).toString().trimmed();
        p.projectLocation = xlsx.read(row, 6).toString().trimmed();
        
        QVariant startVar = xlsx.read(row, 7);
        QVariant endVar = xlsx.read(row, 8);
        p.startDate = startVar.toDate().isValid() ? startVar.toDate().toString("yyyy-MM-dd") : startVar.toString();
        p.endDate = endVar.toDate().isValid() ? endVar.toDate().toString("yyyy-MM-dd") : endVar.toString();
        
        p.budget = xlsx.read(row, 9).toDouble() * 10000;  // 万元转元
        p.contractAmount = xlsx.read(row, 10).toDouble() * 10000;
        p.progress = xlsx.read(row, 11).toInt();
        p.status = xlsx.read(row, 12).toString().trimmed();
        if (p.status.isEmpty()) p.status = QString::fromUtf8("未开始");
        p.priority = xlsx.read(row, 13).toString().trimmed();
        if (p.priority.isEmpty()) p.priority = QString::fromUtf8("普通");
        p.projectManager = xlsx.read(row, 14).toString().trimmed();
        p.remarks = xlsx.read(row, 15).toString().trimmed();
        
        if (insertProject(p)) imported++;
        else skipped++;
    }
    
    qDebug() << QString::fromUtf8("导入完成: 成功 %1 条, 跳过 %2 条").arg(imported).arg(skipped);
    return imported > 0;
}

// ==================== 下载导入模板 ====================
void Frm_ProjectManagement::onDownloadTemplateClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, QString::fromUtf8("保存导入模板"), 
        QDir::homePath() + QString::fromUtf8("/项目导入模板.xlsx"),
        "Excel Files (*.xlsx)");
    if (fileName.isEmpty()) return;
    
    generateImportTemplate(fileName);
    ElaMessageBar::success(ElaMessageBarType::TopRight, QString::fromUtf8("成功"), QString::fromUtf8("模板已保存"), 2000, window());
    QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
}

void Frm_ProjectManagement::generateImportTemplate(const QString &fileName) {
    QXlsx::Document xlsx;
    
    // 标题格式
    QXlsx::Format titleFormat;
    titleFormat.setFontBold(true);
    titleFormat.setFontSize(16);
    titleFormat.setFontColor(QColor("#1e40af"));
    
    // 表头格式
    QXlsx::Format headerFormat;
    headerFormat.setFontBold(true);
    headerFormat.setFontSize(11);
    headerFormat.setPatternBackgroundColor(QColor("#3b82f6"));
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
    xlsx.mergeCells("A1:O1");
    xlsx.write("A1", QString::fromUtf8("项目批量导入模板 - 请按照格式填写数据"), titleFormat);
    xlsx.setRowHeight(1, 28);
    
    // 表头
    QStringList headers = {
        QString::fromUtf8("项目名称*"), QString::fromUtf8("项目编号"), QString::fromUtf8("客户名称"), 
        QString::fromUtf8("项目客户名"), QString::fromUtf8("验收单位"), QString::fromUtf8("项目地点"),
        QString::fromUtf8("开始日期"), QString::fromUtf8("结束日期"), QString::fromUtf8("预算(万元)"),
        QString::fromUtf8("合同额(万元)"), QString::fromUtf8("进度(0-100)"), QString::fromUtf8("状态"),
        QString::fromUtf8("优先级"), QString::fromUtf8("项目经理"), QString::fromUtf8("备注")
    };
    for (int c = 0; c < headers.size(); ++c) {
        xlsx.write(2, c + 1, headers[c], headerFormat);
        xlsx.setColumnWidth(c + 1, c == 0 ? 25 : c == 14 ? 20 : 14);
    }
    
    // 示例数据
    xlsx.write(3, 1, QString::fromUtf8("示例项目-数据采集系统"), exampleFormat);
    xlsx.write(3, 2, "PRJ-DEMO-001", exampleFormat);
    xlsx.write(3, 3, QString::fromUtf8("示例客户公司"), exampleFormat);
    xlsx.write(3, 4, QString::fromUtf8("张工"), exampleFormat);
    xlsx.write(3, 5, QString::fromUtf8("质量检测中心"), exampleFormat);
    xlsx.write(3, 6, QString::fromUtf8("北京市"), exampleFormat);
    xlsx.write(3, 7, QDate::currentDate().toString("yyyy-MM-dd"), exampleFormat);
    xlsx.write(3, 8, QDate::currentDate().addMonths(3).toString("yyyy-MM-dd"), exampleFormat);
    xlsx.write(3, 9, 100.00, exampleFormat);
    xlsx.write(3, 10, 120.00, exampleFormat);
    xlsx.write(3, 11, 30, exampleFormat);
    xlsx.write(3, 12, QString::fromUtf8("进行中"), exampleFormat);
    xlsx.write(3, 13, QString::fromUtf8("普通"), exampleFormat);
    xlsx.write(3, 14, QString::fromUtf8("李明"), exampleFormat);
    xlsx.write(3, 15, QString::fromUtf8("示例备注"), exampleFormat);
    
    // 说明
    xlsx.write(5, 1, QString::fromUtf8("填写说明:"), noteFormat);
    xlsx.write(6, 1, QString::fromUtf8("1. 带*号为必填项"), noteFormat);
    xlsx.write(7, 1, QString::fromUtf8("2. 日期格式: yyyy-MM-dd (如2024-01-15)"), noteFormat);
    xlsx.write(8, 1, QString::fromUtf8("3. 状态可选: 未开始/进行中/已完成/已暂停/已逾期/推迟中/已取消"), noteFormat);
    xlsx.write(9, 1, QString::fromUtf8("4. 优先级可选: 低/普通/高/紧急"), noteFormat);
    xlsx.write(10, 1, QString::fromUtf8("5. 金额单位为万元，进度为0-100的整数"), noteFormat);
    xlsx.write(11, 1, QString::fromUtf8("6. 请从第3行开始填写数据，删除示例行"), noteFormat);
    
    xlsx.saveAs(fileName);
}
