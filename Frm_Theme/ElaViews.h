#ifndef ELAVIEWS_H
#define ELAVIEWS_H

#include <QWidget>
#include <QListView>
#include <QTreeView>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QGraphicsObject>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPropertyAnimation>
#include <QWheelEvent>
#include <QMouseEvent>
#include "ElaDef.h"
#include "ElaTheme.h"

// ==================== ElaListView ====================
class ELA_EXPORT ElaListView : public QListView
{
    Q_OBJECT
public:
    explicit ElaListView(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaTreeView ====================
class ELA_EXPORT ElaTreeView : public QTreeView
{
    Q_OBJECT
public:
    explicit ElaTreeView(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const override;
};

// ==================== ElaGraphicsView ====================
class ELA_EXPORT ElaGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit ElaGraphicsView(QWidget* parent = nullptr);
    explicit ElaGraphicsView(QGraphicsScene* scene, QWidget* parent = nullptr);
    
    void setIsGrabGesture(bool isGrab);
    bool getIsGrabGesture() const { return m_isGrabGesture; }
    
protected:
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    
private:
    bool m_isGrabGesture;
    bool m_isDragging;
    QPoint m_lastPos;
};

// ==================== ElaGraphicsScene ====================
class ELA_EXPORT ElaGraphicsScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit ElaGraphicsScene(QObject* parent = nullptr);
    explicit ElaGraphicsScene(const QRectF& sceneRect, QObject* parent = nullptr);
    
    void setIsAutoAdjustSceneRect(bool isAuto) { m_isAutoAdjust = isAuto; }
    bool getIsAutoAdjustSceneRect() const { return m_isAutoAdjust; }
    
protected:
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    
private:
    bool m_isAutoAdjust;
};

// ==================== ElaGraphicsItem ====================
class ELA_EXPORT ElaGraphicsItem : public QGraphicsObject
{
    Q_OBJECT
public:
    explicit ElaGraphicsItem(QGraphicsItem* parent = nullptr);
    
    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    
    void setWidth(qreal width) { m_width = width; prepareGeometryChange(); }
    qreal getWidth() const { return m_width; }
    
    void setHeight(qreal height) { m_height = height; prepareGeometryChange(); }
    qreal getHeight() const { return m_height; }
    
    void setBorderRadius(int radius) { m_borderRadius = radius; update(); }
    int getBorderRadius() const { return m_borderRadius; }
    
    void setMaximumWidth(qreal width) { m_maxWidth = width; }
    void setMaximumHeight(qreal height) { m_maxHeight = height; }
    void setMinimumWidth(qreal width) { m_minWidth = width; }
    void setMinimumHeight(qreal height) { m_minHeight = height; }
    
signals:
    void clicked();
    void doubleClicked();
    
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;
    
private:
    qreal m_width;
    qreal m_height;
    qreal m_maxWidth;
    qreal m_maxHeight;
    qreal m_minWidth;
    qreal m_minHeight;
    int m_borderRadius;
    bool m_isHovered;
    bool m_isPressed;
};

// ==================== ElaGraphicsLineItem ====================
class ELA_EXPORT ElaGraphicsLineItem : public QGraphicsObject
{
    Q_OBJECT
public:
    explicit ElaGraphicsLineItem(QGraphicsItem* parent = nullptr);
    
    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;
    
    void setStartPoint(const QPointF& point) { m_startPoint = point; prepareGeometryChange(); }
    QPointF getStartPoint() const { return m_startPoint; }
    
    void setEndPoint(const QPointF& point) { m_endPoint = point; prepareGeometryChange(); }
    QPointF getEndPoint() const { return m_endPoint; }
    
    void setLineWidth(qreal width) { m_lineWidth = width; update(); }
    qreal getLineWidth() const { return m_lineWidth; }
    
    void setLineColor(const QColor& color) { m_lineColor = color; update(); }
    QColor getLineColor() const { return m_lineColor; }
    
private:
    QPointF m_startPoint;
    QPointF m_endPoint;
    qreal m_lineWidth;
    QColor m_lineColor;
};

// ==================== ElaScrollPage ====================
class ELA_EXPORT ElaScrollPage : public QWidget
{
    Q_OBJECT
public:
    explicit ElaScrollPage(QWidget* parent = nullptr);
    
    void setPageTitle(const QString& title);
    QString getPageTitle() const { return m_pageTitle; }
    
    void setTitleVisible(bool visible);
    bool getTitleVisible() const { return m_titleVisible; }
    
    void setTitleSpacing(int spacing) { m_titleSpacing = spacing; }
    int getTitleSpacing() const { return m_titleSpacing; }
    
    QWidget* getCentralWidget() const { return m_centralWidget; }
    QVBoxLayout* getCentralLayout() const { return m_centralLayout; }
    
    void addCentralWidget(QWidget* widget, bool isWidthStretched = false, bool isHeightStretched = false, int stretch = 0);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    QString m_pageTitle;
    bool m_titleVisible;
    int m_titleSpacing;
    QScrollArea* m_scrollArea;
    QWidget* m_centralWidget;
    QVBoxLayout* m_centralLayout;
    QVBoxLayout* m_mainLayout;
};

// ==================== ElaScrollPageArea ====================
class ELA_EXPORT ElaScrollPageArea : public QWidget
{
    Q_OBJECT
public:
    explicit ElaScrollPageArea(QWidget* parent = nullptr);
    
    QVBoxLayout* getAreaLayout() const { return m_areaLayout; }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    QVBoxLayout* m_areaLayout;
};

// ==================== ElaPivot ====================
class ELA_EXPORT ElaPivot : public QWidget
{
    Q_OBJECT
public:
    explicit ElaPivot(QWidget* parent = nullptr);
    
    void addPivot(const QString& text);
    void removePivot(const QString& text);
    void removePivot(int index);
    void clearPivots();
    
    void setCurrentIndex(int index);
    int getCurrentIndex() const { return m_currentIndex; }
    
    void setMarkWidth(int width) { m_markWidth = width; update(); }
    int getMarkWidth() const { return m_markWidth; }
    
    void setPivotSpacing(int spacing) { m_pivotSpacing = spacing; update(); }
    int getPivotSpacing() const { return m_pivotSpacing; }
    
signals:
    void currentIndexChanged(int index);
    void pivotClicked(int index);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    QStringList m_pivots;
    int m_currentIndex;
    int m_hoveredIndex;
    int m_markWidth;
    int m_pivotSpacing;
    QList<QRect> m_pivotRects;
    QPropertyAnimation* m_markAnimation;
    qreal m_markX;
    
    void updateLayout();
};

// ==================== ElaRoller ====================
class ELA_EXPORT ElaRoller : public QWidget
{
    Q_OBJECT
public:
    explicit ElaRoller(QWidget* parent = nullptr);
    
    void setItemList(const QStringList& items) { m_items = items; update(); }
    QStringList getItemList() const { return m_items; }
    
    void setCurrentIndex(int index);
    int getCurrentIndex() const { return m_currentIndex; }
    
    QString getCurrentItem() const { return m_items.value(m_currentIndex); }
    
signals:
    void currentIndexChanged(int index);
    void currentItemChanged(const QString& item);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    
private:
    QStringList m_items;
    int m_currentIndex;
    qreal m_offset;
    bool m_isDragging;
    QPoint m_lastPos;
    QPropertyAnimation* m_scrollAnimation;
};

// ==================== ElaRollerPicker ====================
class ELA_EXPORT ElaRollerPicker : public QWidget
{
    Q_OBJECT
public:
    explicit ElaRollerPicker(QWidget* parent = nullptr);
    
    void addRoller(const QStringList& items);
    void removeRoller(int index);
    void clearRollers();
    
    void setCurrentIndex(int rollerIndex, int itemIndex);
    int getCurrentIndex(int rollerIndex) const;
    
    void setRollerCount(int count);
    int getRollerCount() const { return m_rollers.size(); }
    
signals:
    void currentIndexChanged(int rollerIndex, int itemIndex);
    
private:
    QList<ElaRoller*> m_rollers;
    QHBoxLayout* m_layout;
};

#endif // ELAVIEWS_H
