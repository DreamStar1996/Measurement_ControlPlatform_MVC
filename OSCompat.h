#ifndef OSCOMPAT_H
#define OSCOMPAT_H

/**
 * @file OSCompat.h
 * @brief 操作系统兼容性检查工具类
 * @details 提供跨平台的操作系统版本检查功能，特别针对Windows 7兼容性
 */

#include <QOperatingSystemVersion>
#include <QSysInfo>

class OSCompat
{
public:
    /**
     * @brief 检查是否为Windows 7系统
     * @return true表示当前系统是Windows 7
     */
    static bool isWindows7() {
#if defined(Q_OS_WIN)
        QOperatingSystemVersion current = QOperatingSystemVersion::current();
        // Windows 7: 版本号 6.1
        return current.majorVersion() == 6 && current.minorVersion() == 1;
#else
        return false;
#endif
    }
    
    /**
     * @brief 检查是否为Windows 7或更高版本
     * @return true表示系统版本 >= Windows 7
     */
    static bool isWindows7OrLater() {
#if defined(Q_OS_WIN)
        QOperatingSystemVersion current = QOperatingSystemVersion::current();
        QOperatingSystemVersion win7(QOperatingSystemVersion::Windows, 6, 1);
        return current >= win7;
#else
        return false;
#endif
    }
    
    /**
     * @brief 检查是否为Windows 8或更高版本
     * @return true表示系统版本 >= Windows 8
     */
    static bool isWindows8OrLater() {
#if defined(Q_OS_WIN)
        QOperatingSystemVersion current = QOperatingSystemVersion::current();
        return current >= QOperatingSystemVersion::Windows8;
#else
        return false;
#endif
    }
    
    /**
     * @brief 检查是否为Windows 10或更高版本
     * @return true表示系统版本 >= Windows 10
     */
    static bool isWindows10OrLater() {
#if defined(Q_OS_WIN)
        QOperatingSystemVersion current = QOperatingSystemVersion::current();
        return current >= QOperatingSystemVersion::Windows10;
#else
        return false;
#endif
    }
    
    /**
     * @brief 获取操作系统版本字符串
     * @return 系统版本描述字符串
     */
    static QString getOSVersionString() {
#if defined(Q_OS_WIN)
        QOperatingSystemVersion current = QOperatingSystemVersion::current();
        return current.name() + " " + QString::number(current.majorVersion()) + 
               "." + QString::number(current.minorVersion());
#else
        return QSysInfo::prettyProductName();
#endif
    }
    
    /**
     * @brief 检查是否支持高DPI缩放
     * @return true表示系统支持高DPI缩放
     * @details Windows 8及以上版本支持较好的高DPI缩放
     */
    static bool supportsHighDpiScaling() {
#if defined(Q_OS_WIN)
        return isWindows8OrLater();
#else
        // 非Windows系统假设都支持
        return true;
#endif
    }
    
    /**
     * @brief 检查是否支持现代视觉效果（如阴影、模糊等）
     * @return true表示系统支持现代视觉效果
     * @details Windows 8及以上和非Windows系统支持较好
     */
    static bool supportsModernVisualEffects() {
#if defined(Q_OS_WIN)
        return isWindows8OrLater();
#else
        return true;
#endif
    }
    
    /**
     * @brief 获取推荐的刷新间隔（毫秒）
     * @return 推荐的UI刷新间隔
     * @details Win7使用较长间隔以节省资源
     */
    static int getRecommendedRefreshInterval() {
#if defined(Q_OS_WIN)
        return isWindows7() ? 1000 : 500;
#else
        return 500;
#endif
    }
    
    /**
     * @brief 检查是否应该启用动画效果
     * @return true表示应该启用动画
     */
    static bool shouldEnableAnimations() {
#if defined(Q_OS_WIN)
        // Win7可能性能较低，减少动画
        return isWindows8OrLater();
#else
        return true;
#endif
    }
    
    /**
     * @brief 获取系统信息摘要
     * @return 包含系统关键信息的字符串
     */
    static QString getSystemInfo() {
        QString info;
        info += "操作系统: " + getOSVersionString() + "\n";
        info += "处理器架构: " + QSysInfo::currentCpuArchitecture() + "\n";
        info += "内核类型: " + QSysInfo::kernelType() + "\n";
        info += "内核版本: " + QSysInfo::kernelVersion() + "\n";
        info += "产品类型: " + QSysInfo::productType() + "\n";
        info += "产品版本: " + QSysInfo::productVersion() + "\n";
        
#if defined(Q_OS_WIN)
        info += "\nWindows特性:\n";
        info += "- 高DPI支持: " + QString(supportsHighDpiScaling() ? "是" : "否") + "\n";
        info += "- 现代视觉效果: " + QString(supportsModernVisualEffects() ? "是" : "否") + "\n";
        info += "- 推荐刷新间隔: " + QString::number(getRecommendedRefreshInterval()) + "ms\n";
#endif
        
        return info;
    }
};

#endif // OSCOMPAT_H
