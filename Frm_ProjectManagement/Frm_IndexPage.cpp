#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file Frm_IndexPage.cpp
 * @brief 首页主界面实现 - MVC架构组装层
 * 
 * 本文件负责：
 * 1. 创建和初始化MVC各层组件
 * 2. 设置界面布局
 * 3. 建立组件间的连接
 * 4. 处理主题切换
 */

#include "Frm_IndexPage.h"

// Model层
#include "Models/ProjectDataModel.h"
#include "Models/ModuleDataModel.h"
#include "Models/RecentProjectModel.h"
#include "Models/AttentionItemModel.h"

// View层
#include "Views/StatCardView.h"
#include "Views/ChartCardView.h"
#include "Views/SidebarView.h"

// Controller层
#include "Controllers/IndexPageController.h"

// 主题
#include "ElaTheme.h"
#include "ElaMessageBar.h"

// 数据库
#include "../Frm_DBData/App_DBBase.h"

#include <QScrollBar>
#include <QHeaderView>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>
#include <QFileDialog>
#include <QFile>
#include <QDateTime>
#include <QCoreApplication>

// ============================================================
// 构造函数和析构函数
// ============================================================

/**
 * @brief 构造函数 - 组装MVC架构
 */
Frm_IndexPage::Frm_IndexPage(QWidget *parent)
    : QWidget(parent)
    , m_projectModel(nullptr)
    , m_moduleModel(nullptr)
    , m_recentProjectModel(nullptr)
    , m_attentionModel(nullptr)
    , m_sidebarView(nullptr)
    , m_projectTable(nullptr)
    , m_attentionList(nullptr)
    , m_completionRateBar(nullptr)
    , m_completionRateLabel(nullptr)
    , m_lastUpdateLabel(nullptr)
    , m_controller(nullptr)
    , m_scrollArea(nullptr)
    , m_contentWidget(nullptr)
    , m_btnNew(nullptr)
    , m_btnExport(nullptr)
    , m_btnRefresh(nullptr)
    , m_btnBackup(nullptr)
    , m_isDark(false)
{
    // ==================== 按MVC顺序初始化 ====================
    
    // 1. 创建Model（数据层）
    createModels();
    
    // 2. 创建View（视图层）和布局
    createViews();
    setupLayout();
    
    // 3. 创建Controller（控制层）并绑定
    createController();
    
    // 4. 连接信号槽
    connectSignals();
    
    // 5. 加载初始数据
    m_controller->loadAllData();
    
    // 6. 应用初始主题
    updateTheme();
}

/**
 * @brief 析构函数
 */
Frm_IndexPage::~Frm_IndexPage()
{
    // Qt对象树会自动清理子对象
}

// ============================================================
// MVC组件创建
// ============================================================

/**
 * @brief 创建Model实例
 * 
 * 初始化各个数据模型，并为需要数据库访问的模型设置连接
 */
void Frm_IndexPage::createModels()
{
    // 项目统计数据模型
    m_projectModel = new ProjectDataModel(this);
    
    // 模块数据模型
    m_moduleModel = new ModuleDataModel(this);
    
    // 最近项目模型
    m_recentProjectModel = new RecentProjectModel(this);
    
    // 关注故障问题模型 - 从故障表加载数据
    m_attentionModel = new AttentionItemModel(this);
    m_attentionModel->setDatabase(App_DBBase::getDatabase());
}

/**
 * @brief 创建View组件
 */
void Frm_IndexPage::createViews()
{
    // ==================== 创建统计卡片 ====================
    // 卡片数据：标题、初始值、副标题、强调色
    struct CardInfo {
        QString title;
        QString value;
        QString subText;
        QColor color;
    };
    
    CardInfo cardInfos[] = {
        {QStringLiteral("项目总数"), "0", QStringLiteral("个项目"), QColor("#3b82f6")},
        {QStringLiteral("进行中"), "0", QStringLiteral("个项目"), QColor("#10b981")},
        {QStringLiteral("已完成"), "0", QStringLiteral("个项目"), QColor("#6366f1")},
        {QStringLiteral("已暂停"), "0", QStringLiteral("个项目"), QColor("#f59e0b")},
        {QStringLiteral("需关注"), "0", QStringLiteral("故障问题"), QColor("#ef4444")},
        {QStringLiteral("总预算"), "0万", QStringLiteral("万元"), QColor("#8b5cf6")},
        {QStringLiteral("合同总额"), "0万", QStringLiteral("万元"), QColor("#06b6d4")},
        {QStringLiteral("已付款"), "0万", QStringLiteral("万元"), QColor("#84cc16")}
    };
    
    for (const auto &info : cardInfos) {
        StatCardView *card = new StatCardView(this);
        card->setTitle(info.title);
        card->setValue(info.value);
        card->setSubText(info.subText);
        card->setAccentColor(info.color);
        m_statCards.append(card);
    }
    
    // ==================== 创建图表卡片 ====================
    // 0-状态饼图, 1-趋势折线图, 2-来源柱状图, 3-模块分布饼图
    
    ChartCardView *statusChart = new ChartCardView(ChartType::Pie, this);
    statusChart->setTitle(QStringLiteral("项目状态分布"));
    m_chartViews.append(statusChart);
    
    ChartCardView *trendChart = new ChartCardView(ChartType::Line, this);
    trendChart->setTitle(QStringLiteral("项目趋势"));
    m_chartViews.append(trendChart);
    
    ChartCardView *sourceChart = new ChartCardView(ChartType::Bar, this);
    sourceChart->setTitle(QStringLiteral("客户来源"));
    m_chartViews.append(sourceChart);
    
    ChartCardView *moduleChart = new ChartCardView(ChartType::Pie, this);
    moduleChart->setTitle(QStringLiteral("模块分布"));
    m_chartViews.append(moduleChart);
    
    // ==================== 创建侧边栏 ====================
    m_sidebarView = new SidebarView(this);
    
    // ==================== 创建项目表格 ====================
    m_projectTable = new QTableWidget(this);
    m_projectTable->setColumnCount(7);
    m_projectTable->setHorizontalHeaderLabels({
        QStringLiteral("项目名称"),
        QStringLiteral("客户单位"),
        QStringLiteral("开始日期"),
        QStringLiteral("结束日期"),
        QStringLiteral("预算"),
        QStringLiteral("进度"),
        QStringLiteral("状态")
    });
    m_projectTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_projectTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_projectTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_projectTable->verticalHeader()->setVisible(false);
    m_projectTable->setShowGrid(true);
    m_projectTable->setAlternatingRowColors(true);
    
    // ==================== 创建关注列表 ====================
    m_attentionList = new QListWidget(this);
    m_attentionList->setMinimumHeight(200);
    
    // ==================== 创建完成率组件 ====================
    m_completionRateBar = new QProgressBar(this);
    m_completionRateBar->setRange(0, 100);
    m_completionRateBar->setValue(0);
    m_completionRateBar->setTextVisible(false);
    m_completionRateBar->setFixedHeight(8);
    
    m_completionRateLabel = new QLabel("0%", this);
    
    // ==================== 创建更新时间标签 ====================
    m_lastUpdateLabel = new QLabel(this);
}

/**
 * @brief 创建Controller并绑定Model和View
 */
void Frm_IndexPage::createController()
{
    m_controller = new IndexPageController(this);
    
    // 绑定Model
    m_controller->setProjectModel(m_projectModel);
    m_controller->setModuleModel(m_moduleModel);
    m_controller->setRecentProjectModel(m_recentProjectModel);
    m_controller->setAttentionModel(m_attentionModel);
    
    // 绑定View
    m_controller->setStatCardViews(m_statCards);
    m_controller->setChartViews(m_chartViews);
    m_controller->setSidebarView(m_sidebarView);
    m_controller->setProjectTable(m_projectTable);
    m_controller->setAttentionList(m_attentionList);
    m_controller->setCompletionRateWidgets(m_completionRateBar, m_completionRateLabel);
    m_controller->setLastUpdateLabel(m_lastUpdateLabel);
}

// ============================================================
// 布局设置
// ============================================================

/**
 * @brief 设置整体布局
 */
void Frm_IndexPage::setupLayout()
{
    // ==================== 根布局 ====================
    QHBoxLayout *rootLayout = new QHBoxLayout(this);
    rootLayout->setSpacing(0);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    
    // ==================== 滚动区域 ====================
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    // ==================== 内容区域 ====================
    m_contentWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(m_contentWidget);
    mainLayout->setSpacing(32);  // 区域间距 24->32
    mainLayout->setContentsMargins(40, 36, 40, 36);  // 边距 30->40/36
    
    // 添加各区域
    mainLayout->addWidget(createStatisticsSection());
    mainLayout->addWidget(createQuickNavSection());
    mainLayout->addWidget(createChartsSection());
    mainLayout->addWidget(createRecentProjectsSection());
    mainLayout->addWidget(createActionsSection());
    mainLayout->addStretch();
    
    m_scrollArea->setWidget(m_contentWidget);
    
    // ==================== 组装 ====================
    rootLayout->addWidget(m_scrollArea, 1);
    rootLayout->addWidget(m_sidebarView);
}

/**
 * @brief 创建统计区域
 * 
 */
QWidget* Frm_IndexPage::createStatisticsSection()
{
    QWidget *section = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(24);  // 增加间距 20->24
    
    // 标题
    QLabel *title = new QLabel(QStringLiteral("项目概览"));
    title->setStyleSheet("font-size: 18px; font-weight: bold;");  // 标题字号 17->18
    m_sectionTitles.append(title);
    layout->addWidget(title);
    
    // ==================== 卡片和关注项目水平布局 ====================
    QHBoxLayout *hLayout = new QHBoxLayout();
    hLayout->setSpacing(24);  // 增加间距 20->24
    
    // 左侧：卡片网格
    QWidget *cardsWidget = new QWidget();
    QGridLayout *grid = new QGridLayout(cardsWidget);
    grid->setSpacing(20);  // 增加间距 16->20
    grid->setContentsMargins(0, 0, 0, 16);  // 底部间距 12->16
    
    for (int i = 0; i < m_statCards.size() && i < 8; ++i) {
        grid->addWidget(m_statCards[i], i / 4, i % 4);
    }
    
    hLayout->addWidget(cardsWidget);
    
    // 右侧：需关注项目
    QFrame *attentionCard = new QFrame();
    attentionCard->setMinimumWidth(280);
    attentionCard->setMaximumWidth(320);
    m_cardFrames.append(attentionCard);
    
    QVBoxLayout *attLayout = new QVBoxLayout(attentionCard);
    attLayout->setContentsMargins(24, 20, 24, 20);  // 增加内边距
    attLayout->setSpacing(16);  // 增加间距 12->16
    
    QLabel *attTitle = new QLabel(QStringLiteral("需关注项目"));
    attTitle->setStyleSheet("font-size: 15px; font-weight: bold;");
    m_sectionTitles.append(attTitle);
    attLayout->addWidget(attTitle);
    
    attLayout->addWidget(m_attentionList, 1);
    
    hLayout->addWidget(attentionCard);
    
    layout->addLayout(hLayout);
    
    // ==================== 完成率 ====================
    QFrame *rateCard = new QFrame();
    rateCard->setFixedHeight(88);  // 增加高度 80->88
    m_cardFrames.append(rateCard);
    
    QVBoxLayout *rateLayout = new QVBoxLayout(rateCard);
    rateLayout->setContentsMargins(24, 18, 24, 18);  // 增加内边距
    
    QLabel *rateTitle = new QLabel(QStringLiteral("项目完成率"));
    m_sectionTitles.append(rateTitle);
    rateLayout->addWidget(rateTitle);
    
    QHBoxLayout *barLayout = new QHBoxLayout();
    barLayout->addWidget(m_completionRateBar, 1);
    barLayout->addWidget(m_completionRateLabel);
    rateLayout->addLayout(barLayout);
    
    layout->addWidget(rateCard);
    
    return section;
}

/**
 * @brief 创建快速导航区域
 */
QWidget* Frm_IndexPage::createQuickNavSection()
{
    QWidget *section = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(20);  // 增加间距 16->20
    
    // 标题
    QLabel *title = new QLabel(QStringLiteral("快速导航"));
    title->setStyleSheet("font-size: 18px; font-weight: bold;");  // 标题字号 17->18
    m_sectionTitles.append(title);
    layout->addWidget(title);
    
    // 导航按钮
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(16);  // 增加间距 12->16
    
    struct NavInfo {
        QString text;
        QColor color;
        QString target;
    };
    
    NavInfo navInfos[] = {
        // 第一行 - 总体类 + 工具 (原3、4行)
        {QStringLiteral("UCB"), QColor("#84cc16"), QStringLiteral("UCB")},
        {QStringLiteral("上下位机"), QColor("#f97316"), QStringLiteral("上位机+下位机")},
        {QStringLiteral("纯软件"), QColor("#a855f7"), QStringLiteral("纯软件")},
        {QStringLiteral("原理样机"), QColor("#6366f1"), QStringLiteral("原理样机")},
        {QStringLiteral("数据查询"), QColor("#ec4899"), QStringLiteral("数据库全查询")},
        {QStringLiteral("统计分析"), QColor("#0891b2"), QStringLiteral("统计分析")},
        {QStringLiteral("报表导出"), QColor("#059669"), QStringLiteral("报表导出")},
        {QStringLiteral("设置"), QColor("#64748b"), QStringLiteral("设置")},
        // 第二行 - 项目管理 + 结构类 (原1、2行)
        {QStringLiteral("项目清单"), QColor("#3b82f6"), QStringLiteral("项目清单")},
        {QStringLiteral("极光电子"), QColor("#10b981"), QStringLiteral("极光电子")},
        {QStringLiteral("凯瑞测控"), QColor("#8b5cf6"), QStringLiteral("凯瑞测控")},
        {QStringLiteral("机柜"), QColor("#f59e0b"), QStringLiteral("机柜")},
        {QStringLiteral("工控机"), QColor("#ef4444"), QStringLiteral("便携式工控机")},
        {QStringLiteral("一体机"), QColor("#06b6d4"), QStringLiteral("总体-便携式一体机")},
        {QStringLiteral("IPC"), QColor("#0ea5e9"), QStringLiteral("IPC")},
        {QStringLiteral("PIM"), QColor("#14b8a6"), QStringLiteral("PIM")}
    };
    
    // 2行8列布局
    int idx = 0;
    for (const auto &info : navInfos) {
        QPushButton *btn = createNavButton(info.text, info.color, info.target);
        grid->addWidget(btn, idx / 8, idx % 8);
        ++idx;
    }
    
    layout->addLayout(grid);
    return section;
}

/**
 * @brief 创建导航按钮
 */
QPushButton* Frm_IndexPage::createNavButton(const QString &text, const QColor &color, const QString &targetPage)
{
    QPushButton *btn = new QPushButton(text);
    btn->setFixedSize(130, 48);  // 尺寸 125x45 -> 130x48
    btn->setCursor(Qt::PointingHandCursor);
    btn->setProperty("bgColor", color.name());
    btn->setProperty("targetPage", targetPage);
    
    btn->setStyleSheet(QString(
        "QPushButton { background: %1; color: white; border: none; border-radius: 10px; "
        "font-size: 14px; font-weight: 500; }"
        "QPushButton:hover { background: %2; }"
    ).arg(color.name()).arg(color.lighter(112).name()));
    
    connect(btn, &QPushButton::clicked, this, &Frm_IndexPage::onNavButtonClicked);
    m_navButtons.append(btn);
    
    return btn;
}

/**
 * @brief 创建图表区域
 */
QWidget* Frm_IndexPage::createChartsSection()
{
    QWidget *section = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(20);  // 增加间距 16->20
    
    // 标题
    QLabel *title = new QLabel(QStringLiteral("数据分析"));
    title->setStyleSheet("font-size: 18px; font-weight: bold;");  // 标题字号 17->18
    m_sectionTitles.append(title);
    layout->addWidget(title);
    
    // 图表网格 2x2
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(20);  // 增加间距 16->20
    
    for (int i = 0; i < m_chartViews.size() && i < 4; ++i) {
        m_chartViews[i]->setMinimumSize(300, 260);  // 增加图表高度 250->260
        grid->addWidget(m_chartViews[i], i / 2, i % 2);
    }
    
    layout->addLayout(grid);
    return section;
}

/**
 * @brief 创建最近项目区域
 */
QWidget* Frm_IndexPage::createRecentProjectsSection()
{
    QFrame *card = new QFrame();
    m_cardFrames.append(card);
    
    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(24, 20, 24, 20);  // 增加内边距
    layout->setSpacing(16);  // 增加间距 12->16
    
    // 标题行
    QHBoxLayout *headerLayout = new QHBoxLayout();
    QLabel *title = new QLabel(QStringLiteral("最近项目"));
    title->setStyleSheet("font-size: 16px; font-weight: bold;");  // 字号 15->16
    m_sectionTitles.append(title);
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(m_lastUpdateLabel);
    layout->addLayout(headerLayout);
    
    // 表格
    m_projectTable->setMinimumHeight(320);  // 增加高度 300->320
    layout->addWidget(m_projectTable);
    
    return card;
}

/**
 * @brief 创建关注项目区域
 */
QWidget* Frm_IndexPage::createAttentionSection()
{
    QFrame *card = new QFrame();
    m_cardFrames.append(card);
    
    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(12);
    
    // 标题
    QLabel *title = new QLabel(QStringLiteral("需关注项目"));
    title->setStyleSheet("font-size: 15px; font-weight: bold;");
    m_sectionTitles.append(title);
    layout->addWidget(title);
    
    // 列表
    layout->addWidget(m_attentionList);
    
    return card;
}

/**
 * @brief 创建操作按钮区域
 */
QWidget* Frm_IndexPage::createActionsSection()
{
    QFrame *card = new QFrame();
    m_cardFrames.append(card);
    
    QHBoxLayout *layout = new QHBoxLayout(card);
    layout->setContentsMargins(24, 18, 24, 18);
    layout->setSpacing(20);
    
    QString btnStyle = "QPushButton { border: none; border-radius: 8px; padding: 14px 28px; "
                       "font-size: 14px; color: white; }";
    
    // 去除新建项目按钮
    m_btnNew = nullptr;
    
    m_btnExport = new QPushButton(QStringLiteral("导出报表"));
    m_btnExport->setStyleSheet(btnStyle + "QPushButton { background: #10b981; } QPushButton:hover { background: #059669; }");
    m_btnExport->setCursor(Qt::PointingHandCursor);
    layout->addWidget(m_btnExport);
    
    m_btnRefresh = new QPushButton(QStringLiteral("刷新数据"));
    m_btnRefresh->setStyleSheet(btnStyle + "QPushButton { background: #8b5cf6; } QPushButton:hover { background: #7c3aed; }");
    m_btnRefresh->setCursor(Qt::PointingHandCursor);
    layout->addWidget(m_btnRefresh);
    
    m_btnBackup = new QPushButton(QStringLiteral("数据备份"));
    m_btnBackup->setStyleSheet(btnStyle + "QPushButton { background: #3b82f6; } QPushButton:hover { background: #2563eb; }");
    m_btnBackup->setCursor(Qt::PointingHandCursor);
    layout->addWidget(m_btnBackup);
    
    layout->addStretch();
    
    return card;
}

// ============================================================
// 信号连接
// ============================================================

/**
 * @brief 连接所有信号槽
 */
void Frm_IndexPage::connectSignals()
{
    // ==================== 主题切换 ====================
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Frm_IndexPage::updateTheme);
    
    // ==================== Controller信号 ====================
    connect(m_controller, &IndexPageController::navigateToPage, 
            this, &Frm_IndexPage::navigateToPage);
    connect(m_controller, &IndexPageController::showMessage,
            this, &Frm_IndexPage::onShowMessage);
    
    // ==================== 按钮点击 - 去除新建项目 ====================
    // m_btnNew已移除
    connect(m_btnExport, &QPushButton::clicked, this, &Frm_IndexPage::onExportClicked);
    connect(m_btnRefresh, &QPushButton::clicked, this, &Frm_IndexPage::onRefreshClicked);
    connect(m_btnBackup, &QPushButton::clicked, this, &Frm_IndexPage::onBackupClicked);
}

// ============================================================
// 槽函数
// ============================================================

/**
 * @brief 新建项目
 */
void Frm_IndexPage::onNewProjectClicked()
{
    ElaMessageBar::information(ElaMessageBarType::TopRight,
        QStringLiteral("新建项目"),
        QStringLiteral("新建项目功能即将推出..."),
        2500, window());
}

/**
 * @brief 导出报表
 */
void Frm_IndexPage::onExportClicked()
{
    m_controller->exportReport();
}

/**
 * @brief 刷新数据
 */
void Frm_IndexPage::onRefreshClicked()
{
    m_controller->refreshData();
}

/**
 * @brief 数据备份 - 将数据库文件另存为
 */
void Frm_IndexPage::onBackupClicked()
{
    // 源数据库路径
    QString dbPath = QCoreApplication::applicationDirPath() + "/db/Measurement_ControlManager.db";
    
    // 检查源文件是否存在
    if (!QFile::exists(dbPath)) {
        ElaMessageBar::error(ElaMessageBarType::TopRight,
            QStringLiteral("备份失败"),
            QStringLiteral("数据库文件不存在: %1").arg(dbPath),
            3000, window());
        return;
    }
    
    // 生成默认备份文件名
    QString defaultName = QString("Measurement_ControlManager_backup_%1.db")
        .arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss"));
    
    // 选择保存位置
    QString savePath = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("数据备份 - 选择保存位置"),
        QDir::homePath() + "/" + defaultName,
        QStringLiteral("SQLite数据库 (*.db);;所有文件 (*)")
    );
    
    if (savePath.isEmpty()) {
        return;  // 用户取消
    }
    
    // 如果目标文件已存在，先删除
    if (QFile::exists(savePath)) {
        if (!QFile::remove(savePath)) {
            ElaMessageBar::error(ElaMessageBarType::TopRight,
                QStringLiteral("备份失败"),
                QStringLiteral("无法覆盖目标文件"),
                3000, window());
            return;
        }
    }
    
    // 复制数据库文件
    if (QFile::copy(dbPath, savePath)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight,
            QStringLiteral("备份成功"),
            QStringLiteral("数据已备份到: %1").arg(savePath),
            3000, window());
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight,
            QStringLiteral("备份失败"),
            QStringLiteral("文件复制失败，请检查磁盘空间和权限"),
            3000, window());
    }
}

/**
 * @brief 导航按钮点击
 */
void Frm_IndexPage::onNavButtonClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (btn) {
        QString target = btn->property("targetPage").toString();
        emit navigateToPage(target);
    }
}

/**
 * @brief 显示消息
 */
void Frm_IndexPage::onShowMessage(const QString &title, const QString &message, const QString &type)
{
    if (type == "success") {
        ElaMessageBar::success(ElaMessageBarType::TopRight, title, message, 2000, window());
    } else if (type == "warning") {
        ElaMessageBar::warning(ElaMessageBarType::TopRight, title, message, 2500, window());
    } else if (type == "error") {
        ElaMessageBar::error(ElaMessageBarType::TopRight, title, message, 3000, window());
    } else {
        ElaMessageBar::information(ElaMessageBarType::TopRight, title, message, 2500, window());
    }
}

// ============================================================
// 主题更新
// ============================================================

/**
 * @brief 更新主题样式
 */
void Frm_IndexPage::updateTheme()
{
    m_isDark = eTheme->isDarkMode();
    
    // ==================== 主内容区域 ====================
    m_contentWidget->setStyleSheet(QString("background: %1;")
        .arg(m_isDark ? "#1A1A1A" : "#fdf8e8"));
    
    // ==================== 滚动条 ====================
    m_scrollArea->setStyleSheet(QString(
        "QScrollArea { background: transparent; border: none; }"
        "QScrollBar:vertical { background: %1; width: 10px; border-radius: 5px; }"
        "QScrollBar::handle:vertical { background: %2; border-radius: 5px; min-height: 30px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
    ).arg(m_isDark ? "#2D2D2D" : "#F0F0F0")
     .arg(m_isDark ? "#505050" : "#C0C0C0"));
    
    // ==================== 区域标题 ====================
    for (QLabel *label : m_sectionTitles) {
        label->setStyleSheet(QString("font-size: 18px; font-weight: bold; color: %1;")  // 字号 17->18
            .arg(m_isDark ? "#E5E7EB" : "#0f172a"));
    }
    
    // ==================== 卡片背景 ====================
    for (QFrame *card : m_cardFrames) {
        card->setStyleSheet(QString("QFrame { background: %1; border-radius: 12px; }")
            .arg(m_isDark ? "#2D2D2D" : "#FFFFFF"));
    }
    
    // ==================== 统计卡片 ====================
    for (StatCardView *card : m_statCards) {
        card->updateTheme(m_isDark);
    }
    
    // ==================== 图表 ====================
    for (ChartCardView *chart : m_chartViews) {
        chart->updateTheme(m_isDark);
    }
    
    // ==================== 侧边栏 ====================
    if (m_sidebarView) {
        m_sidebarView->updateTheme(m_isDark);
    }
    
    // ==================== 表格 ====================
    if (m_projectTable) {
        QString textColor = m_isDark ? "#D1D5DB" : "#1f2937";
        QString headerBg = m_isDark ? "#252525" : "#FAFAFA";
        QString gridColor = m_isDark ? "#3D3D3D" : "#e5e7eb";
        QString selectBg = m_isDark ? "#3B82F6" : "#dbeafe";
        QString altRowBg = m_isDark ? "#2A2A2A" : "#FAFAFA";
        
        // 注意：不在item中设置color，否则会覆盖setForeground
        m_projectTable->setStyleSheet(QString(
            "QTableWidget { border: none; gridline-color: %1; background: transparent; alternate-background-color: %5; }"
            "QTableWidget::item { padding: 10px; }"
            "QTableWidget::item:selected { background: %3; }"
            "QHeaderView::section { background: %4; padding: 12px; font-weight: bold; color: %2; border: none; }"
        ).arg(gridColor).arg(textColor).arg(selectBg).arg(headerBg).arg(altRowBg));
    }
    
    // ==================== Controller主题更新 ====================
    // 放在表格样式设置之后，确保刷新表格时样式已生效
    if (m_controller) {
        m_controller->updateTheme(m_isDark);
    }
    
    // ==================== 关注列表 ====================
    if (m_attentionList) {
        m_attentionList->setStyleSheet(QString(
            "QListWidget { border: none; background: transparent; }"
            "QListWidget::item { border-bottom: 1px solid %1; }"
            "QListWidget::item:hover { background: %2; }"
        ).arg(m_isDark ? "#3D3D3D" : "#f3f4f6")
         .arg(m_isDark ? "#3D2020" : "#fef2f2"));
    }
    
    // ==================== 进度条 ====================
    if (m_completionRateBar) {
        m_completionRateBar->setStyleSheet(QString(
            "QProgressBar { background: %1; border-radius: 4px; }"
            "QProgressBar::chunk { background: #10b981; border-radius: 4px; }"
        ).arg(m_isDark ? "#3D3D3D" : "#e5e7eb"));
    }
    
    // ==================== 完成率标签 ====================
    if (m_completionRateLabel) {
        m_completionRateLabel->setStyleSheet(QString("font-size: 16px; font-weight: bold; color: %1;")
            .arg(m_isDark ? "#E5E7EB" : "#1f2937"));
    }
    
    // ==================== 更新时间标签 ====================
    if (m_lastUpdateLabel) {
        m_lastUpdateLabel->setStyleSheet(QString("font-size: 12px; color: %1;")
            .arg(m_isDark ? "#D1D5DB" : "#6b7280"));
    }
}
