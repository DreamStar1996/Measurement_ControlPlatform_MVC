#include "ElaCards.h"
#include <QPainterPath>

// ==================== ElaAcrylicUrlCard ====================
ElaAcrylicUrlCard::ElaAcrylicUrlCard(QWidget* parent)
    : QWidget(parent)
    , m_hoverProgress(0)
    , m_pixmapSize(64, 64)
{
    setFixedSize(180, 80);
    setCursor(Qt::PointingHandCursor);
    
    m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnimation->setDuration(200);
}

void ElaAcrylicUrlCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);
    
    QColor bgColor = eTheme->surfaceColor();
    QColor hoverColor = eTheme->hoverColor();
    QColor blendedBg = QColor(
        bgColor.red() + (hoverColor.red() - bgColor.red()) * m_hoverProgress,
        bgColor.green() + (hoverColor.green() - bgColor.green()) * m_hoverProgress,
        bgColor.blue() + (hoverColor.blue() - bgColor.blue()) * m_hoverProgress
    );
    
    // 背景
    painter.setBrush(blendedBg);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 8, 8);
    
    // 图片
    int imgSize = qMin(m_pixmapSize.width(), height() - 16);
    if (!m_pixmap.isNull()) {
        QRect pixRect(10, (height() - imgSize) / 2, imgSize, imgSize);
        painter.drawPixmap(pixRect, m_pixmap.scaled(imgSize, imgSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    
    // 文字
    int textX = 10 + imgSize + 10;
    painter.setPen(eTheme->textColor());
    QFont titleFont = font();
    titleFont.setPointSize(10);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(QRect(textX, 10, width() - textX - 10, 20), Qt::AlignVCenter | Qt::AlignLeft, m_title);
    
    painter.setPen(eTheme->textSecondaryColor());
    QFont subFont = font();
    subFont.setPointSize(8);
    painter.setFont(subFont);
    painter.drawText(QRect(textX, 32, width() - textX - 10, 40), Qt::AlignTop | Qt::AlignLeft | Qt::TextWordWrap, m_subTitle);
}

void ElaAcrylicUrlCard::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos())) {
        emit urlCardClicked();
        if (m_url.isValid()) {
            QDesktopServices::openUrl(m_url);
        }
    }
    QWidget::mouseReleaseEvent(event);
}

void ElaAcrylicUrlCard::enterEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(1.0);
    m_hoverAnimation->start();
    QWidget::enterEvent(event);
}

void ElaAcrylicUrlCard::leaveEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(0.0);
    m_hoverAnimation->start();
    QWidget::leaveEvent(event);
}

// ==================== ElaImageCard ====================
ElaImageCard::ElaImageCard(QWidget* parent)
    : QWidget(parent)
    , m_borderRadius(8)
    , m_preserveAspectCrop(true)
{
    setMinimumSize(100, 100);
}

void ElaImageCard::setCardImage(const QPixmap& pixmap)
{
    m_pixmap = pixmap;
    update();
}

void ElaImageCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    
    if (m_pixmap.isNull()) {
        painter.setBrush(eTheme->surfaceColor());
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(rect(), m_borderRadius, m_borderRadius);
        return;
    }
    
    QPainterPath path;
    path.addRoundedRect(rect(), m_borderRadius, m_borderRadius);
    painter.setClipPath(path);
    
    if (m_preserveAspectCrop) {
        QPixmap scaled = m_pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        int x = (scaled.width() - width()) / 2;
        int y = (scaled.height() - height()) / 2;
        painter.drawPixmap(0, 0, scaled, x, y, width(), height());
    } else {
        painter.drawPixmap(rect(), m_pixmap.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }
}

// ==================== ElaPopularCard ====================
ElaPopularCard::ElaPopularCard(QWidget* parent)
    : QWidget(parent)
    , m_hoverProgress(0)
    , m_pixmapSize(48, 48)
{
    setFixedSize(320, 100);
    setCursor(Qt::PointingHandCursor);
    
    m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnimation->setDuration(200);
}

void ElaPopularCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);
    
    QColor bgColor = eTheme->surfaceColor();
    QColor hoverColor = eTheme->hoverColor();
    QColor blendedBg = QColor(
        bgColor.red() + (hoverColor.red() - bgColor.red()) * m_hoverProgress,
        bgColor.green() + (hoverColor.green() - bgColor.green()) * m_hoverProgress,
        bgColor.blue() + (hoverColor.blue() - bgColor.blue()) * m_hoverProgress
    );
    
    painter.setBrush(blendedBg);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 8, 8);
    
    // 图片
    if (!m_pixmap.isNull()) {
        QRect pixRect(15, (height() - m_pixmapSize.height()) / 2, m_pixmapSize.width(), m_pixmapSize.height());
        painter.drawPixmap(pixRect, m_pixmap.scaled(m_pixmapSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    
    int textX = 15 + m_pixmapSize.width() + 15;
    
    // 标题
    painter.setPen(eTheme->textColor());
    QFont titleFont = font();
    titleFont.setPointSize(11);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(QRect(textX, 15, width() - textX - 15, 22), Qt::AlignVCenter | Qt::AlignLeft, m_title);
    
    // 副标题
    painter.setPen(eTheme->textSecondaryColor());
    QFont subFont = font();
    subFont.setPointSize(9);
    painter.setFont(subFont);
    painter.drawText(QRect(textX, 38, width() - textX - 15, 18), Qt::AlignVCenter | Qt::AlignLeft, m_subTitle);
    
    // 提示文字
    if (!m_tips.isEmpty()) {
        painter.setPen(eTheme->primaryColor());
        painter.drawText(QRect(textX, 58, width() - textX - 15, 18), Qt::AlignVCenter | Qt::AlignLeft, m_tips);
    }
}

void ElaPopularCard::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos())) {
        emit popularCardClicked();
    }
    QWidget::mouseReleaseEvent(event);
}

void ElaPopularCard::enterEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(1.0);
    m_hoverAnimation->start();
    QWidget::enterEvent(event);
}

void ElaPopularCard::leaveEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(0.0);
    m_hoverAnimation->start();
    QWidget::leaveEvent(event);
}

// ==================== ElaPromotionCard ====================
ElaPromotionCard::ElaPromotionCard(QWidget* parent)
    : QWidget(parent)
    , m_hoverProgress(0)
    , m_pixmapSize(200, 120)
    , m_pixmapRatio(0.5)
{
    setFixedSize(400, 140);
    setCursor(Qt::PointingHandCursor);
    
    m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnimation->setDuration(200);
}

void ElaPromotionCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);
    
    QColor bgColor = eTheme->surfaceColor();
    QColor hoverColor = eTheme->hoverColor();
    QColor blendedBg = QColor(
        bgColor.red() + (hoverColor.red() - bgColor.red()) * m_hoverProgress,
        bgColor.green() + (hoverColor.green() - bgColor.green()) * m_hoverProgress,
        bgColor.blue() + (hoverColor.blue() - bgColor.blue()) * m_hoverProgress
    );
    
    painter.setBrush(blendedBg);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 8, 8);
    
    int pixWidth = width() * m_pixmapRatio;
    
    // 图片
    if (!m_pixmap.isNull()) {
        QPainterPath clipPath;
        clipPath.addRoundedRect(QRect(0, 0, pixWidth, height()), 8, 8);
        painter.setClipPath(clipPath);
        painter.drawPixmap(0, 0, m_pixmap.scaled(pixWidth, height(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        painter.setClipping(false);
    }
    
    int textX = pixWidth + 15;
    
    // 小标题
    painter.setPen(eTheme->primaryColor());
    QFont smallFont = font();
    smallFont.setPointSize(8);
    painter.setFont(smallFont);
    painter.drawText(QRect(textX, 15, width() - textX - 15, 16), Qt::AlignVCenter | Qt::AlignLeft, m_promotionTitle);
    
    // 主标题
    painter.setPen(eTheme->textColor());
    QFont titleFont = font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(QRect(textX, 35, width() - textX - 15, 28), Qt::AlignVCenter | Qt::AlignLeft, m_mainTitle);
    
    // 副标题
    painter.setPen(eTheme->textSecondaryColor());
    QFont subFont = font();
    subFont.setPointSize(9);
    painter.setFont(subFont);
    painter.drawText(QRect(textX, 65, width() - textX - 15, 60), Qt::AlignTop | Qt::AlignLeft | Qt::TextWordWrap, m_subTitle);
}

void ElaPromotionCard::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos())) {
        emit promotionCardClicked();
    }
    QWidget::mouseReleaseEvent(event);
}

void ElaPromotionCard::enterEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(1.0);
    m_hoverAnimation->start();
    QWidget::enterEvent(event);
}

void ElaPromotionCard::leaveEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(0.0);
    m_hoverAnimation->start();
    QWidget::leaveEvent(event);
}

// ==================== ElaReminderCard ====================
ElaReminderCard::ElaReminderCard(QWidget* parent)
    : QWidget(parent)
    , m_hoverProgress(0)
    , m_pixmapSize(48, 48)
    , m_borderRadius(8)
{
    setFixedSize(280, 70);
    setCursor(Qt::PointingHandCursor);
    
    m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnimation->setDuration(200);
}

void ElaReminderCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);
    
    QColor bgColor = eTheme->surfaceColor();
    QColor hoverColor = eTheme->hoverColor();
    QColor blendedBg = QColor(
        bgColor.red() + (hoverColor.red() - bgColor.red()) * m_hoverProgress,
        bgColor.green() + (hoverColor.green() - bgColor.green()) * m_hoverProgress,
        bgColor.blue() + (hoverColor.blue() - bgColor.blue()) * m_hoverProgress
    );
    
    painter.setBrush(blendedBg);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), m_borderRadius, m_borderRadius);
    
    // 图片
    if (!m_pixmap.isNull()) {
        QRect pixRect(12, (height() - m_pixmapSize.height()) / 2, m_pixmapSize.width(), m_pixmapSize.height());
        painter.drawPixmap(pixRect, m_pixmap.scaled(m_pixmapSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    
    int textX = 12 + m_pixmapSize.width() + 12;
    
    // 标题
    painter.setPen(eTheme->textColor());
    QFont titleFont = font();
    titleFont.setPointSize(10);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(QRect(textX, 12, width() - textX - 12, 20), Qt::AlignVCenter | Qt::AlignLeft, m_title);
    
    // 副标题
    painter.setPen(eTheme->textSecondaryColor());
    QFont subFont = font();
    subFont.setPointSize(9);
    painter.setFont(subFont);
    painter.drawText(QRect(textX, 34, width() - textX - 12, 24), Qt::AlignVCenter | Qt::AlignLeft, m_subTitle);
}

void ElaReminderCard::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos())) {
        emit clicked();
    }
    QWidget::mouseReleaseEvent(event);
}

void ElaReminderCard::enterEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(1.0);
    m_hoverAnimation->start();
    QWidget::enterEvent(event);
}

void ElaReminderCard::leaveEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(0.0);
    m_hoverAnimation->start();
    QWidget::leaveEvent(event);
}

// ==================== ElaPromotionView ====================
ElaPromotionView::ElaPromotionView(QWidget* parent)
    : QWidget(parent)
    , m_currentIndex(0)
    , m_autoScrollInterval(3000)
    , m_isAutoScroll(false)
    , m_scrollOffset(0)
{
    setMinimumSize(400, 200);
    
    m_autoScrollTimer = new QTimer(this);
    connect(m_autoScrollTimer, &QTimer::timeout, this, &ElaPromotionView::onAutoScrollTimeout);
    
    m_scrollAnimation = new QPropertyAnimation(this, "", this);
    m_scrollAnimation->setDuration(300);
}

void ElaPromotionView::setCardPixmapList(const QList<QPixmap>& pixmapList)
{
    m_pixmapList = pixmapList;
    m_currentIndex = 0;
    update();
}

void ElaPromotionView::appendCardPixmap(const QPixmap& pixmap)
{
    m_pixmapList.append(pixmap);
    update();
}

void ElaPromotionView::removeCardPixmap(int index)
{
    if (index >= 0 && index < m_pixmapList.size()) {
        m_pixmapList.removeAt(index);
        if (m_currentIndex >= m_pixmapList.size()) {
            m_currentIndex = qMax(0, m_pixmapList.size() - 1);
        }
        update();
    }
}

void ElaPromotionView::clearCardPixmaps()
{
    m_pixmapList.clear();
    m_currentIndex = 0;
    update();
}

void ElaPromotionView::setIsAutoScroll(bool isAuto)
{
    m_isAutoScroll = isAuto;
    if (isAuto && m_pixmapList.size() > 1) {
        m_autoScrollTimer->start(m_autoScrollInterval);
    } else {
        m_autoScrollTimer->stop();
    }
}

void ElaPromotionView::setCurrentIndex(int index)
{
    if (index >= 0 && index < m_pixmapList.size() && index != m_currentIndex) {
        m_currentIndex = index;
        emit currentIndexChanged(index);
        update();
    }
}

void ElaPromotionView::onAutoScrollTimeout()
{
    if (m_pixmapList.size() > 1) {
        int nextIndex = (m_currentIndex + 1) % m_pixmapList.size();
        setCurrentIndex(nextIndex);
    }
}

void ElaPromotionView::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    
    // 背景
    painter.setBrush(eTheme->surfaceColor());
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 8, 8);
    
    if (m_pixmapList.isEmpty()) return;
    
    // 当前图片
    QPainterPath clipPath;
    clipPath.addRoundedRect(rect(), 8, 8);
    painter.setClipPath(clipPath);
    
    if (m_currentIndex < m_pixmapList.size()) {
        QPixmap scaled = m_pixmapList[m_currentIndex].scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        int x = (scaled.width() - width()) / 2;
        int y = (scaled.height() - height()) / 2;
        painter.drawPixmap(0, 0, scaled, x, y, width(), height());
    }
    
    painter.setClipping(false);
    
    // 指示器
    if (m_pixmapList.size() > 1) {
        int dotSize = 8;
        int spacing = 12;
        int totalWidth = m_pixmapList.size() * dotSize + (m_pixmapList.size() - 1) * (spacing - dotSize);
        int startX = (width() - totalWidth) / 2;
        int y = height() - 20;
        
        for (int i = 0; i < m_pixmapList.size(); i++) {
            painter.setBrush(i == m_currentIndex ? eTheme->primaryColor() : QColor(255, 255, 255, 150));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(startX + i * spacing, y, dotSize, dotSize);
        }
    }
}

void ElaPromotionView::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos())) {
        emit promotionClicked(m_currentIndex);
    }
    QWidget::mouseReleaseEvent(event);
}

void ElaPromotionView::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    update();
}
