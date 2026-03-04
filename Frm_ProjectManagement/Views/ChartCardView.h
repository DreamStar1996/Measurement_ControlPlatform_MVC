#ifndef CHARTCARDVIEW_H
#define CHARTCARDVIEW_H

/**
 * @file ChartCardView.h
 * @brief 图表卡片视图组件 - MVC架构中的View层
 * 
 * 职责：
 * 1. 显示各类图表（饼图、折线图、柱状图）
 * 2. 支持主题切换
 * 3. 提供统一的数据接口
 */

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QLineSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>
#include <QVariantList>

QT_CHARTS_USE_NAMESPACE

/**
 * @enum ChartType
 * @brief 图表类型枚举
 */
enum class ChartType
{
    Pie,        ///< 饼图
    Line,       ///< 折线图
    Bar         ///< 柱状图
};

/**
 * @class ChartCardView
 * @brief 图表卡片视图类
 * 
 * 封装QtCharts的使用，提供：
 * - 统一的图表创建接口
 * - 主题适配
 * - 数据更新
 */
class ChartCardView : public QFrame
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param type 图表类型
     * @param parent 父控件
     */
    explicit ChartCardView(ChartType type, QWidget *parent = nullptr);
    
    /**
     * @brief 设置图表标题
     * @param title 标题文本
     */
    void setTitle(const QString &title);
    
    /**
     * @brief 设置饼图数据
     * @param data 数据列表，格式：[{name, value, color}, ...]
     */
    void setPieData(const QVariantList &data);
    
    /**
     * @brief 设置折线图数据
     * @param categories X轴分类（如月份）
     * @param values Y轴数值
     * @param seriesName 系列名称
     */
    void setLineData(const QStringList &categories, const QList<int> &values, const QString &seriesName = QString());
    
    /**
     * @brief 设置柱状图数据
     * @param categories X轴分类
     * @param data 数据列表，格式：[{name, value, color}, ...]
     */
    void setBarData(const QStringList &categories, const QVariantList &data);
    
    /**
     * @brief 更新主题样式
     * @param isDark 是否深色主题
     */
    void updateTheme(bool isDark);
    
    /**
     * @brief 获取图表类型
     */
    ChartType chartType() const { return m_type; }

private:
    /**
     * @brief 初始化UI布局
     */
    void setupUI();
    
    /**
     * @brief 创建饼图
     */
    void createPieChart(const QVariantList &data);
    
    /**
     * @brief 创建折线图
     */
    void createLineChart(const QStringList &categories, const QList<int> &values, const QString &seriesName);
    
    /**
     * @brief 创建柱状图
     */
    void createBarChart(const QStringList &categories, const QVariantList &data);
    
    /**
     * @brief 安全替换图表（修复QGraphicsScene警告）
     * @param newChart 新图表对象
     */
    void safeReplaceChart(QChart *newChart);
    
    /**
     * @brief 应用主题到图表
     */
    void applyThemeToChart();
    
    // ==================== UI控件 ====================
    QLabel *m_titleLabel;         ///< 标题标签
    QChartView *m_chartView;      ///< 图表视图
    QChart *m_chart;              ///< 图表对象
    
    // ==================== 数据 ====================
    ChartType m_type;             ///< 图表类型
    QString m_title;              ///< 标题
    bool m_isDark;                ///< 是否深色主题
    
    // 缓存的数据，用于主题切换时重建图表
    QVariantList m_pieData;
    QStringList m_lineCategories;
    QList<int> m_lineValues;
    QString m_lineSeriesName;
    QStringList m_barCategories;
    QVariantList m_barData;
};

#endif // CHARTCARDVIEW_H
