#ifndef STATCARDVIEW_H
#define STATCARDVIEW_H

/**
 * @file StatCardView.h
 * @brief 统计卡片视图组件 - MVC架构中的View层
 * 
 * 职责：
 * 1. 显示单个统计指标（标题、数值、副标题）
 * 2. 支持主题切换
 * 3. 只负责展示，不包含业务逻辑
 * 
 * 设计原则：
 * - View层不直接操作数据
 * - 通过setter方法接收数据
 * - 通过信号通知用户交互
 */

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include <QColor>

/**
 * @class StatCardView
 * @brief 统计卡片视图类
 * 
 * 用于显示统计数据的卡片组件，包含：
 * - 标题（如"项目总数"）
 * - 数值（如"156"）
 * - 副标题（如"个项目"）
 * - 强调色装饰
 */
class StatCardView : public QFrame
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父控件
     */
    explicit StatCardView(QWidget *parent = nullptr);
    
    /**
     * @brief 设置卡片标题
     * @param title 标题文本
     */
    void setTitle(const QString &title);
    
    /**
     * @brief 设置显示数值
     * @param value 数值文本（字符串格式，支持带单位）
     */
    void setValue(const QString &value);
    
    /**
     * @brief 设置副标题
     * @param text 副标题文本
     */
    void setSubText(const QString &text);
    
    /**
     * @brief 设置强调色
     * @param color 颜色值
     * 
     * 强调色用于：
     * - 数值文字颜色
     * - 装饰线条
     */
    void setAccentColor(const QColor &color);
    
    /**
     * @brief 更新主题样式
     * @param isDark 是否为深色主题
     */
    void updateTheme(bool isDark);
    
    // ==================== Getters ====================
    QString title() const { return m_title; }
    QString value() const { return m_value; }
    QColor accentColor() const { return m_accentColor; }

signals:
    /**
     * @brief 卡片点击信号
     * 
     * 当用户点击卡片时发射，可用于跳转到详情页
     */
    void clicked();

protected:
    /**
     * @brief 鼠标点击事件
     */
    void mousePressEvent(QMouseEvent *event) override;

private:
    /**
     * @brief 初始化UI布局
     */
    void setupUI();
    
    // ==================== UI控件 ====================
    QLabel *m_titleLabel;     ///< 标题标签
    QLabel *m_valueLabel;     ///< 数值标签
    QLabel *m_subLabel;       ///< 副标题标签
    
    // ==================== 数据 ====================
    QString m_title;          ///< 标题文本
    QString m_value;          ///< 数值文本
    QString m_subText;        ///< 副标题文本
    QColor m_accentColor;     ///< 强调色
    bool m_isDark;            ///< 当前是否深色主题
};

#endif // STATCARDVIEW_H
