#include "ElaTheme.h"
#include <QPainter>
#include <QPainterPath>

ElaTheme* ElaTheme::s_instance = nullptr;

ElaTheme* ElaTheme::getInstance()
{
    if (!s_instance) {
        s_instance = new ElaTheme();
    }
    return s_instance;
}

ElaTheme::ElaTheme(QObject* parent)
    : QObject(parent)
    , m_themeMode(ElaThemeType::Light)
{
    initLightTheme();
    initDarkTheme();
}

ElaTheme::~ElaTheme()
{
}

void ElaTheme::initLightTheme()
{
    m_lightColors[ElaThemeType::ScrollBarHandle] = QColor(0xC0, 0xC0, 0xC0);
    m_lightColors[ElaThemeType::WindowBase] = QColor(0xF3, 0xF3, 0xF3);
    m_lightColors[ElaThemeType::WindowCentralStackBase] = QColor(0xFF, 0xFF, 0xFF);
    m_lightColors[ElaThemeType::PrimaryNormal] = QColor(0x00, 0x78, 0xD4);
    m_lightColors[ElaThemeType::PrimaryHover] = QColor(0x00, 0x6C, 0xBE);
    m_lightColors[ElaThemeType::PrimaryPress] = QColor(0x00, 0x5A, 0x9E);
    m_lightColors[ElaThemeType::PopupBorder] = QColor(0xE5, 0xE5, 0xE5);
    m_lightColors[ElaThemeType::PopupBorderHover] = QColor(0xD5, 0xD5, 0xD5);
    m_lightColors[ElaThemeType::PopupBase] = QColor(0xFC, 0xFC, 0xFC);
    m_lightColors[ElaThemeType::PopupHover] = QColor(0xF5, 0xF5, 0xF5);
    m_lightColors[ElaThemeType::DialogBase] = QColor(0xF3, 0xF3, 0xF3);
    m_lightColors[ElaThemeType::DialogLayoutArea] = QColor(0xFF, 0xFF, 0xFF);
    m_lightColors[ElaThemeType::BasicText] = QColor(0x1A, 0x1A, 0x1A);
    m_lightColors[ElaThemeType::BasicTextInvert] = QColor(0xFF, 0xFF, 0xFF);
    m_lightColors[ElaThemeType::BasicDetailsText] = QColor(0x60, 0x60, 0x60);
    m_lightColors[ElaThemeType::BasicTextNoFocus] = QColor(0x80, 0x80, 0x80);
    m_lightColors[ElaThemeType::BasicTextDisable] = QColor(0xA0, 0xA0, 0xA0);
    m_lightColors[ElaThemeType::BasicTextPress] = QColor(0x00, 0x5A, 0x9E);
    m_lightColors[ElaThemeType::BasicBorder] = QColor(0xE5, 0xE5, 0xE5);
    m_lightColors[ElaThemeType::BasicBorderDeep] = QColor(0xD0, 0xD0, 0xD0);
    m_lightColors[ElaThemeType::BasicBorderHover] = QColor(0xC0, 0xC0, 0xC0);
    m_lightColors[ElaThemeType::BasicBase] = QColor(0xFF, 0xFF, 0xFF);
    m_lightColors[ElaThemeType::BasicBaseDeep] = QColor(0xF5, 0xF5, 0xF5);
    m_lightColors[ElaThemeType::BasicDisable] = QColor(0xF0, 0xF0, 0xF0);
    m_lightColors[ElaThemeType::BasicHover] = QColor(0xF5, 0xF5, 0xF5);
    m_lightColors[ElaThemeType::BasicPress] = QColor(0xE8, 0xE8, 0xE8);
    m_lightColors[ElaThemeType::BasicSelectedHover] = QColor(0xE0, 0xE0, 0xE0);
    m_lightColors[ElaThemeType::BasicBaseLine] = QColor(0xE5, 0xE5, 0xE5);
    m_lightColors[ElaThemeType::BasicHemline] = QColor(0xE0, 0xE0, 0xE0);
    m_lightColors[ElaThemeType::BasicIndicator] = QColor(0x00, 0x78, 0xD4);
    m_lightColors[ElaThemeType::BasicChute] = QColor(0xF0, 0xF0, 0xF0);
    m_lightColors[ElaThemeType::BasicAlternating] = QColor(0xFA, 0xFA, 0xFA);
    m_lightColors[ElaThemeType::BasicBaseAlpha] = QColor(255, 255, 255, 200);
    m_lightColors[ElaThemeType::BasicBaseDeepAlpha] = QColor(245, 245, 245, 200);
    m_lightColors[ElaThemeType::BasicHoverAlpha] = QColor(0, 0, 0, 10);
    m_lightColors[ElaThemeType::BasicPressAlpha] = QColor(0, 0, 0, 20);
    m_lightColors[ElaThemeType::BasicSelectedAlpha] = QColor(0, 0, 0, 15);
    m_lightColors[ElaThemeType::BasicSelectedHoverAlpha] = QColor(0, 0, 0, 25);
    m_lightColors[ElaThemeType::StatusDanger] = QColor(0xE8, 0x11, 0x23);
    m_lightColors[ElaThemeType::ToggleSwitchNoToggledCenter] = QColor(0x5A, 0x5A, 0x5A);
}

void ElaTheme::initDarkTheme()
{
    m_darkColors[ElaThemeType::ScrollBarHandle] = QColor(0x60, 0x60, 0x60);
    m_darkColors[ElaThemeType::WindowBase] = QColor(0x20, 0x20, 0x20);
    m_darkColors[ElaThemeType::WindowCentralStackBase] = QColor(0x28, 0x28, 0x28);
    m_darkColors[ElaThemeType::PrimaryNormal] = QColor(0x60, 0xCD, 0xFF);
    m_darkColors[ElaThemeType::PrimaryHover] = QColor(0x70, 0xD7, 0xFF);
    m_darkColors[ElaThemeType::PrimaryPress] = QColor(0x50, 0xC0, 0xF0);
    m_darkColors[ElaThemeType::PopupBorder] = QColor(0x45, 0x45, 0x45);
    m_darkColors[ElaThemeType::PopupBorderHover] = QColor(0x55, 0x55, 0x55);
    m_darkColors[ElaThemeType::PopupBase] = QColor(0x2C, 0x2C, 0x2C);
    m_darkColors[ElaThemeType::PopupHover] = QColor(0x38, 0x38, 0x38);
    m_darkColors[ElaThemeType::DialogBase] = QColor(0x2C, 0x2C, 0x2C);
    m_darkColors[ElaThemeType::DialogLayoutArea] = QColor(0x28, 0x28, 0x28);
    m_darkColors[ElaThemeType::BasicText] = QColor(0xFA, 0xFA, 0xFA);
    m_darkColors[ElaThemeType::BasicTextInvert] = QColor(0x1A, 0x1A, 0x1A);
    m_darkColors[ElaThemeType::BasicDetailsText] = QColor(0xB0, 0xB0, 0xB0);
    m_darkColors[ElaThemeType::BasicTextNoFocus] = QColor(0x80, 0x80, 0x80);
    m_darkColors[ElaThemeType::BasicTextDisable] = QColor(0x60, 0x60, 0x60);
    m_darkColors[ElaThemeType::BasicTextPress] = QColor(0x60, 0xCD, 0xFF);
    m_darkColors[ElaThemeType::BasicBorder] = QColor(0x45, 0x45, 0x45);
    m_darkColors[ElaThemeType::BasicBorderDeep] = QColor(0x55, 0x55, 0x55);
    m_darkColors[ElaThemeType::BasicBorderHover] = QColor(0x65, 0x65, 0x65);
    m_darkColors[ElaThemeType::BasicBase] = QColor(0x28, 0x28, 0x28);
    m_darkColors[ElaThemeType::BasicBaseDeep] = QColor(0x20, 0x20, 0x20);
    m_darkColors[ElaThemeType::BasicDisable] = QColor(0x35, 0x35, 0x35);
    m_darkColors[ElaThemeType::BasicHover] = QColor(0x35, 0x35, 0x35);
    m_darkColors[ElaThemeType::BasicPress] = QColor(0x30, 0x30, 0x30);
    m_darkColors[ElaThemeType::BasicSelectedHover] = QColor(0x40, 0x40, 0x40);
    m_darkColors[ElaThemeType::BasicBaseLine] = QColor(0x45, 0x45, 0x45);
    m_darkColors[ElaThemeType::BasicHemline] = QColor(0x40, 0x40, 0x40);
    m_darkColors[ElaThemeType::BasicIndicator] = QColor(0x60, 0xCD, 0xFF);
    m_darkColors[ElaThemeType::BasicChute] = QColor(0x30, 0x30, 0x30);
    m_darkColors[ElaThemeType::BasicAlternating] = QColor(0x2A, 0x2A, 0x2A);
    m_darkColors[ElaThemeType::BasicBaseAlpha] = QColor(40, 40, 40, 200);
    m_darkColors[ElaThemeType::BasicBaseDeepAlpha] = QColor(32, 32, 32, 200);
    m_darkColors[ElaThemeType::BasicHoverAlpha] = QColor(255, 255, 255, 15);
    m_darkColors[ElaThemeType::BasicPressAlpha] = QColor(255, 255, 255, 25);
    m_darkColors[ElaThemeType::BasicSelectedAlpha] = QColor(255, 255, 255, 20);
    m_darkColors[ElaThemeType::BasicSelectedHoverAlpha] = QColor(255, 255, 255, 30);
    m_darkColors[ElaThemeType::StatusDanger] = QColor(0xFF, 0x45, 0x45);
    m_darkColors[ElaThemeType::ToggleSwitchNoToggledCenter] = QColor(0xB0, 0xB0, 0xB0);
}

void ElaTheme::setThemeMode(ElaThemeType::ThemeMode themeMode)
{
    if (m_themeMode != themeMode) {
        m_themeMode = themeMode;
        emit themeModeChanged(themeMode);
    }
}

ElaThemeType::ThemeMode ElaTheme::getThemeMode() const
{
    return m_themeMode;
}

void ElaTheme::setThemeColor(ElaThemeType::ThemeMode themeMode,
                             ElaThemeType::ThemeColor themeColor,
                             QColor newColor)
{
    if (themeMode == ElaThemeType::Light) {
        m_lightColors[themeColor] = newColor;
    } else {
        m_darkColors[themeColor] = newColor;
    }
}

const QColor& ElaTheme::getThemeColor(ElaThemeType::ThemeMode themeMode,
                                      ElaThemeType::ThemeColor themeColor)
{
    if (themeMode == ElaThemeType::Light) {
        return m_lightColors[themeColor];
    } else {
        return m_darkColors[themeColor];
    }
}

void ElaTheme::drawEffectShadow(QPainter* painter, QRect widgetRect,
                                int shadowBorderWidth, int borderRadius)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    
    QColor shadowColor(0, 0, 0, 30);
    for (int i = shadowBorderWidth; i > 0; --i) {
        QRect shadowRect = widgetRect.adjusted(-i, -i, i, i);
        shadowColor.setAlpha(30 - i * 3);
        painter->setPen(Qt::NoPen);
        painter->setBrush(shadowColor);
        painter->drawRoundedRect(shadowRect, borderRadius + i, borderRadius + i);
    }
    
    painter->restore();
}

QColor ElaTheme::primaryColor() const
{
    return m_themeMode == ElaThemeType::Light 
           ? m_lightColors[ElaThemeType::PrimaryNormal]
           : m_darkColors[ElaThemeType::PrimaryNormal];
}

QColor ElaTheme::backgroundColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::WindowBase]
           : m_darkColors[ElaThemeType::WindowBase];
}

QColor ElaTheme::surfaceColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::WindowCentralStackBase]
           : m_darkColors[ElaThemeType::WindowCentralStackBase];
}

QColor ElaTheme::textColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::BasicText]
           : m_darkColors[ElaThemeType::BasicText];
}

QColor ElaTheme::textSecondaryColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::BasicDetailsText]
           : m_darkColors[ElaThemeType::BasicDetailsText];
}

QColor ElaTheme::borderColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::BasicBorder]
           : m_darkColors[ElaThemeType::BasicBorder];
}

QColor ElaTheme::hoverColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::BasicHover]
           : m_darkColors[ElaThemeType::BasicHover];
}

QColor ElaTheme::pressedColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::BasicPress]
           : m_darkColors[ElaThemeType::BasicPress];
}

QColor ElaTheme::selectedColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::BasicSelectedHover]
           : m_darkColors[ElaThemeType::BasicSelectedHover];
}

QColor ElaTheme::indicatorColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::BasicIndicator]
           : m_darkColors[ElaThemeType::BasicIndicator];
}

QColor ElaTheme::dangerColor() const
{
    return m_themeMode == ElaThemeType::Light
           ? m_lightColors[ElaThemeType::StatusDanger]
           : m_darkColors[ElaThemeType::StatusDanger];
}
