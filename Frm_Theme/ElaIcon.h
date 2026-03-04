#ifndef ELAICON_H
#define ELAICON_H

#include <QObject>
#include <QFont>
#include <QIcon>
#include <QPixmap>
#include <QColor>
#include <QMap>
#include "ElaDef.h"

#define eIcon ElaIcon::getInstance()

class ElaIcon : public QObject
{
    Q_OBJECT
public:
    static ElaIcon* getInstance();
    
    // 静态便捷方法
    static QFont getIconFont(int pixelSize = 16) { return getInstance()->iconFont(pixelSize); }
    static QIcon getIcon(ElaIconType::IconName icon, int size = 16) { 
        return getInstance()->createIcon(icon, QColor(0, 0, 0), size); 
    }
    static QIcon getIcon(ElaIconType::IconName icon, const QColor& color, int size = 16) { 
        return getInstance()->createIcon(icon, color, size); 
    }
    
    // 实例方法
    QFont iconFont(int pixelSize = 16) const;
    
    // 获取图标字符
    QChar getIconChar(ElaIconType::IconName icon) const;
    QString getIconText(ElaIconType::IconName icon) const;
    
    // 创建图标
    QIcon createIcon(ElaIconType::IconName icon, const QColor& color, int size = 16);
    QPixmap createPixmap(ElaIconType::IconName icon, const QColor& color, int size = 16);
    
    // 获取字体ID
    int fontId() const { return m_fontId; }
    bool isValid() const { return m_fontId >= 0; }
    QString fontFamily() const { return m_fontFamily; }
    
private:
    explicit ElaIcon(QObject* parent = nullptr);
    ~ElaIcon();
    
    void initIconFont();
    
    static ElaIcon* s_instance;
    int m_fontId;
    QString m_fontFamily;
};

#endif // ELAICON_H
