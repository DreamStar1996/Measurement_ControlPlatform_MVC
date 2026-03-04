#include <QApplication>
#include <QFontDatabase>
#include <QOperatingSystemVersion>
#include <QDebug>
#include "Index_MainFrame.h"

int main(int argc, char *argv[])
{
    // Win7兼容性设置 - 只在Win8及以上启用高DPI
#if defined(Q_OS_WIN)
    QOperatingSystemVersion current = QOperatingSystemVersion::current();
    
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 6, 0))
    if (current >= QOperatingSystemVersion::Windows8) {
        QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
        QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
        qDebug() << "High DPI scaling enabled for" << current.name();
    } else {
        qDebug() << "High DPI scaling disabled for Win7 compatibility";
    }
    #endif
#else
    // 非Windows系统正常启用高DPI
    #if (QT_VERSION >= QT_VERSION_CHECK(5, 6, 0))
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    #endif
#endif

    QApplication a(argc, argv);
    a.setApplicationName("测控系统管理平台");
    a.setApplicationVersion("1.0.2");  // 版本号更新
    a.setOrganizationName("庆安航空电子有限公司");
    
    // 设置字体 - Win7兼容版本
    QFont font;
    QFontDatabase fontDb;
    QStringList families = fontDb.families();
    
    // 按优先级选择可用字体
    QString selectedFont;
    if (families.contains("Microsoft YaHei")) {
        selectedFont = "Microsoft YaHei";
    } else if (families.contains("Microsoft YaHei UI")) {
        selectedFont = "Microsoft YaHei UI";
    } else if (families.contains("SimHei")) {
        selectedFont = "SimHei";  // 黑体
    } else if (families.contains("SimSun")) {
        selectedFont = "SimSun";  // 宋体
    } else {
        selectedFont = a.font().family();  // 使用系统默认
    }
    
    qDebug() << "Available fonts:" << families.size();
    qDebug() << "Selected font:" << selectedFont;
    
    font.setFamily(selectedFont);
    font.setPointSize(10);
    a.setFont(font);
    
    // 通过全局样式表确保所有控件使用选定字体
    a.setStyleSheet(QString("* { font-family: '%1'; }").arg(selectedFont));
    
    // 创建并显示主窗口
    Index_MainFrame w;
    w.show();
    
    qDebug() << "Application started successfully";
    
    return a.exec();
}
