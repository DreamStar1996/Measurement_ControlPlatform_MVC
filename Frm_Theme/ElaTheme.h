#ifndef ELATHEME_H
#define ELATHEME_H

#include <QObject>
#include <QColor>
#include <QMap>
#include "ElaDef.h"

class QPainter;

#define eTheme ElaTheme::getInstance()

class ELA_EXPORT ElaTheme : public QObject
{
    Q_OBJECT
    
public:
    static ElaTheme* getInstance();
    
    void setThemeMode(ElaThemeType::ThemeMode themeMode);
    ElaThemeType::ThemeMode getThemeMode() const;
    bool isDarkMode() const { return m_themeMode == ElaThemeType::Dark; }
    
    void setThemeColor(ElaThemeType::ThemeMode themeMode, 
                       ElaThemeType::ThemeColor themeColor, 
                       QColor newColor);
    const QColor& getThemeColor(ElaThemeType::ThemeMode themeMode, 
                                ElaThemeType::ThemeColor themeColor);
    
    void drawEffectShadow(QPainter* painter, QRect widgetRect, 
                          int shadowBorderWidth, int borderRadius);
    
    QColor primaryColor() const;
    QColor backgroundColor() const;
    QColor surfaceColor() const;
    QColor textColor() const;
    QColor textSecondaryColor() const;
    QColor borderColor() const;
    QColor hoverColor() const;
    QColor pressedColor() const;
    QColor selectedColor() const;
    QColor indicatorColor() const;
    QColor dangerColor() const;
    
signals:
    void themeModeChanged(ElaThemeType::ThemeMode themeMode);
    
private:
    explicit ElaTheme(QObject* parent = nullptr);
    ~ElaTheme();
    
    void initLightTheme();
    void initDarkTheme();
    
    static ElaTheme* s_instance;
    ElaThemeType::ThemeMode m_themeMode;
    
    QMap<ElaThemeType::ThemeColor, QColor> m_lightColors;
    QMap<ElaThemeType::ThemeColor, QColor> m_darkColors;
};

#endif // ELATHEME_H
