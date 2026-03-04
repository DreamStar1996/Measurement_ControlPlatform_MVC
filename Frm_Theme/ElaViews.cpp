#include "ElaViews.h"
#include <QPainter>
#include <QWheelEvent>
#include <QScrollBar>
#include <QHeaderView>
#include <QGraphicsSceneMouseEvent>
#include <QLabel>

// ==================== ElaListView ====================
ElaListView::ElaListView(QWidget* parent)
    : QListView(parent)
{
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setAlternatingRowColors(true);
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaListView::updateStyle);
    updateStyle();
}

void ElaListView::updateStyle()
{
    QString bg = eTheme->isDarkMode() ? "#1E1E1E" : "#FFFFFF";
    QString altBg = eTheme->isDarkMode() ? "#252525" : "#F9F9F9";
    QString selection = eTheme->primaryColor().name();
    QString text = eTheme->textColor().name();
    
    setStyleSheet(QString(
        "QListView { background: %1; border: none; color: %4; }"
        "QListView::item { padding: 8px; border-radius: 4px; }"
        "QListView::item:alternate { background: %2; }"
        "QListView::item:hover { background: %3; }"
        "QListView::item:selected { background: %3; color: white; }"
    ).arg(bg, altBg, selection, text));
}

void ElaListView::paintEvent(QPaintEvent* event)
{
    QListView::paintEvent(event);
}

// ==================== ElaTreeView ====================
ElaTreeView::ElaTreeView(QWidget* parent)
    : QTreeView(parent)
{
    setFrameShape(QFrame::NoFrame);
    setHeaderHidden(true);
    setIndentation(20);
    setAnimated(true);
    setExpandsOnDoubleClick(true);
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaTreeView::updateStyle);
    updateStyle();
}

void ElaTreeView::updateStyle()
{
    QString bg = eTheme->isDarkMode() ? "#1E1E1E" : "#FFFFFF";
    QString selection = eTheme->primaryColor().name();
    QString text = eTheme->textColor().name();
    QString hover = eTheme->hoverColor().name();
    
    setStyleSheet(QString(
        "QTreeView { background: %1; border: none; color: %3; }"
        "QTreeView::item { padding: 6px; border-radius: 4px; }"
        "QTreeView::item:hover { background: %4; }"
        "QTreeView::item:selected { background: %2; color: white; }"
        "QTreeView::branch:has-children:!has-siblings:closed,"
        "QTreeView::branch:closed:has-children:has-siblings { image: url(:/icons/branch-closed.png); }"
        "QTreeView::branch:open:has-children:!has-siblings,"
        "QTreeView::branch:open:has-children:has-siblings { image: url(:/icons/branch-open.png); }"
    ).arg(bg, selection, text, hover));
}

void ElaTreeView::paintEvent(QPaintEvent* event)
{
    QTreeView::paintEvent(event);
}

void ElaTreeView::drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const
{
    QTreeView::drawBranches(painter, rect, index);
}

// ==================== ElaGraphicsView ====================
ElaGraphicsView::ElaGraphicsView(QWidget* parent)
    : QGraphicsView(parent)
    , m_isGrabGesture(true)
    , m_isDragging(false)
{
    setFrameShape(QFrame::NoFrame);
    setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    setDragMode(QGraphicsView::NoDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

ElaGraphicsView::ElaGraphicsView(QGraphicsScene* scene, QWidget* parent)
    : QGraphicsView(scene, parent)
    , m_isGrabGesture(true)
    , m_isDragging(false)
{
    setFrameShape(QFrame::NoFrame);
    setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    setDragMode(QGraphicsView::NoDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
}

void ElaGraphicsView::setIsGrabGesture(bool isGrab)
{
    m_isGrabGesture = isGrab;
    setCursor(isGrab ? Qt::OpenHandCursor : Qt::ArrowCursor);
}

void ElaGraphicsView::wheelEvent(QWheelEvent* event)
{
    qreal factor = 1.1;
    if (event->angleDelta().y() > 0) {
        scale(factor, factor);
    } else {
        scale(1.0 / factor, 1.0 / factor);
    }
    event->accept();
}

void ElaGraphicsView::mousePressEvent(QMouseEvent* event)
{
    if (m_isGrabGesture && event->button() == Qt::LeftButton) {
        m_isDragging = true;
        m_lastPos = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
    QGraphicsView::mousePressEvent(event);
}

void ElaGraphicsView::mouseMoveEvent(QMouseEvent* event)
{
    if (m_isDragging) {
        QPoint delta = event->pos() - m_lastPos;
        m_lastPos = event->pos();
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
    }
    QGraphicsView::mouseMoveEvent(event);
}

void ElaGraphicsView::mouseReleaseEvent(QMouseEvent* event)
{
    if (m_isDragging) {
        m_isDragging = false;
        setCursor(m_isGrabGesture ? Qt::OpenHandCursor : Qt::ArrowCursor);
    }
    QGraphicsView::mouseReleaseEvent(event);
}

// ==================== ElaGraphicsScene ====================
ElaGraphicsScene::ElaGraphicsScene(QObject* parent)
    : QGraphicsScene(parent)
    , m_isAutoAdjust(true)
{
}

ElaGraphicsScene::ElaGraphicsScene(const QRectF& sceneRect, QObject* parent)
    : QGraphicsScene(sceneRect, parent)
    , m_isAutoAdjust(true)
{
}

void ElaGraphicsScene::drawBackground(QPainter* painter, const QRectF& rect)
{
    painter->fillRect(rect, eTheme->backgroundColor());
}

// ==================== ElaGraphicsItem ====================
ElaGraphicsItem::ElaGraphicsItem(QGraphicsItem* parent)
    : QGraphicsObject(parent)
    , m_width(100)
    , m_height(100)
    , m_maxWidth(QWIDGETSIZE_MAX)
    , m_maxHeight(QWIDGETSIZE_MAX)
    , m_minWidth(0)
    , m_minHeight(0)
    , m_borderRadius(8)
    , m_isHovered(false)
    , m_isPressed(false)
{
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable);
}

QRectF ElaGraphicsItem::boundingRect() const
{
    return QRectF(0, 0, m_width, m_height);
}

void ElaGraphicsItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    painter->setRenderHints(QPainter::Antialiasing);
    
    QColor bgColor = eTheme->surfaceColor();
    if (m_isHovered) bgColor = eTheme->hoverColor();
    if (m_isPressed) bgColor = eTheme->pressedColor();
    
    painter->setBrush(bgColor);
    painter->setPen(QPen(eTheme->borderColor(), 1));
    painter->drawRoundedRect(boundingRect(), m_borderRadius, m_borderRadius);
}

void ElaGraphicsItem::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    m_isPressed = true;
    update();
    QGraphicsObject::mousePressEvent(event);
}

void ElaGraphicsItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    m_isPressed = false;
    if (boundingRect().contains(event->pos())) {
        emit clicked();
    }
    update();
    QGraphicsObject::mouseReleaseEvent(event);
}

void ElaGraphicsItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event)
{
    emit doubleClicked();
    QGraphicsObject::mouseDoubleClickEvent(event);
}

void ElaGraphicsItem::hoverEnterEvent(QGraphicsSceneHoverEvent* event)
{
    m_isHovered = true;
    update();
    QGraphicsObject::hoverEnterEvent(event);
}

void ElaGraphicsItem::hoverLeaveEvent(QGraphicsSceneHoverEvent* event)
{
    m_isHovered = false;
    update();
    QGraphicsObject::hoverLeaveEvent(event);
}

// ==================== ElaGraphicsLineItem ====================
ElaGraphicsLineItem::ElaGraphicsLineItem(QGraphicsItem* parent)
    : QGraphicsObject(parent)
    , m_startPoint(0, 0)
    , m_endPoint(100, 100)
    , m_lineWidth(2)
    , m_lineColor(eTheme->primaryColor())
{
}

QRectF ElaGraphicsLineItem::boundingRect() const
{
    qreal extra = m_lineWidth / 2 + 1;
    return QRectF(m_startPoint, m_endPoint).normalized().adjusted(-extra, -extra, extra, extra);
}

void ElaGraphicsLineItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(m_lineColor, m_lineWidth, Qt::SolidLine, Qt::RoundCap));
    painter->drawLine(m_startPoint, m_endPoint);
}

// ==================== ElaScrollPage ====================
ElaScrollPage::ElaScrollPage(QWidget* parent)
    : QWidget(parent)
    , m_titleVisible(true)
    , m_titleSpacing(15)
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    m_centralWidget = new QWidget(this);
    m_centralLayout = new QVBoxLayout(m_centralWidget);
    m_centralLayout->setContentsMargins(30, 10, 30, 30);
    m_centralLayout->setSpacing(15);
    m_centralLayout->addStretch();
    
    m_scrollArea->setWidget(m_centralWidget);
    m_mainLayout->addWidget(m_scrollArea);
}

void ElaScrollPage::setPageTitle(const QString& title)
{
    m_pageTitle = title;
    update();
}

void ElaScrollPage::setTitleVisible(bool visible)
{
    m_titleVisible = visible;
    update();
}

void ElaScrollPage::addCentralWidget(QWidget* widget, bool isWidthStretched, bool isHeightStretched, int stretch)
{
    if (widget) {
        if (isWidthStretched) {
            widget->setSizePolicy(QSizePolicy::Expanding, widget->sizePolicy().verticalPolicy());
        }
        if (isHeightStretched) {
            widget->setSizePolicy(widget->sizePolicy().horizontalPolicy(), QSizePolicy::Expanding);
        }
        m_centralLayout->insertWidget(m_centralLayout->count() - 1, widget, stretch);
    }
}

void ElaScrollPage::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), eTheme->backgroundColor());
    
    if (m_titleVisible && !m_pageTitle.isEmpty()) {
        painter.setPen(eTheme->textColor());
        QFont titleFont = font();
        titleFont.setPointSize(22);
        titleFont.setBold(true);
        painter.setFont(titleFont);
        painter.drawText(QRect(30, 20, width() - 60, 40), Qt::AlignVCenter | Qt::AlignLeft, m_pageTitle);
    }
}

// ==================== ElaScrollPageArea ====================
ElaScrollPageArea::ElaScrollPageArea(QWidget* parent)
    : QWidget(parent)
{
    m_areaLayout = new QVBoxLayout(this);
    m_areaLayout->setContentsMargins(15, 15, 15, 15);
    m_areaLayout->setSpacing(10);
}

void ElaScrollPageArea::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(eTheme->surfaceColor());
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 8, 8);
}

// ==================== ElaPivot ====================
ElaPivot::ElaPivot(QWidget* parent)
    : QWidget(parent)
    , m_currentIndex(0)
    , m_hoveredIndex(-1)
    , m_markWidth(30)
    , m_pivotSpacing(25)
    , m_markX(0)
{
    setFixedHeight(40);
    setMouseTracking(true);
    
    m_markAnimation = new QPropertyAnimation(this, "", this);
    m_markAnimation->setDuration(200);
    connect(m_markAnimation, &QPropertyAnimation::valueChanged, [this](const QVariant& value) {
        m_markX = value.toReal();
        update();
    });
}

void ElaPivot::addPivot(const QString& text)
{
    m_pivots.append(text);
    updateLayout();
    update();
}

void ElaPivot::removePivot(const QString& text)
{
    m_pivots.removeAll(text);
    if (m_currentIndex >= m_pivots.size()) {
        m_currentIndex = qMax(0, m_pivots.size() - 1);
    }
    updateLayout();
    update();
}

void ElaPivot::removePivot(int index)
{
    if (index >= 0 && index < m_pivots.size()) {
        m_pivots.removeAt(index);
        if (m_currentIndex >= m_pivots.size()) {
            m_currentIndex = qMax(0, m_pivots.size() - 1);
        }
        updateLayout();
        update();
    }
}

void ElaPivot::clearPivots()
{
    m_pivots.clear();
    m_currentIndex = 0;
    updateLayout();
    update();
}

void ElaPivot::setCurrentIndex(int index)
{
    if (index >= 0 && index < m_pivots.size() && index != m_currentIndex) {
        m_currentIndex = index;
        
        if (!m_pivotRects.isEmpty() && index < m_pivotRects.size()) {
            qreal targetX = m_pivotRects[index].center().x() - m_markWidth / 2;
            m_markAnimation->stop();
            m_markAnimation->setStartValue(m_markX);
            m_markAnimation->setEndValue(targetX);
            m_markAnimation->start();
        }
        
        emit currentIndexChanged(index);
    }
}

void ElaPivot::updateLayout()
{
    m_pivotRects.clear();
    int x = 10;
    QFontMetrics fm(font());
    for (int i = 0; i < m_pivots.size(); i++) {
        int w = fm.horizontalAdvance(m_pivots[i]) + 20;
        m_pivotRects.append(QRect(x, 0, w, height()));
        x += w + m_pivotSpacing;
    }
    
    if (!m_pivotRects.isEmpty() && m_currentIndex < m_pivotRects.size()) {
        m_markX = m_pivotRects[m_currentIndex].center().x() - m_markWidth / 2;
    }
}

void ElaPivot::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    // 文字
    for (int i = 0; i < m_pivots.size(); i++) {
        QRect rect = m_pivotRects.value(i);
        
        QColor textColor;
        if (i == m_currentIndex) {
            textColor = eTheme->primaryColor();
        } else if (i == m_hoveredIndex) {
            textColor = eTheme->textColor();
        } else {
            textColor = eTheme->textSecondaryColor();
        }
        
        painter.setPen(textColor);
        QFont f = font();
        f.setBold(i == m_currentIndex);
        painter.setFont(f);
        painter.drawText(rect, Qt::AlignCenter, m_pivots[i]);
    }
    
    // 指示器
    if (!m_pivotRects.isEmpty()) {
        painter.setBrush(eTheme->primaryColor());
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(QRectF(m_markX, height() - 3, m_markWidth, 3), 1.5, 1.5);
    }
}

void ElaPivot::mousePressEvent(QMouseEvent* event)
{
    for (int i = 0; i < m_pivotRects.size(); i++) {
        if (m_pivotRects[i].contains(event->pos())) {
            setCurrentIndex(i);
            emit pivotClicked(i);
            break;
        }
    }
    QWidget::mousePressEvent(event);
}

void ElaPivot::mouseMoveEvent(QMouseEvent* event)
{
    int newHover = -1;
    for (int i = 0; i < m_pivotRects.size(); i++) {
        if (m_pivotRects[i].contains(event->pos())) {
            newHover = i;
            break;
        }
    }
    if (newHover != m_hoveredIndex) {
        m_hoveredIndex = newHover;
        setCursor(newHover >= 0 ? Qt::PointingHandCursor : Qt::ArrowCursor);
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void ElaPivot::leaveEvent(QEvent* event)
{
    m_hoveredIndex = -1;
    update();
    QWidget::leaveEvent(event);
}

// ==================== ElaRoller ====================
ElaRoller::ElaRoller(QWidget* parent)
    : QWidget(parent)
    , m_currentIndex(0)
    , m_offset(0)
    , m_isDragging(false)
{
    setFixedSize(100, 150);
    
    m_scrollAnimation = new QPropertyAnimation(this, "", this);
    m_scrollAnimation->setDuration(200);
    connect(m_scrollAnimation, &QPropertyAnimation::valueChanged, [this](const QVariant& value) {
        m_offset = value.toReal();
        update();
    });
}

void ElaRoller::setCurrentIndex(int index)
{
    if (index >= 0 && index < m_items.size() && index != m_currentIndex) {
        m_currentIndex = index;
        m_offset = 0;
        emit currentIndexChanged(index);
        emit currentItemChanged(m_items.value(index));
        update();
    }
}

void ElaRoller::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    // 背景
    painter.setBrush(eTheme->surfaceColor());
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 8, 8);
    
    if (m_items.isEmpty()) return;
    
    int itemHeight = 40;
    int centerY = height() / 2;
    
    // 绘制可见项
    for (int i = -2; i <= 2; i++) {
        int index = m_currentIndex + i;
        if (index < 0 || index >= m_items.size()) continue;
        
        int y = centerY + i * itemHeight + m_offset - itemHeight / 2;
        
        qreal opacity = 1.0 - qAbs(i) * 0.3;
        qreal scale = 1.0 - qAbs(i) * 0.1;
        
        painter.setOpacity(opacity);
        
        QColor textColor = (i == 0) ? eTheme->primaryColor() : eTheme->textSecondaryColor();
        painter.setPen(textColor);
        
        QFont f = font();
        f.setPointSize(12 * scale);
        f.setBold(i == 0);
        painter.setFont(f);
        
        painter.drawText(QRect(0, y, width(), itemHeight), Qt::AlignCenter, m_items[index]);
    }
    
    painter.setOpacity(1.0);
    
    // 选中框
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(eTheme->primaryColor(), 2));
    painter.drawRoundedRect(5, centerY - itemHeight / 2, width() - 10, itemHeight, 4, 4);
}

void ElaRoller::wheelEvent(QWheelEvent* event)
{
    if (event->angleDelta().y() > 0) {
        if (m_currentIndex > 0) setCurrentIndex(m_currentIndex - 1);
    } else {
        if (m_currentIndex < m_items.size() - 1) setCurrentIndex(m_currentIndex + 1);
    }
    event->accept();
}

void ElaRoller::mousePressEvent(QMouseEvent* event)
{
    m_isDragging = true;
    m_lastPos = event->pos();
    QWidget::mousePressEvent(event);
}

void ElaRoller::mouseMoveEvent(QMouseEvent* event)
{
    if (m_isDragging) {
        int delta = event->pos().y() - m_lastPos.y();
        m_offset += delta;
        m_lastPos = event->pos();
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void ElaRoller::mouseReleaseEvent(QMouseEvent* event)
{
    if (m_isDragging) {
        m_isDragging = false;
        
        int itemHeight = 40;
        int indexDelta = -qRound(m_offset / (qreal)itemHeight);
        int newIndex = qBound(0, m_currentIndex + indexDelta, m_items.size() - 1);
        
        m_scrollAnimation->stop();
        m_scrollAnimation->setStartValue(m_offset);
        m_scrollAnimation->setEndValue(0.0);
        m_scrollAnimation->start();
        
        if (newIndex != m_currentIndex) {
            m_currentIndex = newIndex;
            emit currentIndexChanged(newIndex);
            emit currentItemChanged(m_items.value(newIndex));
        }
    }
    QWidget::mouseReleaseEvent(event);
}

// ==================== ElaRollerPicker ====================
ElaRollerPicker::ElaRollerPicker(QWidget* parent)
    : QWidget(parent)
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(10, 10, 10, 10);
    m_layout->setSpacing(5);
}

void ElaRollerPicker::addRoller(const QStringList& items)
{
    ElaRoller* roller = new ElaRoller(this);
    roller->setItemList(items);
    
    int index = m_rollers.size();
    connect(roller, &ElaRoller::currentIndexChanged, [this, index](int itemIndex) {
        emit currentIndexChanged(index, itemIndex);
    });
    
    m_rollers.append(roller);
    m_layout->addWidget(roller);
}

void ElaRollerPicker::removeRoller(int index)
{
    if (index >= 0 && index < m_rollers.size()) {
        ElaRoller* roller = m_rollers.takeAt(index);
        m_layout->removeWidget(roller);
        delete roller;
    }
}

void ElaRollerPicker::clearRollers()
{
    qDeleteAll(m_rollers);
    m_rollers.clear();
}

void ElaRollerPicker::setCurrentIndex(int rollerIndex, int itemIndex)
{
    if (rollerIndex >= 0 && rollerIndex < m_rollers.size()) {
        m_rollers[rollerIndex]->setCurrentIndex(itemIndex);
    }
}

int ElaRollerPicker::getCurrentIndex(int rollerIndex) const
{
    if (rollerIndex >= 0 && rollerIndex < m_rollers.size()) {
        return m_rollers[rollerIndex]->getCurrentIndex();
    }
    return -1;
}

void ElaRollerPicker::setRollerCount(int count)
{
    while (m_rollers.size() > count) {
        removeRoller(m_rollers.size() - 1);
    }
    while (m_rollers.size() < count) {
        addRoller(QStringList());
    }
}
