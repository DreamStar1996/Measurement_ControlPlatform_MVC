#include "ElaIcon.h"
#include <QPainter>
#include <QFontDatabase>
#include <QDebug>

ElaIcon* ElaIcon::s_instance = nullptr;

ElaIcon* ElaIcon::getInstance()
{
    if (!s_instance) {
        s_instance = new ElaIcon();
    }
    return s_instance;
}

ElaIcon::ElaIcon(QObject* parent)
    : QObject(parent)
    , m_fontId(-1)
{
    initIconFont();
}

ElaIcon::~ElaIcon()
{
}

void ElaIcon::initIconFont()
{
    // 尝试多个路径加载字体
    QStringList fontPaths = {
        ":/ElaWidgetTools/Font/ElaAwesome.ttf",
        ":/Font/ElaAwesome.ttf",
        ":/Frm_Theme/Font/ElaAwesome.ttf"
    };
    
    for (const QString& path : fontPaths) {
        m_fontId = QFontDatabase::addApplicationFont(path);
        if (m_fontId >= 0) {
            QStringList families = QFontDatabase::applicationFontFamilies(m_fontId);
            if (!families.isEmpty()) {
                m_fontFamily = families.first();
                qDebug() << "ElaIcon: Loaded font family:" << m_fontFamily << "from" << path;
                return;
            }
        }
    }
    
    qWarning() << "ElaIcon: Failed to load ElaAwesome.ttf, using fallback font";
    // 使用备用方案
    m_fontFamily = "Segoe MDL2 Assets";
}

QFont ElaIcon::iconFont(int pixelSize) const
{
    QFont font(m_fontFamily);
    font.setPixelSize(pixelSize);
    return font;
}

QChar ElaIcon::getIconChar(ElaIconType::IconName icon) const
{
    return QChar(static_cast<int>(icon));
}

QString ElaIcon::getIconText(ElaIconType::IconName icon) const
{
    return QString(QChar(static_cast<int>(icon)));
}

QIcon ElaIcon::createIcon(ElaIconType::IconName icon, const QColor& color, int size)
{
    return QIcon(createPixmap(icon, color, size));
}

QPixmap ElaIcon::createPixmap(ElaIconType::IconName icon, const QColor& color, int size)
{
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);
    
    QPainter painter(&pixmap);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    QFont font = iconFont(size);
    painter.setFont(font);
    painter.setPen(color);
    
    painter.drawText(QRect(0, 0, size, size), Qt::AlignCenter, getIconText(icon));
    
    return pixmap;
}
