#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

/**
 * @file ModuleDataModel.cpp
 * @brief 模块统计数据模型实现
 */

#include "ModuleDataModel.h"
#include <QColor>

/**
 * @brief 构造函数 - 初始化所有计数为0
 */
ModuleDataModel::ModuleDataModel(QObject *parent)
    : QObject(parent)
    , m_jiGuangCount(0)
    , m_kaiRuiCount(0)
    , m_cabinetCount(0)
    , m_industrialCount(0)
    , m_integrationCount(0)
    , m_ipcCount(0)
    , m_pimCount(0)
    , m_ucbCount(0)
    , m_upperLowerCount(0)
    , m_softwareCount(0)
{
}

/**
 * @brief 获取所有模块信息列表
 * @return 包含所有模块信息的列表
 */
QList<ModuleInfo> ModuleDataModel::getAllModules() const
{
    QList<ModuleInfo> modules;
    
    // 板卡类
    modules.append(ModuleInfo(QStringLiteral("极光电子"), QStringLiteral("板卡类"), m_jiGuangCount, QColor("#3b82f6")));
    modules.append(ModuleInfo(QStringLiteral("凯瑞测控"), QStringLiteral("板卡类"), m_kaiRuiCount, QColor("#8b5cf6")));
    
    // 结构类
    modules.append(ModuleInfo(QStringLiteral("机柜"), QStringLiteral("结构类"), m_cabinetCount, QColor("#10b981")));
    modules.append(ModuleInfo(QStringLiteral("便携式工控机"), QStringLiteral("结构类"), m_industrialCount, QColor("#f59e0b")));
    modules.append(ModuleInfo(QStringLiteral("便携式一体机"), QStringLiteral("结构类"), m_integrationCount, QColor("#ef4444")));
    
    // 总体类
    modules.append(ModuleInfo(QStringLiteral("IPC"), QStringLiteral("总体类"), m_ipcCount, QColor("#06b6d4")));
    modules.append(ModuleInfo(QStringLiteral("PIM"), QStringLiteral("总体类"), m_pimCount, QColor("#ec4899")));
    modules.append(ModuleInfo(QStringLiteral("UCB"), QStringLiteral("总体类"), m_ucbCount, QColor("#84cc16")));
    modules.append(ModuleInfo(QStringLiteral("上位机+下位机"), QStringLiteral("总体类"), m_upperLowerCount, QColor("#f97316")));
    modules.append(ModuleInfo(QStringLiteral("纯软件"), QStringLiteral("总体类"), m_softwareCount, QColor("#6366f1")));
    
    return modules;
}

/**
 * @brief 按分类获取模块信息
 * @param category 分类名称
 * @return 该分类下的模块列表
 */
QList<ModuleInfo> ModuleDataModel::getModulesByCategory(const QString &category) const
{
    QList<ModuleInfo> result;
    QList<ModuleInfo> all = getAllModules();
    
    for (const ModuleInfo &info : all) {
        if (info.category == category) {
            result.append(info);
        }
    }
    
    return result;
}

/**
 * @brief 获取用于图表显示的数据
 * @return QVariantList格式数据
 * 
 * 数据格式：
 * [
 *   {"name": "极光电子", "value": 45, "color": "#3b82f6"},
 *   {"name": "凯瑞测控", "value": 38, "color": "#8b5cf6"},
 *   ...
 * ]
 */
QVariantList ModuleDataModel::getChartData() const
{
    QVariantList data;
    QList<ModuleInfo> modules = getAllModules();
    
    for (const ModuleInfo &info : modules) {
        QVariantMap item;
        item["name"] = info.name;
        item["value"] = info.count;
        item["color"] = info.color.name();
        data.append(item);
    }
    
    return data;
}

/**
 * @brief 从数据源加载数据
 * 
 * TODO: 替换为实际数据库查询
 */
void ModuleDataModel::loadData()
{
    // ==================== 模拟数据 ====================
    
    // 板卡类
    m_jiGuangCount = 45;
    m_kaiRuiCount = 38;
    
    // 结构类
    m_cabinetCount = 28;
    m_industrialCount = 15;
    m_integrationCount = 12;
    
    // 总体类
    m_ipcCount = 22;
    m_pimCount = 18;
    m_ucbCount = 14;
    m_upperLowerCount = 25;
    m_softwareCount = 8;
    
    // 通知数据变化
    emit dataChanged();
}

/**
 * @brief 刷新数据
 */
void ModuleDataModel::refresh()
{
    loadData();
}
