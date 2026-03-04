#ifndef ELACARDS_H
#define ELACARDS_H

#include <QWidget>
#include <QLabel>
#include <QPropertyAnimation>
#include <QPainter>
#include <QMouseEvent>
#include <QTimer>
#include <QUrl>
#include <QDesktopServices>
#include <QList>
#include <QPixmap>
#include "ElaDef.h"
#include "ElaTheme.h"

// ==================== ElaAcrylicUrlCard ====================
class ELA_EXPORT ElaAcrylicUrlCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaAcrylicUrlCard(QWidget* parent = nullptr);
    
    void setUrl(const QUrl& url) { m_url = url; }
    QUrl getUrl() const { return m_url; }
    
    void setCardPixmap(const QPixmap& pixmap) { m_pixmap = pixmap; update(); }
    QPixmap getCardPixmap() const { return m_pixmap; }
    
    void setTitle(const QString& title) { m_title = title; update(); }
    QString getTitle() const { return m_title; }
    
    void setSubTitle(const QString& subTitle) { m_subTitle = subTitle; update(); }
    QString getSubTitle() const { return m_subTitle; }
    
    void setCardPixmapSize(const QSize& size) { m_pixmapSize = size; update(); }
    QSize getCardPixmapSize() const { return m_pixmapSize; }
    
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
    
signals:
    void urlCardClicked();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    QUrl m_url;
    QPixmap m_pixmap;
    QString m_title;
    QString m_subTitle;
    QSize m_pixmapSize;
    qreal m_hoverProgress;
    QPropertyAnimation* m_hoverAnimation;
};

// ==================== ElaImageCard ====================
class ELA_EXPORT ElaImageCard : public QWidget
{
    Q_OBJECT
public:
    explicit ElaImageCard(QWidget* parent = nullptr);
    
    void setCardImage(const QPixmap& pixmap);
    QPixmap getCardImage() const { return m_pixmap; }
    
    void setBorderRadius(int radius) { m_borderRadius = radius; update(); }
    int getBorderRadius() const { return m_borderRadius; }
    
    void setIsPreserveAspectCrop(bool preserve) { m_preserveAspectCrop = preserve; update(); }
    bool getIsPreserveAspectCrop() const { return m_preserveAspectCrop; }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    QPixmap m_pixmap;
    int m_borderRadius;
    bool m_preserveAspectCrop;
};

// ==================== ElaPopularCard ====================
class ELA_EXPORT ElaPopularCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaPopularCard(QWidget* parent = nullptr);
    
    void setTitle(const QString& title) { m_title = title; update(); }
    QString getTitle() const { return m_title; }
    
    void setSubTitle(const QString& subTitle) { m_subTitle = subTitle; update(); }
    QString getSubTitle() const { return m_subTitle; }
    
    void setInteractiveTips(const QString& tips) { m_tips = tips; update(); }
    QString getInteractiveTips() const { return m_tips; }
    
    void setCardPixmap(const QPixmap& pixmap) { m_pixmap = pixmap; update(); }
    QPixmap getCardPixmap() const { return m_pixmap; }
    
    void setCardPixmapSize(const QSize& size) { m_pixmapSize = size; update(); }
    QSize getCardPixmapSize() const { return m_pixmapSize; }
    
    void setDetailedText(const QString& text) { m_detailedText = text; update(); }
    QString getDetailedText() const { return m_detailedText; }
    
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
    
signals:
    void popularCardClicked();
    void popularCardButtonClicked();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    QString m_title;
    QString m_subTitle;
    QString m_tips;
    QString m_detailedText;
    QPixmap m_pixmap;
    QSize m_pixmapSize;
    qreal m_hoverProgress;
    QPropertyAnimation* m_hoverAnimation;
};

// ==================== ElaPromotionCard ====================
class ELA_EXPORT ElaPromotionCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaPromotionCard(QWidget* parent = nullptr);
    
    void setCardTitle(const QString& title) { m_title = title; update(); }
    QString getCardTitle() const { return m_title; }
    
    void setPromotionTitle(const QString& title) { m_promotionTitle = title; update(); }
    QString getPromotionTitle() const { return m_promotionTitle; }
    
    void setTitle(const QString& title) { m_mainTitle = title; update(); }
    QString getTitle() const { return m_mainTitle; }
    
    void setSubTitle(const QString& subTitle) { m_subTitle = subTitle; update(); }
    QString getSubTitle() const { return m_subTitle; }
    
    void setCardPixmap(const QPixmap& pixmap) { m_pixmap = pixmap; update(); }
    QPixmap getCardPixmap() const { return m_pixmap; }
    
    void setHorizontalCardPixmapRatio(qreal ratio) { m_pixmapRatio = ratio; update(); }
    qreal getHorizontalCardPixmapRatio() const { return m_pixmapRatio; }
    
    void setCardPixmapSize(const QSize& size) { m_pixmapSize = size; update(); }
    QSize getCardPixmapSize() const { return m_pixmapSize; }
    
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
    
signals:
    void promotionCardClicked();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    QString m_title;
    QString m_promotionTitle;
    QString m_mainTitle;
    QString m_subTitle;
    QPixmap m_pixmap;
    QSize m_pixmapSize;
    qreal m_pixmapRatio;
    qreal m_hoverProgress;
    QPropertyAnimation* m_hoverAnimation;
};

// ==================== ElaReminderCard ====================
class ELA_EXPORT ElaReminderCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaReminderCard(QWidget* parent = nullptr);
    
    void setTitle(const QString& title) { m_title = title; update(); }
    QString getTitle() const { return m_title; }
    
    void setSubTitle(const QString& subTitle) { m_subTitle = subTitle; update(); }
    QString getSubTitle() const { return m_subTitle; }
    
    void setCardPixmap(const QPixmap& pixmap) { m_pixmap = pixmap; update(); }
    QPixmap getCardPixmap() const { return m_pixmap; }
    
    void setCardPixmapSize(const QSize& size) { m_pixmapSize = size; update(); }
    QSize getCardPixmapSize() const { return m_pixmapSize; }
    
    void setBorderRadius(int radius) { m_borderRadius = radius; update(); }
    int getBorderRadius() const { return m_borderRadius; }
    
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
    
signals:
    void clicked();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    QString m_title;
    QString m_subTitle;
    QPixmap m_pixmap;
    QSize m_pixmapSize;
    int m_borderRadius;
    qreal m_hoverProgress;
    QPropertyAnimation* m_hoverAnimation;
};

// ==================== ElaPromotionView ====================
class ELA_EXPORT ElaPromotionView : public QWidget
{
    Q_OBJECT
public:
    explicit ElaPromotionView(QWidget* parent = nullptr);
    
    void setCardPixmapList(const QList<QPixmap>& pixmapList);
    void appendCardPixmap(const QPixmap& pixmap);
    void removeCardPixmap(int index);
    void clearCardPixmaps();
    
    void setAutoScrollInterval(int msec) { m_autoScrollInterval = msec; }
    int getAutoScrollInterval() const { return m_autoScrollInterval; }
    
    void setIsAutoScroll(bool isAuto);
    bool getIsAutoScroll() const { return m_isAutoScroll; }
    
    void setCurrentIndex(int index);
    int getCurrentIndex() const { return m_currentIndex; }
    
signals:
    void currentIndexChanged(int index);
    void promotionClicked(int index);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    
private slots:
    void onAutoScrollTimeout();
    
private:
    QList<QPixmap> m_pixmapList;
    int m_currentIndex;
    int m_autoScrollInterval;
    bool m_isAutoScroll;
    QTimer* m_autoScrollTimer;
    QPropertyAnimation* m_scrollAnimation;
    qreal m_scrollOffset;
};

#endif // ELACARDS_H
