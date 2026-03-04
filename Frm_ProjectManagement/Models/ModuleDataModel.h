#ifndef MODULEDATAMODEL_H
#define MODULEDATAMODEL_H

/**
 * @file ModuleDataModel.h
 * @brief 模块统计数据模型 - MVC架构中的Model层
 * 
 * 职责：
 * 1. 存储各模块/板卡的数量统计
 * 2. 提供模块数据访问接口
 * 3. 支持按分类获取数据
 */

#include <QObject>
#include <QMap>
#include <QString>
#include <QVariantList>
#include <QColor>

/**
 * @struct ModuleInfo
 * @brief 模块信息结构体
 */
struct ModuleInfo
{
    QString name;       ///< 模块名称
    QString category;   ///< 所属分类
    int count;          ///< 数量
    QColor color;       ///< 显示颜色（用于图表）
    
    ModuleInfo() : count(0) {}
    ModuleInfo(const QString &n, const QString &c, int cnt, const QColor &clr = Qt::gray)
        : name(n), category(c), count(cnt), color(clr) {}
};

/**
 * @class ModuleDataModel
 * @brief 模块统计数据模型类
 * 
 * 管理各类模块/板卡的统计信息：
 * - 板卡类（极光电子、凯瑞测控）
 * - 结构类（机柜、便携式工控机、一体机）
 * - 总体类（IPC、PIM、UCB、上位机+下位机、软件）
 */
class ModuleDataModel : public QObject
{
    Q_OBJECT

public:
    explicit ModuleDataModel(QObject *parent = nullptr);
    
    // ==================== 板卡类数据访问 ====================
    int jiGuangCount() const { return m_jiGuangCount; }
    int kaiRuiCount() const { return m_kaiRuiCount; }
    
    // ==================== 结构类数据访问 ====================
    int cabinetCount() const { return m_cabinetCount; }
    int industrialCount() const { return m_industrialCount; }
    int integrationCount() const { return m_integrationCount; }
    
    // ==================== 总体类数据访问 ====================
    int ipcCount() const { return m_ipcCount; }
    int pimCount() const { return m_pimCount; }
    int ucbCount() const { return m_ucbCount; }
    int upperLowerCount() const { return m_upperLowerCount; }
    int softwareCount() const { return m_softwareCount; }
    
    /**
     * @brief 获取所有模块信息列表
     * @return 模块信息列表，用于侧边栏显示
     */
    QList<ModuleInfo> getAllModules() const;
    
    /**
     * @brief 按分类获取模块信息
     * @param category 分类名称（"板卡类"、"结构类"、"总体类"）
     * @return 该分类下的模块信息列表
     */
    QList<ModuleInfo> getModulesByCategory(const QString &category) const;
    
    /**
     * @brief 获取用于图表的数据
     * @return QVariantList格式的数据，便于图表组件使用
     */
    QVariantList getChartData() const;

public slots:
    /** @brief 从数据源加载数据 */
    void loadData();
    
    /** @brief 刷新数据 */
    void refresh();

signals:
    /** @brief 数据变化信号 */
    void dataChanged();

private:
    // ==================== 板卡类统计 ====================
    int m_jiGuangCount;     ///< 极光电子板卡数
    int m_kaiRuiCount;      ///< 凯瑞测控板卡数
    
    // ==================== 结构类统计 ====================
    int m_cabinetCount;     ///< 机柜数量
    int m_industrialCount;  ///< 便携式工控机数量
    int m_integrationCount; ///< 便携式一体机数量
    
    // ==================== 总体类统计 ====================
    int m_ipcCount;         ///< IPC数量
    int m_pimCount;         ///< PIM数量
    int m_ucbCount;         ///< UCB数量
    int m_upperLowerCount;  ///< 上位机+下位机数量
    int m_softwareCount;    ///< 纯软件数量
};

#endif // MODULEDATAMODEL_H
