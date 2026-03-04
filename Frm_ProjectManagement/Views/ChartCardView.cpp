#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file ChartCardView.cpp
 * @brief 图表卡片视图实现
 * 
 * 封装QtCharts的使用，提供统一的图表创建接口。
 * 支持饼图、折线图、柱状图三种类型。
 */

#include "ChartCardView.h"
#include <QGraphicsDropShadowEffect>

/**
 * @brief 构造函数
 * @param type 图表类型
 * @param parent 父控件
 */
ChartCardView::ChartCardView(ChartType type, QWidget *parent)
    : QFrame(parent)
    , m_titleLabel(nullptr)
    , m_chartView(nullptr)
    , m_chart(nullptr)
    , m_type(type)
    , m_isDark(false)
{
    setupUI();
}

/**
 * @brief 初始化UI布局
 */
void ChartCardView::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->setSpacing(8);
    
    // ==================== 标题 ====================
    m_titleLabel = new QLabel(this);
    m_titleLabel->setStyleSheet("font-size: 15px; font-weight: bold; color: #1f2937;");
    layout->addWidget(m_titleLabel);
    
    // ==================== 图表视图 ====================
    m_chartView = new QChartView(this);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    m_chartView->setStyleSheet("background: transparent;");
    layout->addWidget(m_chartView, 1);
    
    // ==================== 阴影效果 ====================
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 25));
    setGraphicsEffect(shadow);
}

/**
 * @brief 设置标题
 * @param title 标题文本
 */
void ChartCardView::setTitle(const QString &title)
{
    m_title = title;
    if (m_titleLabel) {
        m_titleLabel->setText(title);
    }
}

/**
 * @brief 设置饼图数据
 * @param data 格式：[{"name": "xxx", "value": 10, "color": "#xxx"}, ...]
 */
void ChartCardView::setPieData(const QVariantList &data)
{
    m_pieData = data;
    createPieChart(data);
}

/**
 * @brief 设置折线图数据
 * @param categories X轴分类
 * @param values Y轴数值
 * @param seriesName 系列名称
 */
void ChartCardView::setLineData(const QStringList &categories, const QList<int> &values, const QString &seriesName)
{
    m_lineCategories = categories;
    m_lineValues = values;
    m_lineSeriesName = seriesName;
    createLineChart(categories, values, seriesName);
}

/**
 * @brief 设置柱状图数据
 * @param categories X轴分类
 * @param data 数据列表
 */
void ChartCardView::setBarData(const QStringList &categories, const QVariantList &data)
{
    m_barCategories = categories;
    m_barData = data;
    createBarChart(categories, data);
}

/**
 * @brief 安全地替换图表
 * @param newChart 新图表对象
 * 
 * 修复 QGraphicsScene::removeItem 警告：
 * 1. 先将新图表设置到视图（这会自动处理旧图表的scene关系）
 * 2. 保存旧图表指针
 * 3. 删除旧图表
 */
void ChartCardView::safeReplaceChart(QChart *newChart)
{
    if (!m_chartView || !newChart) return;
    
    // 保存旧图表指针
    QChart *oldChart = m_chart;
    
    // 更新成员变量
    m_chart = newChart;
    
    // 设置新图表到视图（这会自动从scene中移除旧图表）
    m_chartView->setChart(m_chart);
    
    // 安全删除旧图表（此时已经不在任何scene中）
    if (oldChart) {
        oldChart->deleteLater();
    }
    
    // 应用主题
    applyThemeToChart();
}

/**
 * @brief 创建饼图
 * @param data 饼图数据
 */
void ChartCardView::createPieChart(const QVariantList &data)
{
    if (!m_chartView) return;
    
    // 创建饼图系列
    QPieSeries *series = new QPieSeries();
    
    // 添加数据切片
    for (const QVariant &item : data) {
        QVariantMap map = item.toMap();
        QString name = map["name"].toString();
        int value = map["value"].toInt();
        QString color = map["color"].toString();
        
        QPieSlice *slice = series->append(name, value);
        slice->setBrush(QColor(color));
    }
    
    // 如果没有数据，显示占位
    if (series->count() == 0) {
        series->append(QStringLiteral("暂无数据"), 1)->setBrush(QColor("#e5e7eb"));
    }
    
    // 设置标签可见
    series->setLabelsVisible(true);
    series->setLabelsPosition(QPieSlice::LabelOutside);
    
    // 创建图表
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setAlignment(Qt::AlignRight);
    chart->legend()->setFont(QFont("Microsoft YaHei", 10));
    chart->setMargins(QMargins(0, 0, 0, 0));
    chart->setBackgroundVisible(false);
    
    // 安全替换图表
    safeReplaceChart(chart);
}

/**
 * @brief 创建折线图
 * @param categories X轴分类
 * @param values Y轴数值
 * @param seriesName 系列名称
 */
void ChartCardView::createLineChart(const QStringList &categories, const QList<int> &values, const QString &seriesName)
{
    if (!m_chartView || categories.size() != values.size()) return;
    
    // 创建折线系列
    QLineSeries *series = new QLineSeries();
    series->setName(seriesName.isEmpty() ? QStringLiteral("新增项目") : seriesName);
    
    // 添加数据点
    for (int i = 0; i < values.size(); ++i) {
        series->append(i, values[i]);
    }
    
    // 设置线条样式
    QPen pen(QColor("#6366f1"));
    pen.setWidth(3);
    series->setPen(pen);
    
    // 创建图表
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->hide();
    chart->setMargins(QMargins(0, 0, 0, 0));
    chart->setBackgroundVisible(false);
    
    // X轴 - 分类轴
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    
    // Y轴 - 数值轴
    QValueAxis *axisY = new QValueAxis();
    int maxValue = *std::max_element(values.begin(), values.end());
    axisY->setRange(0, maxValue * 1.2);
    axisY->setLabelFormat("%d");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    
    // 安全替换图表
    safeReplaceChart(chart);
}

/**
 * @brief 创建柱状图
 * @param categories X轴分类
 * @param data 柱状图数据
 */
void ChartCardView::createBarChart(const QStringList &categories, const QVariantList &data)
{
    if (!m_chartView) return;
    
    // 创建柱状系列
    QBarSeries *series = new QBarSeries();
    
    // 添加数据
    for (const QVariant &item : data) {
        QVariantMap map = item.toMap();
        QString name = map["name"].toString();
        int value = map["value"].toInt();
        QString color = map["color"].toString();
        
        QBarSet *set = new QBarSet(name);
        *set << value;
        set->setColor(QColor(color));
        series->append(set);
    }
    
    // 创建图表
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->legend()->setFont(QFont("Microsoft YaHei", 9));
    chart->setMargins(QMargins(0, 0, 0, 0));
    chart->setBackgroundVisible(false);
    
    // X轴
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    
    // Y轴
    QValueAxis *axisY = new QValueAxis();
    axisY->setLabelFormat("%d");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    
    // 安全替换图表
    safeReplaceChart(chart);
}

/**
 * @brief 应用主题到图表
 * 
 * 更新图表的颜色以匹配当前主题：
 * - 图例文字颜色
 * - 坐标轴标签颜色
 * - 网格线颜色
 * - 饼图标签颜色
 */
void ChartCardView::applyThemeToChart()
{
    if (!m_chart) return;
    
    // 根据主题确定颜色
    QColor textColor = m_isDark ? QColor("#D1D5DB") : QColor("#1f2937");
    QColor gridColor = m_isDark ? QColor("#3D3D3D") : QColor("#e5e7eb");
    
    // 设置图例颜色
    m_chart->legend()->setLabelColor(textColor);
    
    // 设置坐标轴颜色
    for (QAbstractAxis *axis : m_chart->axes()) {
        axis->setLabelsColor(textColor);
        axis->setGridLineColor(gridColor);
    }
    
    // 饼图标签颜色
    if (m_type == ChartType::Pie) {
        for (QAbstractSeries *s : m_chart->series()) {
            QPieSeries *pie = qobject_cast<QPieSeries*>(s);
            if (pie) {
                for (QPieSlice *slice : pie->slices()) {
                    slice->setLabelColor(textColor);
                }
            }
        }
    }
}

/**
 * @brief 更新主题
 * @param isDark 是否深色模式
 */
void ChartCardView::updateTheme(bool isDark)
{
    m_isDark = isDark;
    
    // 更新卡片背景样式
    setStyleSheet(QString("QFrame { background: %1; border-radius: 12px; }")
        .arg(isDark ? "#2D2D2D" : "#FFFFFF"));
    
    // 更新标题颜色
    if (m_titleLabel) {
        m_titleLabel->setStyleSheet(QString("font-size: 15px; font-weight: bold; color: %1;")
            .arg(isDark ? "#E5E7EB" : "#0f172a"));
    }
    
    // 根据类型重建图表（确保颜色正确）
    switch (m_type) {
        case ChartType::Pie:
            if (!m_pieData.isEmpty()) createPieChart(m_pieData);
            break;
        case ChartType::Line:
            if (!m_lineCategories.isEmpty()) createLineChart(m_lineCategories, m_lineValues, m_lineSeriesName);
            break;
        case ChartType::Bar:
            if (!m_barCategories.isEmpty()) createBarChart(m_barCategories, m_barData);
            break;
    }
}
