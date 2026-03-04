#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file IndexPageController.cpp
 * @brief 首页控制器实现
 */

#include "IndexPageController.h"
#include "../Models/ProjectDataModel.h"
#include "../Models/ModuleDataModel.h"
#include "../Models/RecentProjectModel.h"
#include "../Models/AttentionItemModel.h"
#include "../Views/StatCardView.h"
#include "../Views/ChartCardView.h"
#include "../Views/SidebarView.h"

#include <QTableWidget>
#include <QListWidget>
#include <QProgressBar>
#include <QLabel>
#include <QDateTime>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QFileInfo>
#include <QPrinter>
#include <QPainter>
#include <QTextDocument>
#include <QApplication>

/**
 * @brief 构造函数
 */
IndexPageController::IndexPageController(QObject *parent)
    : QObject(parent)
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
    , m_isDark(false)
{
    // 创建刷新定时器
    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, &QTimer::timeout, this, &IndexPageController::onTimerTimeout);
}

/**
 * @brief 析构函数
 */
IndexPageController::~IndexPageController()
{
    if (m_refreshTimer) {
        m_refreshTimer->stop();
    }
}

// ==================== Model绑定实现 ====================

void IndexPageController::setProjectModel(ProjectDataModel *model)
{
    // 断开旧连接
    if (m_projectModel) {
        disconnect(m_projectModel, nullptr, this, nullptr);
    }
    
    m_projectModel = model;
    
    // 建立新连接
    if (m_projectModel) {
        connect(m_projectModel, &ProjectDataModel::dataChanged, 
                this, &IndexPageController::onProjectDataChanged);
    }
}

void IndexPageController::setModuleModel(ModuleDataModel *model)
{
    if (m_moduleModel) {
        disconnect(m_moduleModel, nullptr, this, nullptr);
    }
    
    m_moduleModel = model;
    
    if (m_moduleModel) {
        connect(m_moduleModel, &ModuleDataModel::dataChanged,
                this, &IndexPageController::onModuleDataChanged);
    }
}

void IndexPageController::setRecentProjectModel(RecentProjectModel *model)
{
    if (m_recentProjectModel) {
        disconnect(m_recentProjectModel, nullptr, this, nullptr);
    }
    
    m_recentProjectModel = model;
    
    if (m_recentProjectModel) {
        connect(m_recentProjectModel, &RecentProjectModel::dataChanged,
                this, &IndexPageController::onRecentProjectDataChanged);
    }
}

void IndexPageController::setAttentionModel(AttentionItemModel *model)
{
    if (m_attentionModel) {
        disconnect(m_attentionModel, nullptr, this, nullptr);
    }
    
    m_attentionModel = model;
    
    if (m_attentionModel) {
        connect(m_attentionModel, &AttentionItemModel::dataChanged,
                this, &IndexPageController::onAttentionDataChanged);
    }
}

// ==================== View绑定实现 ====================

void IndexPageController::setStatCardViews(const QList<StatCardView*> &cards)
{
    m_statCards = cards;
}

void IndexPageController::setChartViews(const QList<ChartCardView*> &charts)
{
    m_chartViews = charts;
}

void IndexPageController::setSidebarView(SidebarView *sidebar)
{
    m_sidebarView = sidebar;
    
    if (m_sidebarView) {
        connect(m_sidebarView, &SidebarView::moduleClicked,
                this, &IndexPageController::onModuleClicked);
    }
}

void IndexPageController::setProjectTable(QTableWidget *table)
{
    m_projectTable = table;
    
    if (m_projectTable) {
        connect(m_projectTable, &QTableWidget::cellDoubleClicked,
                this, &IndexPageController::onTableRowDoubleClicked);
    }
}

void IndexPageController::setAttentionList(QListWidget *list)
{
    m_attentionList = list;
    
    if (m_attentionList) {
        connect(m_attentionList, &QListWidget::itemClicked,
                this, &IndexPageController::onAttentionItemClicked);
    }
}

void IndexPageController::setCompletionRateWidgets(QProgressBar *bar, QLabel *label)
{
    m_completionRateBar = bar;
    m_completionRateLabel = label;
}

void IndexPageController::setLastUpdateLabel(QLabel *label)
{
    m_lastUpdateLabel = label;
}

// ==================== 数据操作实现 ====================

/**
 * @brief 加载所有数据
 */
void IndexPageController::loadAllData()
{
    // 加载各个Model的数据
    if (m_projectModel) m_projectModel->loadData();
    if (m_moduleModel) m_moduleModel->loadData();
    if (m_recentProjectModel) m_recentProjectModel->loadData();
    if (m_attentionModel) m_attentionModel->loadData();
    
    // 启动定时刷新
    if (!m_refreshTimer->isActive()) {
        m_refreshTimer->start(REFRESH_INTERVAL);
    }
}

/**
 * @brief 刷新数据
 */
void IndexPageController::refreshData()
{
    loadAllData();
    emit dataRefreshed();
    emit showMessage(QStringLiteral("刷新成功"), QStringLiteral("数据已刷新"), "success");
}

/**
 * @brief 导出报表为PDF
 */
void IndexPageController::exportReport()
{
    // 选择保存路径
    QString fileName = QFileDialog::getSaveFileName(
        qobject_cast<QWidget*>(parent()),
        QStringLiteral("导出报表"),
        QStringLiteral("项目管理报表_%1.pdf").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss")),
        "PDF Files (*.pdf)");
    
    if (fileName.isEmpty()) return;
    
    // 创建打印机 - 使用屏幕分辨率以获得正常的尺寸
    QPrinter printer(QPrinter::ScreenResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);
    
    QPainter painter;
    if (!painter.begin(&printer)) {
        emit showMessage(QStringLiteral("导出失败"), QStringLiteral("无法创建PDF文件"), "error");
        return;
    }
    
    // 获取页面尺寸
    QRect pageRect = printer.pageRect(QPrinter::DevicePixel).toRect();
    int pageWidth = pageRect.width();
    int pageHeight = pageRect.height();
    int margin = 30;
    int contentWidth = pageWidth - 2 * margin;
    int yPos = margin;
    
    // 字体设置
    QFont titleFont("Microsoft YaHei", 18, QFont::Bold);
    QFont sectionFont("Microsoft YaHei", 12, QFont::Bold);
    QFont normalFont("Microsoft YaHei", 10);
    QFont smallFont("Microsoft YaHei", 9);
    QFont valueFont("Microsoft YaHei", 14, QFont::Bold);
    
    // ==================== 标题 ====================
    painter.setFont(titleFont);
    painter.setPen(QColor("#1F2937"));
    painter.drawText(QRect(margin, yPos, contentWidth, 40), Qt::AlignCenter, 
        QStringLiteral("项目管理系统综合报表"));
    yPos += 45;
    
    // 副标题 - 生成时间
    painter.setFont(smallFont);
    painter.setPen(QColor("#6B7280"));
    painter.drawText(QRect(margin, yPos, contentWidth, 20), Qt::AlignCenter,
        QStringLiteral("生成时间: %1").arg(QDateTime::currentDateTime().toString("yyyy年MM月dd日 HH:mm:ss")));
    yPos += 30;
    
    // 分隔线
    painter.setPen(QPen(QColor("#E5E7EB"), 2));
    painter.drawLine(margin, yPos, pageWidth - margin, yPos);
    yPos += 25;
    
    // ==================== 项目统计概览 ====================
    painter.setFont(sectionFont);
    painter.setPen(QColor("#1F2937"));
    painter.drawText(margin, yPos + 12, QStringLiteral("一、项目统计概览"));
    yPos += 30;
    
    if (m_projectModel) {
        // 绘制统计卡片网格 (2行4列)
        int cardWidth = (contentWidth - 30) / 4;  // 4列，3个间隙
        int cardHeight = 55;
        int cardSpacing = 10;
        
        struct StatItem {
            QString title;
            QString value;
            QColor color;
        };
        
        QList<StatItem> stats = {
            {QStringLiteral("项目总数"), QString::number(m_projectModel->totalProjects()), QColor("#3B82F6")},
            {QStringLiteral("进行中"), QString::number(m_projectModel->ongoingProjects()), QColor("#10B981")},
            {QStringLiteral("已完成"), QString::number(m_projectModel->completedProjects()), QColor("#6366F1")},
            {QStringLiteral("已暂停"), QString::number(m_projectModel->pausedProjects()), QColor("#F59E0B")},
            {QStringLiteral("需关注"), QString::number(m_projectModel->overdueProjects()), QColor("#EF4444")},
            {QStringLiteral("总预算"), QString("%1万").arg(m_projectModel->totalBudget(), 0, 'f', 1), QColor("#8B5CF6")},
            {QStringLiteral("合同额"), QString("%1万").arg(m_projectModel->totalContract(), 0, 'f', 1), QColor("#EC4899")},
            {QStringLiteral("已付款"), QString("%1万").arg(m_projectModel->totalPayment(), 0, 'f', 1), QColor("#14B8A6")}
        };
        
        for (int i = 0; i < stats.size(); ++i) {
            int row = i / 4;
            int col = i % 4;
            int x = margin + col * (cardWidth + cardSpacing);
            int y = yPos + row * (cardHeight + cardSpacing);
            
            // 卡片背景
            painter.setPen(QPen(stats[i].color.lighter(150), 1));
            painter.setBrush(stats[i].color.lighter(190));
            painter.drawRoundedRect(x, y, cardWidth, cardHeight, 6, 6);
            
            // 左侧色条
            painter.setPen(Qt::NoPen);
            painter.setBrush(stats[i].color);
            painter.drawRoundedRect(x, y, 5, cardHeight, 2, 2);
            
            // 标题
            painter.setPen(QColor("#6B7280"));
            painter.setFont(smallFont);
            painter.drawText(x + 15, y + 18, stats[i].title);
            
            // 数值
            painter.setPen(stats[i].color.darker(110));
            painter.setFont(valueFont);
            painter.drawText(x + 15, y + 42, stats[i].value);
        }
        
        yPos += 2 * (cardHeight + cardSpacing) + 20;
    }
    
    // ==================== 完成率 ====================
    painter.setFont(normalFont);
    painter.setPen(QColor("#374151"));
    int completionRate = m_projectModel ? qRound(m_projectModel->completionRate()) : 0;
    
    QString rateText = QStringLiteral("项目完成率: ");
    painter.drawText(margin, yPos + 12, rateText);
    
    // 绘制进度条
    int barX = margin + 85;
    int barWidth = 200;
    int barHeight = 16;
    
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#E5E7EB"));
    painter.drawRoundedRect(barX, yPos, barWidth, barHeight, 4, 4);
    
    if (completionRate > 0) {
        painter.setBrush(QColor("#10B981"));
        painter.drawRoundedRect(barX, yPos, barWidth * completionRate / 100, barHeight, 4, 4);
    }
    
    // 百分比文字
    painter.setPen(QColor("#374151"));
    painter.setFont(normalFont);
    painter.drawText(barX + barWidth + 10, yPos + 12, QString("%1%").arg(completionRate));
    
    yPos += 35;
    
    // 分隔线
    painter.setPen(QPen(QColor("#E5E7EB"), 1));
    painter.drawLine(margin, yPos, pageWidth - margin, yPos);
    yPos += 25;
    
    // ==================== 最近项目列表 ====================
    painter.setFont(sectionFont);
    painter.setPen(QColor("#1F2937"));
    painter.drawText(margin, yPos + 12, QStringLiteral("二、最近项目列表"));
    yPos += 30;
    
    if (m_recentProjectModel && m_recentProjectModel->count() > 0) {
        // 表头
        QStringList headers = {
            QStringLiteral("项目名称"), QStringLiteral("客户单位"), 
            QStringLiteral("开始日期"), QStringLiteral("结束日期"),
            QStringLiteral("预算"), QStringLiteral("进度"), QStringLiteral("状态")
        };
        
        // 计算列宽（按比例分配）
        QList<double> colRatios = {0.22, 0.18, 0.14, 0.14, 0.10, 0.10, 0.12};
        QList<int> colWidths;
        for (double ratio : colRatios) {
            colWidths.append(static_cast<int>(contentWidth * ratio));
        }
        
        int rowHeight = 26;
        
        // 表头背景
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#4472C4"));
        painter.drawRect(margin, yPos, contentWidth, rowHeight);
        
        // 表头文字
        painter.setPen(Qt::white);
        painter.setFont(smallFont);
        int xPos = margin + 8;
        for (int i = 0; i < headers.size(); ++i) {
            painter.drawText(xPos, yPos + 17, headers[i]);
            xPos += colWidths[i];
        }
        yPos += rowHeight;
        
        // 数据行
        QList<ProjectRecord> projects = m_recentProjectModel->getAllProjects();
        painter.setFont(smallFont);
        
        for (int row = 0; row < qMin(projects.size(), 12); ++row) {
            const ProjectRecord &p = projects[row];
            
            // 交替行背景
            painter.setPen(Qt::NoPen);
            if (row % 2 == 0) {
                painter.setBrush(QColor("#F9FAFB"));
            } else {
                painter.setBrush(Qt::white);
            }
            painter.drawRect(margin, yPos, contentWidth, rowHeight);
            
            // 边框线
            painter.setPen(QPen(QColor("#E5E7EB"), 1));
            painter.drawLine(margin, yPos + rowHeight, pageWidth - margin, yPos + rowHeight);
            
            // 数据
            painter.setPen(QColor("#374151"));
            xPos = margin + 8;
            
            // 项目名称（可能较长，需要截断）
            QString name = p.name;
            QFontMetrics fm(smallFont);
            if (fm.horizontalAdvance(name) > colWidths[0] - 10) {
                while (fm.horizontalAdvance(name + "...") > colWidths[0] - 10 && name.length() > 0) {
                    name.chop(1);
                }
                name += "...";
            }
            painter.drawText(xPos, yPos + 17, name);
            xPos += colWidths[0];
            
            // 客户单位
            QString customer = p.customer;
            if (fm.horizontalAdvance(customer) > colWidths[1] - 10) {
                while (fm.horizontalAdvance(customer + "...") > colWidths[1] - 10 && customer.length() > 0) {
                    customer.chop(1);
                }
                customer += "...";
            }
            painter.drawText(xPos, yPos + 17, customer);
            xPos += colWidths[1];
            
            // 日期
            painter.drawText(xPos, yPos + 17, p.startDate.toString("yyyy-MM-dd"));
            xPos += colWidths[2];
            painter.drawText(xPos, yPos + 17, p.endDate.toString("yyyy-MM-dd"));
            xPos += colWidths[3];
            
            // 预算
            painter.drawText(xPos, yPos + 17, QString("%1万").arg(p.budget, 0, 'f', 1));
            xPos += colWidths[4];
            
            // 进度
            painter.drawText(xPos, yPos + 17, QString("%1%").arg(p.progress));
            xPos += colWidths[5];
            
            // 状态（带颜色）
            QColor statusColor;
            if (p.status == QStringLiteral("进行中")) statusColor = QColor("#3B82F6");
            else if (p.status == QStringLiteral("已完成")) statusColor = QColor("#10B981");
            else if (p.status == QStringLiteral("已暂停")) statusColor = QColor("#F59E0B");
            else if (p.status == QStringLiteral("已逾期")) statusColor = QColor("#EF4444");
            else statusColor = QColor("#6B7280");
            
            painter.setPen(statusColor);
            painter.drawText(xPos, yPos + 17, p.status);
            
            yPos += rowHeight;
            
            // 检查是否需要换页
            if (yPos > pageHeight - 80) {
                printer.newPage();
                yPos = margin;
            }
        }
        
        // 表格外边框
        painter.setPen(QPen(QColor("#D1D5DB"), 1));
        painter.setBrush(Qt::NoBrush);
        int tableHeight = qMin(projects.size(), 12) * rowHeight + rowHeight;  // 数据行 + 表头
        painter.drawRect(margin, yPos - qMin(projects.size(), 12) * rowHeight - rowHeight, contentWidth, tableHeight);
    }
    
    yPos += 25;
    
    // ==================== 需关注项目 ====================
    // 检查是否需要换页
    if (yPos > pageHeight - 200) {
        printer.newPage();
        yPos = margin;
    }
    
    painter.setPen(QPen(QColor("#E5E7EB"), 1));
    painter.drawLine(margin, yPos, pageWidth - margin, yPos);
    yPos += 25;
    
    painter.setFont(sectionFont);
    painter.setPen(QColor("#1F2937"));
    painter.drawText(margin, yPos + 12, QStringLiteral("三、需关注项目"));
    yPos += 30;
    
    if (m_attentionModel && m_attentionModel->count() > 0) {
        QList<AttentionItem> items = m_attentionModel->getAllItems();
        painter.setFont(normalFont);
        
        int itemHeight = 28;
        int dotSize = 10;
        
        for (int i = 0; i < qMin(items.size(), 10); ++i) {
            const AttentionItem &item = items[i];
            
            // 交替行背景
            painter.setPen(Qt::NoPen);
            if (i % 2 == 0) {
                painter.setBrush(QColor("#FAFAFA"));
            } else {
                painter.setBrush(Qt::white);
            }
            painter.drawRect(margin, yPos, contentWidth, itemHeight);
            
            // 彩色圆点
            painter.setBrush(item.dotColor);
            painter.drawEllipse(margin + 15, yPos + (itemHeight - dotSize) / 2, dotSize, dotSize);
            
            // 文本
            painter.setPen(QColor("#374151"));
            if (item.level == AttentionLevel::Critical) {
                painter.setPen(QColor("#EF4444"));  // 紧急项目用红色
            }
            painter.drawText(margin + 35, yPos + 18, item.text);
            
            // 级别标签
            QString levelText;
            QColor levelColor;
            switch (item.level) {
                case AttentionLevel::Critical:
                    levelText = QStringLiteral("紧急");
                    levelColor = QColor("#EF4444");
                    break;
                case AttentionLevel::Warning:
                    levelText = QStringLiteral("警告");
                    levelColor = QColor("#F59E0B");
                    break;
                case AttentionLevel::Info:
                    levelText = QStringLiteral("提示");
                    levelColor = QColor("#3B82F6");
                    break;
                case AttentionLevel::Notice:
                    levelText = QStringLiteral("通知");
                    levelColor = QColor("#8B5CF6");
                    break;
            }
            
            // 在右侧绘制级别标签
            painter.setPen(levelColor);
            painter.drawText(pageWidth - margin - 60, yPos + 18, levelText);
            
            yPos += itemHeight;
            
            // 检查是否需要换页
            if (yPos > pageHeight - 80) {
                printer.newPage();
                yPos = margin;
            }
        }
        
        // 边框
        painter.setPen(QPen(QColor("#E5E7EB"), 1));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(margin, yPos - qMin(items.size(), 10) * itemHeight, contentWidth, qMin(items.size(), 10) * itemHeight);
    } else {
        painter.setFont(normalFont);
        painter.setPen(QColor("#9CA3AF"));
        painter.drawText(margin, yPos + 15, QStringLiteral("暂无需关注的项目"));
        yPos += 30;
    }
    
    // ==================== 页脚 ====================
    painter.setFont(smallFont);
    painter.setPen(QColor("#9CA3AF"));
    painter.drawText(QRect(margin, pageHeight - 35, contentWidth, 20), Qt::AlignCenter,
        QStringLiteral("© 2025 测控系统管理平台 - 项目管理报表"));
    
    painter.end();
    
    emit showMessage(QStringLiteral("导出成功"), 
        QStringLiteral("报表已导出至: %1").arg(QFileInfo(fileName).fileName()), 
        "success");
}

// ==================== Model数据变化响应 ====================

/**
 * @brief 项目数据变化处理
 */
void IndexPageController::onProjectDataChanged()
{
    updateStatCards();
    updateCharts();
    updateCompletionRate();
    updateLastUpdateTime();
}

/**
 * @brief 模块数据变化处理
 */
void IndexPageController::onModuleDataChanged()
{
    updateSidebar();
    updateCharts();  // 模块分布图表也需要更新
}

/**
 * @brief 最近项目数据变化处理
 */
void IndexPageController::onRecentProjectDataChanged()
{
    updateProjectTable();
}

/**
 * @brief 关注项目数据变化处理
 */
void IndexPageController::onAttentionDataChanged()
{
    updateAttentionList();
}

/**
 * @brief 定时刷新
 */
void IndexPageController::onTimerTimeout()
{
    loadAllData();
}

// ==================== 视图更新方法 ====================

/**
 * @brief 更新统计卡片
 * 
 * 卡片顺序：总数、进行中、已完成、已暂停、需关注（故障问题）、预算、合同、已付款
 */
void IndexPageController::updateStatCards()
{
    if (!m_projectModel || m_statCards.size() < 8) return;
    
    // 项目统计
    m_statCards[0]->setValue(QString::number(m_projectModel->totalProjects()));
    m_statCards[1]->setValue(QString::number(m_projectModel->ongoingProjects()));
    m_statCards[2]->setValue(QString::number(m_projectModel->completedProjects()));
    m_statCards[3]->setValue(QString::number(m_projectModel->pausedProjects()));
    
    // 需关注 - 显示严重/致命级别的故障问题数量
    if (m_attentionModel) {
        m_statCards[4]->setValue(QString::number(m_attentionModel->criticalCount()));
    } else {
        m_statCards[4]->setValue("0");
    }
    
    // 财务统计
    m_statCards[5]->setValue(QString("%1万").arg(m_projectModel->totalBudget(), 0, 'f', 1));
    m_statCards[6]->setValue(QString("%1万").arg(m_projectModel->totalContract(), 0, 'f', 1));
    m_statCards[7]->setValue(QString("%1万").arg(m_projectModel->totalPayment(), 0, 'f', 1));
}

/**
 * @brief 更新图表
 */
void IndexPageController::updateCharts()
{
    if (m_chartViews.size() < 4) return;
    
    // ==================== 状态饼图 ====================
    if (m_projectModel && m_chartViews[0]) {
        QVariantList pieData;
        
        if (m_projectModel->ongoingProjects() > 0) {
            QVariantMap item;
            item["name"] = QStringLiteral("进行中");
            item["value"] = m_projectModel->ongoingProjects();
            item["color"] = "#10b981";
            pieData.append(item);
        }
        if (m_projectModel->completedProjects() > 0) {
            QVariantMap item;
            item["name"] = QStringLiteral("已完成");
            item["value"] = m_projectModel->completedProjects();
            item["color"] = "#3b82f6";
            pieData.append(item);
        }
        if (m_projectModel->pausedProjects() > 0) {
            QVariantMap item;
            item["name"] = QStringLiteral("已暂停");
            item["value"] = m_projectModel->pausedProjects();
            item["color"] = "#f59e0b";
            pieData.append(item);
        }
        if (m_projectModel->overdueProjects() > 0) {
            QVariantMap item;
            item["name"] = QStringLiteral("需关注");
            item["value"] = m_projectModel->overdueProjects();
            item["color"] = "#ef4444";
            pieData.append(item);
        }
        if (m_projectModel->notStartedProjects() > 0) {
            QVariantMap item;
            item["name"] = QStringLiteral("未开始");
            item["value"] = m_projectModel->notStartedProjects();
            item["color"] = "#6b7280";
            pieData.append(item);
        }
        
        m_chartViews[0]->setPieData(pieData);
    }
    
    // ==================== 趋势折线图 ====================
    if (m_chartViews[1]) {
        QStringList months = {"1月", "2月", "3月", "4月", "5月", "6月", 
                              "7月", "8月", "9月", "10月", "11月", "12月"};
        QList<int> values = {8, 12, 15, 10, 18, 14, 20, 16, 22, 19, 25, 21};
        m_chartViews[1]->setLineData(months, values, QStringLiteral("新增项目"));
    }
    
    // ==================== 来源柱状图 ====================
    if (m_chartViews[2]) {
        QStringList categories = {""};
        QVariantList barData;
        
        QStringList sources = {"航空工业", "中航机电", "商飞公司", "航发集团", "其他"};
        QStringList colors = {"#3b82f6", "#10b981", "#f59e0b", "#ef4444", "#8b5cf6"};
        QList<int> values = {45, 32, 28, 25, 26};
        
        for (int i = 0; i < sources.size(); ++i) {
            QVariantMap item;
            item["name"] = sources[i];
            item["value"] = values[i];
            item["color"] = colors[i];
            barData.append(item);
        }
        
        m_chartViews[2]->setBarData(categories, barData);
    }
    
    // ==================== 模块分布饼图 ====================
    if (m_moduleModel && m_chartViews[3]) {
        m_chartViews[3]->setPieData(m_moduleModel->getChartData());
    }
}

/**
 * @brief 更新侧边栏
 */
void IndexPageController::updateSidebar()
{
    if (!m_moduleModel || !m_sidebarView) return;
    
    m_sidebarView->setModuleData(m_moduleModel->getAllModules());
}

/**
 * @brief 更新项目表格
 */
void IndexPageController::updateProjectTable()
{
    if (!m_recentProjectModel || !m_projectTable) return;
    
    QList<ProjectRecord> projects = m_recentProjectModel->getAllProjects();
    m_projectTable->setRowCount(projects.size());
    
    // 默认文字颜色
    QString defaultTextColor = m_isDark ? "#D1D5DB" : "#1f2937";
    
    for (int i = 0; i < projects.size(); ++i) {
        const ProjectRecord &p = projects[i];
        
        m_projectTable->setItem(i, 0, new QTableWidgetItem(p.name));
        m_projectTable->setItem(i, 1, new QTableWidgetItem(p.customer));
        m_projectTable->setItem(i, 2, new QTableWidgetItem(p.startDate.toString("yyyy-MM-dd")));
        m_projectTable->setItem(i, 3, new QTableWidgetItem(p.endDate.toString("yyyy-MM-dd")));
        m_projectTable->setItem(i, 4, new QTableWidgetItem(QString("%1万").arg(p.budget, 0, 'f', 1)));
        m_projectTable->setItem(i, 5, new QTableWidgetItem(QString("%1%").arg(p.progress)));
        m_projectTable->setItem(i, 6, new QTableWidgetItem(p.status));
        
        // 设置居中对齐和默认颜色
        for (int j = 0; j < 7; ++j) {
            QTableWidgetItem *item = m_projectTable->item(i, j);
            if (item) {
                item->setTextAlignment(Qt::AlignCenter);
                item->setForeground(QColor(defaultTextColor));
            }
        }
        
        // 状态列使用特殊颜色
        QTableWidgetItem *statusItem = m_projectTable->item(i, 6);
        if (statusItem) {
            QColor statusColor;
            if (p.status == QStringLiteral("进行中")) {
                statusColor = QColor("#3b82f6");  // 蓝色
            } else if (p.status == QStringLiteral("已完成")) {
                statusColor = QColor("#10b981");  // 绿色
            } else if (p.status == QStringLiteral("已暂停")) {
                statusColor = QColor("#f59e0b");  // 橙色
            } else if (p.status == QStringLiteral("已逾期")) {
                statusColor = QColor("#ef4444");  // 红色
            } else if (p.status == QStringLiteral("未开始")) {
                statusColor = QColor("#6b7280");  // 灰色
            } else {
                statusColor = QColor("#374151");  // 默认深灰
            }
            statusItem->setForeground(statusColor);
        }
    }
}

/**
 * @brief 更新关注列表
 */
void IndexPageController::updateAttentionList()
{
    if (!m_attentionModel || !m_attentionList) return;
    
    m_attentionList->clear();
    
    QList<AttentionItem> items = m_attentionModel->getAllItems();
    
    // 根据主题设置默认文字颜色
    QString defaultTextColor = m_isDark ? "#E5E7EB" : "#374151";
    
    for (const AttentionItem &item : items) {
        // 创建自定义widget
        QWidget *widget = new QWidget();
        widget->setMinimumHeight(46);
        widget->setStyleSheet("background: transparent;");
        
        QHBoxLayout *layout = new QHBoxLayout(widget);
        layout->setContentsMargins(12, 14, 12, 14);
        layout->setSpacing(12);
        
        // 彩色圆点
        QLabel *dot = new QLabel();
        dot->setFixedSize(10, 10);
        dot->setStyleSheet(QString("background: %1; border-radius: 5px;").arg(item.dotColor.name()));
        layout->addWidget(dot);
        
        // 文本 - 已逾期(Critical)用红色，其他用默认颜色
        QLabel *text = new QLabel(item.text);
        QString textColor = defaultTextColor;
        if (item.level == AttentionLevel::Critical) {
            textColor = "#ef4444";  // 红色
        }
        text->setStyleSheet(QString("font-size: 13px; color: %1;").arg(textColor));
        layout->addWidget(text, 1);
        
        // 添加到列表
        QListWidgetItem *listItem = new QListWidgetItem();
        listItem->setSizeHint(widget->sizeHint());
        listItem->setData(Qt::UserRole, item.projectId);
        m_attentionList->addItem(listItem);
        m_attentionList->setItemWidget(listItem, widget);
    }
}

/**
 * @brief 更新完成率显示
 */
void IndexPageController::updateCompletionRate()
{
    if (!m_projectModel) return;
    
    int rate = qRound(m_projectModel->completionRate());
    
    if (m_completionRateBar) {
        m_completionRateBar->setValue(rate);
    }
    
    if (m_completionRateLabel) {
        m_completionRateLabel->setText(QString("%1%").arg(rate));
    }
}

/**
 * @brief 更新最后更新时间
 */
void IndexPageController::updateLastUpdateTime()
{
    if (m_lastUpdateLabel) {
        m_lastUpdateLabel->setText(QStringLiteral("更新: %1")
            .arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
    }
}

// ==================== 用户交互响应 ====================

/**
 * @brief 处理模块点击
 */
void IndexPageController::onModuleClicked(const QString &moduleName)
{
    // 根据模块名称导航到对应页面
    emit navigateToPage(moduleName);
}

/**
 * @brief 处理表格双击
 */
void IndexPageController::onTableRowDoubleClicked(int row, int col)
{
    Q_UNUSED(col)
    
    if (!m_recentProjectModel || row < 0) return;
    
    ProjectRecord project = m_recentProjectModel->getProject(row);
    
    // TODO: 导航到项目详情页
    emit showMessage(QStringLiteral("项目详情"), 
                     QStringLiteral("查看项目: %1").arg(project.name), 
                     "info");
}

/**
 * @brief 处理关注项点击
 */
void IndexPageController::onAttentionItemClicked(QListWidgetItem *item)
{
    if (!item) return;
    
    QString projectId = item->data(Qt::UserRole).toString();
    
    // TODO: 导航到项目详情页
    emit showMessage(QStringLiteral("关注项目"), 
                     QStringLiteral("查看项目: %1").arg(projectId), 
                     "info");
}

/**
 * @brief 更新主题
 * @param isDark 是否深色模式
 */
void IndexPageController::updateTheme(bool isDark)
{
    m_isDark = isDark;
    
    // 重新生成关注列表以应用新的颜色
    if (m_attentionModel && m_attentionList) {
        updateAttentionList();
    }
    
    // 重新刷新表格以应用新的颜色
    if (m_recentProjectModel && m_projectTable) {
        updateProjectTable();
    }
}
