#include "ElaNavigationBar.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QScrollBar>
#include <QHeaderView>
#include <QtMath>
#include <QUuid>

// ==================== ElaNavigationNode ====================
int ElaNavigationNode::s_keyCounter = 0;

ElaNavigationNode::ElaNavigationNode(const QString& title, ElaNavigationNode* parent)
    : QObject(parent), m_title(title), m_icon(ElaIconType::None), m_keyPoints(0)
    , m_depth(0), m_isExpanded(false), m_isFooter(false), m_isVisible(false)
    , m_isRootNode(false), m_isExpanderNode(false), m_parent(parent), m_page(nullptr) {
    m_nodeKey = QUuid::createUuid().toString().remove("{").remove("}").remove("-");
}

ElaNavigationNode::~ElaNavigationNode() {
    qDeleteAll(m_children);
}

void ElaNavigationNode::setIsExpanded(bool expanded) {
    m_isExpanded = expanded;
    setChildVisible(expanded);
}

void ElaNavigationNode::setChildVisible(bool isVisible) {
    for (ElaNavigationNode* child : m_children) {
        if (isVisible) {
            child->setIsVisible(true);
            if (child->getIsExpanderNode() && !child->getIsExpanded()) {
                continue;
            }
            child->setChildVisible(true);
        } else {
            child->setChildVisible(false);
            child->setIsVisible(false);
        }
    }
}

void ElaNavigationNode::appendChildNode(ElaNavigationNode* child) {
    child->setParentNode(this);
    m_children.append(child);
}

int ElaNavigationNode::getRow() const {
    if (m_parent) {
        return m_parent->getChildrenNodes().indexOf(const_cast<ElaNavigationNode*>(this));
    }
    return 0;
}

ElaNavigationNode* ElaNavigationNode::getOriginalNode() {
    if (!m_parent || m_parent->getIsRootNode()) {
        return this;
    }
    ElaNavigationNode* node = m_parent;
    while (node && !node->getIsRootNode() && node->getParentNode() && !node->getParentNode()->getIsRootNode()) {
        node = node->getParentNode();
    }
    return node;
}

// ==================== ElaNavigationModel ====================
ElaNavigationModel::ElaNavigationModel(QObject* parent) : QAbstractItemModel(parent), m_selectedNode(nullptr) {
    m_rootNode = new ElaNavigationNode("root");
    m_rootNode->setIsRootNode(true);
    m_rootNode->setIsExpanderNode(true);
}

ElaNavigationModel::~ElaNavigationModel() {
    delete m_rootNode;
}

QModelIndex ElaNavigationModel::index(int row, int column, const QModelIndex& parent) const {
    if (!hasIndex(row, column, parent)) return QModelIndex();
    
    ElaNavigationNode* parentNode;
    if (!parent.isValid()) {
        parentNode = m_rootNode;
    } else {
        parentNode = static_cast<ElaNavigationNode*>(parent.internalPointer());
    }
    
    if (row >= 0 && row < parentNode->getChildrenNodes().count()) {
        ElaNavigationNode* childNode = parentNode->getChildrenNodes().at(row);
        return createIndex(row, column, childNode);
    }
    return QModelIndex();
}

QModelIndex ElaNavigationModel::parent(const QModelIndex& child) const {
    if (!child.isValid()) return QModelIndex();
    
    ElaNavigationNode* childNode = static_cast<ElaNavigationNode*>(child.internalPointer());
    ElaNavigationNode* parentNode = childNode->getParentNode();
    
    if (!parentNode || parentNode == m_rootNode) {
        return QModelIndex();
    }
    return createIndex(parentNode->getRow(), 0, parentNode);
}

int ElaNavigationModel::rowCount(const QModelIndex& parent) const {
    if (parent.column() > 0) return 0;
    
    ElaNavigationNode* parentNode;
    if (!parent.isValid()) {
        parentNode = m_rootNode;
    } else {
        parentNode = static_cast<ElaNavigationNode*>(parent.internalPointer());
    }
    return parentNode->getChildrenNodes().count();
}

int ElaNavigationModel::columnCount(const QModelIndex& parent) const {
    Q_UNUSED(parent)
    return 1;
}

QVariant ElaNavigationModel::data(const QModelIndex& index, int role) const {
    Q_UNUSED(index) Q_UNUSED(role)
    return QVariant();
}

ElaNavigationType::NodeOperateReturnType ElaNavigationModel::addExpanderNode(
    const QString& title, QString& key, const QString& parentKey, ElaIconType::IconName icon) {
    
    ElaNavigationNode* parentNode = parentKey.isEmpty() ? m_rootNode : m_nodeMap.value(parentKey);
    if (!parentKey.isEmpty() && !parentNode) {
        return ElaNavigationType::TargetNodeInvalid;
    }
    if (!parentNode->getIsExpanderNode()) {
        return ElaNavigationType::TargetNodeTypeError;
    }
    if (parentNode->getDepth() > 10) {
        return ElaNavigationType::TargetNodeDepthLimit;
    }
    
    ElaNavigationNode* node = new ElaNavigationNode(title, parentNode);
    node->setDepth(parentNode == m_rootNode ? 1 : parentNode->getDepth() + 1);
    node->setIsExpanderNode(true);
    node->setAwesome(icon);
    if (parentNode == m_rootNode) {
        node->setIsVisible(true);
    } else if (parentNode->getIsVisible() && parentNode->getIsExpanded()) {
        node->setIsVisible(true);
    }
    
    beginInsertRows(parentNode == m_rootNode ? QModelIndex() : parentNode->getModelIndex(), 
                    parentNode->getChildrenNodes().count(), parentNode->getChildrenNodes().count());
    parentNode->appendChildNode(node);
    m_nodeMap.insert(node->getNodeKey(), node);
    endInsertRows();
    
    key = node->getNodeKey();
    return ElaNavigationType::Success;
}

ElaNavigationType::NodeOperateReturnType ElaNavigationModel::addPageNode(
    const QString& title, QWidget* page, QString& key, const QString& parentKey, int keyPoints, ElaIconType::IconName icon) {
    
    ElaNavigationNode* parentNode = parentKey.isEmpty() ? m_rootNode : m_nodeMap.value(parentKey);
    if (!parentKey.isEmpty() && !parentNode) {
        return ElaNavigationType::TargetNodeInvalid;
    }
    if (!parentNode->getIsExpanderNode()) {
        return ElaNavigationType::TargetNodeTypeError;
    }
    if (parentNode->getDepth() > 10) {
        return ElaNavigationType::TargetNodeDepthLimit;
    }
    
    ElaNavigationNode* node = new ElaNavigationNode(title, parentNode);
    node->setDepth(parentNode == m_rootNode ? 1 : parentNode->getDepth() + 1);
    node->setAwesome(icon);
    node->setPage(page);
    node->setKeyPoints(keyPoints);
    if (parentNode == m_rootNode) {
        node->setIsVisible(true);
    } else if (parentNode->getIsVisible() && parentNode->getIsExpanded()) {
        node->setIsVisible(true);
    }
    
    beginInsertRows(parentNode == m_rootNode ? QModelIndex() : parentNode->getModelIndex(), 
                    parentNode->getChildrenNodes().count(), parentNode->getChildrenNodes().count());
    parentNode->appendChildNode(node);
    m_nodeMap.insert(node->getNodeKey(), node);
    endInsertRows();
    
    key = node->getNodeKey();
    
    if (!m_selectedNode) {
        m_selectedNode = node;
    }
    return ElaNavigationType::Success;
}

void ElaNavigationModel::setSelectedNode(ElaNavigationNode* node) {
    ElaNavigationNode* lastNode = m_selectedNode;
    m_selectedNode = node;
    
    if (lastNode != node && lastNode && node) {
        QVariantMap data;
        data.insert("SelectMarkChanged", true);
        data.insert("LastSelectedNode", QVariant::fromValue(lastNode));
        data.insert("SelectedNode", QVariant::fromValue(node));
        emit nodeStateChanged(data);
    }
}

ElaNavigationNode* ElaNavigationModel::getSelectedExpandedNode() const {
    if (!m_selectedNode) return nullptr;
    ElaNavigationNode* node = m_selectedNode;
    while (node) {
        if (node->getIsExpanderNode() && node->getIsExpanded()) {
            return node;
        }
        node = node->getParentNode();
    }
    return nullptr;
}

ElaNavigationNode* ElaNavigationModel::nodeFromIndex(const QModelIndex& index) const {
    if (!index.isValid()) return nullptr;
    return static_cast<ElaNavigationNode*>(index.internalPointer());
}

QWidget* ElaNavigationModel::getPageByKey(const QString& key) const {
    ElaNavigationNode* node = m_nodeMap.value(key);
    return node ? node->getPage() : nullptr;
}

bool ElaNavigationModel::isExpanded(const QString& key) const {
    ElaNavigationNode* node = m_nodeMap.value(key);
    return node ? node->getIsExpanded() : false;
}

QModelIndex ElaNavigationModel::getNodeIndex(ElaNavigationNode* node) const {
    if (!node || node == m_rootNode) return QModelIndex();
    return createIndex(node->getRow(), 0, node);
}

// ==================== ElaNavigationStyle ====================
ElaNavigationStyle::ElaNavigationStyle(QStyle* style) : QProxyStyle(style)
    , m_navigationView(nullptr), m_opacity(1.0), m_rotate(0)
    , m_lastSelectMarkTop(10), m_lastSelectMarkBottom(10)
    , m_selectMarkTop(10), m_selectMarkBottom(10)
    , m_isSelectMarkDisplay(true), m_opacityAnimationTargetNode(nullptr)
    , m_expandAnimationTargetNode(nullptr), m_lastSelectedNode(nullptr) {
    
    m_themeMode = eTheme->getThemeMode();
    connect(eTheme, &ElaTheme::themeModeChanged, this, [this](ElaThemeType::ThemeMode mode) {
        m_themeMode = mode;
    });
    
    // 选中标记动画 - 向上
    m_lastSelectMarkTopAnimation = new QPropertyAnimation(this, "pLastSelectMarkTop");
    m_lastSelectMarkTopAnimation->setDuration(280);
    m_lastSelectMarkTopAnimation->setEasingCurve(QEasingCurve::InOutSine);
    connect(m_lastSelectMarkTopAnimation, &QPropertyAnimation::valueChanged, this, [this]() {
        if (m_navigationView) m_navigationView->viewport()->update();
    });
    connect(m_lastSelectMarkTopAnimation, &QPropertyAnimation::finished, this, [this]() {
        m_isSelectMarkDisplay = true;
        m_lastSelectedNode = nullptr;
        m_selectMarkBottomAnimation->setStartValue(0);
        m_selectMarkBottomAnimation->setEndValue(10);
        m_selectMarkBottomAnimation->start();
    });
    
    m_selectMarkBottomAnimation = new QPropertyAnimation(this, "pSelectMarkBottom");
    m_selectMarkBottomAnimation->setDuration(280);
    m_selectMarkBottomAnimation->setEasingCurve(QEasingCurve::InOutSine);
    connect(m_selectMarkBottomAnimation, &QPropertyAnimation::valueChanged, this, [this]() {
        if (m_navigationView) m_navigationView->viewport()->update();
    });
    
    // 选中标记动画 - 向下
    m_lastSelectMarkBottomAnimation = new QPropertyAnimation(this, "pLastSelectMarkBottom");
    m_lastSelectMarkBottomAnimation->setDuration(280);
    m_lastSelectMarkBottomAnimation->setEasingCurve(QEasingCurve::InOutSine);
    connect(m_lastSelectMarkBottomAnimation, &QPropertyAnimation::valueChanged, this, [this]() {
        if (m_navigationView) m_navigationView->viewport()->update();
    });
    connect(m_lastSelectMarkBottomAnimation, &QPropertyAnimation::finished, this, [this]() {
        m_isSelectMarkDisplay = true;
        m_lastSelectedNode = nullptr;
        m_selectMarkTopAnimation->setStartValue(0);
        m_selectMarkTopAnimation->setEndValue(10);
        m_selectMarkTopAnimation->start();
    });
    
    m_selectMarkTopAnimation = new QPropertyAnimation(this, "pSelectMarkTop");
    m_selectMarkTopAnimation->setDuration(280);
    m_selectMarkTopAnimation->setEasingCurve(QEasingCurve::InOutSine);
    connect(m_selectMarkTopAnimation, &QPropertyAnimation::valueChanged, this, [this]() {
        if (m_navigationView) m_navigationView->viewport()->update();
    });
}

ElaNavigationStyle::~ElaNavigationStyle() {}

void ElaNavigationStyle::drawPrimitive(PrimitiveElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget) const {
    switch (element) {
    case QStyle::PE_PanelItemViewItem: {
        if (const QStyleOptionViewItem* vopt = qstyleoption_cast<const QStyleOptionViewItem*>(option)) {
            if (!vopt->index.isValid()) return;
            ElaNavigationNode* node = static_cast<ElaNavigationNode*>(vopt->index.internalPointer());
            if (!node) return;
            
            painter->save();
            
            if (m_opacityAnimationTargetNode && node->getParentNode() == m_opacityAnimationTargetNode) {
                painter->setOpacity(m_opacity);
            }
            
            painter->setRenderHint(QPainter::Antialiasing);
            QRect itemRect = vopt->rect;
            itemRect.setTop(itemRect.top() + 2);
            itemRect.setBottom(itemRect.bottom() - 2);
            QPainterPath path;
            path.addRoundedRect(itemRect, 8, 8);
            
            bool isDark = m_themeMode == ElaThemeType::Dark;
            
            if (vopt->state & QStyle::State_Selected) {
                if (vopt->index == m_pressIndex) {
                    painter->fillPath(path, isDark ? QColor(255, 255, 255, 20) : QColor(0, 0, 0, 15));
                } else if (vopt->state & QStyle::State_MouseOver) {
                    painter->fillPath(path, isDark ? QColor(255, 255, 255, 15) : QColor(0, 0, 0, 10));
                } else {
                    painter->fillPath(path, isDark ? QColor(255, 255, 255, 10) : QColor(0, 0, 0, 6));
                }
            } else {
                if (vopt->index == m_pressIndex) {
                    painter->fillPath(path, isDark ? QColor(255, 255, 255, 15) : QColor(0, 0, 0, 10));
                } else if (vopt->state & QStyle::State_MouseOver) {
                    painter->fillPath(path, isDark ? QColor(255, 255, 255, 10) : QColor(0, 0, 0, 6));
                }
            }
            painter->restore();
        }
        return;
    }
    case QStyle::PE_PanelItemViewRow:
    case QStyle::PE_IndicatorBranch:
        return;
    default:
        break;
    }
    QProxyStyle::drawPrimitive(element, option, painter, widget);
}

void ElaNavigationStyle::drawControl(ControlElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget) const {
    switch (element) {
    case QStyle::CE_ShapedFrame:
        return;
    case QStyle::CE_ItemViewItem: {
        if (const QStyleOptionViewItem* vopt = qstyleoption_cast<const QStyleOptionViewItem*>(option)) {
            if (!vopt->index.isValid()) return;
            ElaNavigationNode* node = static_cast<ElaNavigationNode*>(vopt->index.internalPointer());
            if (!node) return;
            ElaNavigationModel* model = dynamic_cast<ElaNavigationModel*>(const_cast<QAbstractItemModel*>(vopt->index.model()));
            if (!model) return;
            
            drawPrimitive(QStyle::PE_PanelItemViewItem, option, painter, widget);
            
            QRect itemRect = option->rect;
            painter->save();
            painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);
            
            if (m_opacityAnimationTargetNode && node->getParentNode() == m_opacityAnimationTargetNode) {
                painter->setOpacity(m_opacity);
            }
            
            bool isDark = m_themeMode == ElaThemeType::Dark;
            QColor primaryColor = eTheme->primaryColor();
            QColor textColor = isDark ? QColor("#E0E0E0") : QColor("#1A1A1A");
            
            // 选中标记 - 添加安全检查
            ElaNavigationNode* selectedNode = model->getSelectedNode();
            ElaNavigationNode* selectedExpandedNode = model->getSelectedExpandedNode();
            if (m_isSelectMarkDisplay && (node == selectedNode || node == selectedExpandedNode)) {
                painter->setPen(Qt::NoPen);
                painter->setBrush(primaryColor);
                painter->drawRoundedRect(QRectF(itemRect.x() + 3, itemRect.y() + m_selectMarkTop, 3, itemRect.height() - m_selectMarkTop - m_selectMarkBottom), 1.5, 1.5);
            }
            if (m_lastSelectedNode && node == m_lastSelectedNode) {
                painter->setPen(Qt::NoPen);
                painter->setBrush(primaryColor);
                painter->drawRoundedRect(QRectF(itemRect.x() + 3, itemRect.y() + m_lastSelectMarkTop, 3, itemRect.height() - m_lastSelectMarkTop - m_lastSelectMarkBottom), 1.5, 1.5);
            }
            
            int iconAreaWidth = 40;
            int depth = node->getDepth();
            int leftPadding = 11 + (depth - 1) * 16;
            
            if (node->getAwesome() != ElaIconType::None) {
                static QList<QColor> colors = {
                    QColor(0x00, 0x78, 0xD4), QColor(0x10, 0x7C, 0x10), QColor(0xFF, 0x8C, 0x00),
                    QColor(0xE8, 0x11, 0x23), QColor(0x88, 0x17, 0x98), QColor(0x00, 0xB7, 0xC3),
                    QColor(0xFF, 0xB9, 0x00), QColor(0x74, 0x74, 0x74)
                };
                int colorIndex = (int)node->getAwesome() % colors.size();
                painter->setPen(Qt::NoPen);
                painter->setBrush(colors[colorIndex]);
                int dotSize = 10;
                QRect dotRect(itemRect.x() + leftPadding + (iconAreaWidth - dotSize) / 2, 
                              itemRect.y() + (itemRect.height() - dotSize) / 2, dotSize, dotSize);
                painter->drawEllipse(dotRect);
            }
            
            painter->setPen(textColor);
            QFont font = painter->font();
            font.setPointSize(depth == 1 ? 10 : 9);
            font.setWeight(depth == 1 ? QFont::DemiBold : QFont::Normal);
            painter->setFont(font);
            
            QRect textRect(itemRect.x() + leftPadding + iconAreaWidth, itemRect.y(), 
                          itemRect.width() - leftPadding - iconAreaWidth - 40, itemRect.height());
            painter->drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, node->getNodeTitle());
            
            if (node->getIsExpanderNode()) {
                painter->save();
                QRect arrowRect(itemRect.right() - 34, itemRect.y(), 34, itemRect.height());
                int cx = arrowRect.center().x();
                int cy = arrowRect.center().y();
                
                painter->translate(cx, cy);
                if (m_expandAnimationTargetNode && node == m_expandAnimationTargetNode) {
                    painter->rotate(m_rotate);
                } else {
                    painter->rotate(node->getIsExpanded() ? -180 : 0);
                }
                painter->translate(-cx, -cy);
                
                painter->setPen(QPen(isDark ? QColor("#909090") : QColor("#606060"), 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
                QPainterPath arrowPath;
                arrowPath.moveTo(cx - 4, cy - 2);
                arrowPath.lineTo(cx, cy + 2);
                arrowPath.lineTo(cx + 4, cy - 2);
                painter->drawPath(arrowPath);
                painter->restore();
            }
            
            if (node->getKeyPoints() > 0) {
                int badgeSize = 18;
                QRect badgeRect(itemRect.right() - 50, itemRect.center().y() - badgeSize / 2, badgeSize, badgeSize);
                painter->setPen(Qt::NoPen);
                painter->setBrush(eTheme->dangerColor());
                painter->drawEllipse(badgeRect);
                painter->setPen(Qt::white);
                QFont badgeFont = painter->font();
                badgeFont.setPointSize(8);
                badgeFont.setBold(true);
                painter->setFont(badgeFont);
                QString text = node->getKeyPoints() > 99 ? "99+" : QString::number(node->getKeyPoints());
                painter->drawText(badgeRect, Qt::AlignCenter, text);
            }
            
            painter->restore();
        }
        return;
    }
    default:
        break;
    }
    QProxyStyle::drawControl(element, option, painter, widget);
}

QSize ElaNavigationStyle::sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& size, const QWidget* widget) const {
    switch (type) {
    case CT_ItemViewItem:
        return QSize(size.width(), 40);
    default:
        break;
    }
    return QProxyStyle::sizeFromContents(type, option, size, widget);
}

void ElaNavigationStyle::navigationNodeStateChange(QVariantMap data) {
    if (data.contains("Expand")) {
        ElaNavigationNode* lastExpandNode = m_expandAnimationTargetNode;
        m_opacityAnimationTargetNode = data.value("Expand").value<ElaNavigationNode*>();
        m_expandAnimationTargetNode = m_opacityAnimationTargetNode;
        
        // 透明度动画
        QPropertyAnimation* opacityAnim = new QPropertyAnimation(this, "pOpacity");
        connect(opacityAnim, &QPropertyAnimation::finished, this, [this]() { 
            m_opacityAnimationTargetNode = nullptr; 
        });
        connect(opacityAnim, &QPropertyAnimation::valueChanged, this, [this]() { 
            if (m_navigationView) m_navigationView->viewport()->update(); 
        });
        opacityAnim->setDuration(450);
        opacityAnim->setEasingCurve(QEasingCurve::InOutSine);
        opacityAnim->setKeyValueAt(0.4, 0);
        opacityAnim->setStartValue(0);
        opacityAnim->setEndValue(1);
        opacityAnim->start(QAbstractAnimation::DeleteWhenStopped);
        
        // 箭头旋转动画
        QPropertyAnimation* rotateAnim = new QPropertyAnimation(this, "pRotate");
        connect(rotateAnim, &QPropertyAnimation::finished, this, [this]() { 
            m_expandAnimationTargetNode = nullptr; 
        });
        connect(rotateAnim, &QPropertyAnimation::valueChanged, this, [this]() { 
            if (m_navigationView) m_navigationView->viewport()->update(); 
        });
        rotateAnim->setDuration(300);
        rotateAnim->setEasingCurve(QEasingCurve::InOutSine);
        rotateAnim->setStartValue(lastExpandNode == m_expandAnimationTargetNode ? m_rotate : 0);
        rotateAnim->setEndValue(-180);
        rotateAnim->start(QAbstractAnimation::DeleteWhenStopped);
        
    } else if (data.contains("Collapse")) {
        ElaNavigationNode* lastExpandNode = m_expandAnimationTargetNode;
        m_opacityAnimationTargetNode = data.value("Collapse").value<ElaNavigationNode*>();
        m_expandAnimationTargetNode = m_opacityAnimationTargetNode;
        m_opacity = 0;
        
        // 箭头旋转动画
        QPropertyAnimation* rotateAnim = new QPropertyAnimation(this, "pRotate");
        connect(rotateAnim, &QPropertyAnimation::finished, this, [this]() { 
            m_opacity = 1; 
            m_expandAnimationTargetNode = nullptr; 
        });
        connect(rotateAnim, &QPropertyAnimation::valueChanged, this, [this]() { 
            if (m_navigationView) m_navigationView->viewport()->update(); 
        });
        rotateAnim->setDuration(300);
        rotateAnim->setEasingCurve(QEasingCurve::InOutSine);
        rotateAnim->setStartValue(lastExpandNode == m_expandAnimationTargetNode ? m_rotate : -180);
        rotateAnim->setEndValue(0);
        rotateAnim->start(QAbstractAnimation::DeleteWhenStopped);
        
    } else if (data.contains("SelectMarkChanged")) {
        m_lastSelectedNode = data.value("LastSelectedNode").value<ElaNavigationNode*>();
        ElaNavigationNode* selectedNode = data.value("SelectedNode").value<ElaNavigationNode*>();
        bool direction = compareItemY(selectedNode, m_lastSelectedNode);
        
        m_lastSelectMarkTop = 10;
        m_lastSelectMarkBottom = 10;
        m_selectMarkTop = 10;
        m_selectMarkBottom = 10;
        
        if (direction) {
            // 向上移动
            m_lastSelectMarkTopAnimation->stop();
            m_lastSelectMarkBottomAnimation->stop();
            m_selectMarkTopAnimation->stop();
            m_selectMarkBottomAnimation->stop();
            
            m_lastSelectMarkTopAnimation->setStartValue(10);
            m_lastSelectMarkTopAnimation->setEndValue(0);
            m_lastSelectMarkTopAnimation->start();
            m_isSelectMarkDisplay = false;
        } else {
            // 向下移动
            m_lastSelectMarkTopAnimation->stop();
            m_lastSelectMarkBottomAnimation->stop();
            m_selectMarkTopAnimation->stop();
            m_selectMarkBottomAnimation->stop();
            
            m_lastSelectMarkBottomAnimation->setStartValue(10);
            m_lastSelectMarkBottomAnimation->setEndValue(0);
            m_lastSelectMarkBottomAnimation->start();
            m_isSelectMarkDisplay = false;
        }
        
        if (m_navigationView) m_navigationView->viewport()->update();
    }
}

bool ElaNavigationStyle::compareItemY(ElaNavigationNode* node1, ElaNavigationNode* node2) {
    if (!node1) return false;
    if (!node2) return true;
    if (m_navigationView) {
        QRect rect1 = m_navigationView->visualRect(node1->getModelIndex());
        QRect rect2 = m_navigationView->visualRect(node2->getModelIndex());
        return rect1.top() < rect2.top();
    }
    return false;
}

// ==================== ElaNavigationView ====================
ElaNavigationView::ElaNavigationView(QWidget* parent) : QTreeView(parent), m_navModel(nullptr) {
    setObjectName("ElaNavigationView");
    setStyleSheet("#ElaNavigationView{background-color:transparent;}");
    setAnimated(true);  // 启用内置动画
    setHeaderHidden(true);
    setRootIsDecorated(false);
    setExpandsOnDoubleClick(false);
    setAutoScroll(false);
    setMouseTracking(true);
    setSelectionMode(QAbstractItemView::NoSelection);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setIndentation(0);
    
    m_style = new ElaNavigationStyle(style());
    m_style->setNavigationView(this);
    setStyle(m_style);
    
    bool isDark = eTheme->isDarkMode();
    setStyleSheet(QString(
        "#ElaNavigationView { background: transparent; border: none; outline: none; }"
        "QScrollBar:vertical { background: transparent; width: 6px; margin: 0; }"
        "QScrollBar::handle:vertical { background: %1; border-radius: 3px; min-height: 30px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }"
    ).arg(isDark ? "#555555" : "#C0C0C0"));
    
    connect(eTheme, &ElaTheme::themeModeChanged, [this](ElaThemeType::ThemeMode mode) {
        bool isDark = mode == ElaThemeType::Dark;
        setStyleSheet(QString(
            "#ElaNavigationView { background: transparent; border: none; outline: none; }"
            "QScrollBar:vertical { background: transparent; width: 6px; margin: 0; }"
            "QScrollBar::handle:vertical { background: %1; border-radius: 3px; min-height: 30px; }"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        ).arg(isDark ? "#555555" : "#C0C0C0"));
    });
}

void ElaNavigationView::setModel(ElaNavigationModel* model) {
    m_navModel = model;
    QTreeView::setModel(model);
    connect(model, &ElaNavigationModel::nodeStateChanged, this, &ElaNavigationView::onNodeStateChanged);
}

void ElaNavigationView::mousePressEvent(QMouseEvent* event) {
    QModelIndex index = indexAt(event->pos());
    m_style->setPressIndex(index);
    QTreeView::mousePressEvent(event);
}

void ElaNavigationView::mouseReleaseEvent(QMouseEvent* event) {
    QTreeView::mouseReleaseEvent(event);
    if (event->button() == Qt::LeftButton) {
        QModelIndex index = indexAt(event->pos());
        if (index.isValid()) {
            onClicked(index);
        }
        m_style->setPressIndex(QModelIndex());
    }
}

void ElaNavigationView::drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const {
    Q_UNUSED(painter) Q_UNUSED(rect) Q_UNUSED(index)
}

void ElaNavigationView::onClicked(const QModelIndex& index) {
    if (!m_navModel) return;
    
    ElaNavigationNode* node = m_navModel->nodeFromIndex(index);
    if (!node) return;
    
    node->setModelIndex(index);
    
    if (node->getIsExpanderNode()) {
        bool isCurrentlyExpanded = isExpanded(index);
        QVariantMap data;
        if (isCurrentlyExpanded) {
            data.insert("Collapse", QVariant::fromValue(node));
            node->setIsExpanded(false);
            m_style->navigationNodeStateChange(data);
            collapse(index);
        } else {
            data.insert("Expand", QVariant::fromValue(node));
            node->setIsExpanded(true);
            m_style->navigationNodeStateChange(data);
            expand(index);
        }
    } else {
        m_navModel->setSelectedNode(node);
        ElaNavigationType::NavigationNodeType nodeType = node->getIsFooterNode() ? ElaNavigationType::FooterNode : ElaNavigationType::PageNode;
        emit m_navModel->nodeClicked(nodeType, node->getNodeKey());
    }
}

void ElaNavigationView::onNodeStateChanged(QVariantMap data) {
    m_style->navigationNodeStateChange(data);
}

// ==================== ElaUserInfoCard ====================
ElaUserInfoCard::ElaUserInfoCard(QWidget* parent) : QWidget(parent), m_hoverProgress(0.0) {
    setFixedHeight(60);
    setCursor(Qt::PointingHandCursor);
    m_hoverAnim = new QVariantAnimation(this);
    m_hoverAnim->setDuration(150);
    connect(m_hoverAnim, &QVariantAnimation::valueChanged, [this](const QVariant& v) { m_hoverProgress = v.toReal(); update(); });
}

void ElaUserInfoCard::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    if (m_hoverProgress > 0) {
        QColor bgColor = eTheme->hoverColor();
        bgColor.setAlphaF(bgColor.alphaF() * m_hoverProgress);
        painter.setPen(Qt::NoPen);
        painter.setBrush(bgColor);
        painter.drawRoundedRect(rect().adjusted(6, 4, -6, -4), 6, 6);
    }
    
    int avatarSize = 40, margin = 12;
    QRect avatarRect(margin, (height() - avatarSize) / 2, avatarSize, avatarSize);
    painter.setPen(Qt::NoPen);
    painter.setBrush(eTheme->primaryColor());
    painter.drawEllipse(avatarRect);
    
    if (!m_pixmap.isNull()) {
        QPainterPath clipPath;
        clipPath.addEllipse(avatarRect);
        painter.setClipPath(clipPath);
        painter.drawPixmap(avatarRect, m_pixmap.scaled(avatarSize, avatarSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        painter.setClipping(false);
    } else {
        painter.setPen(QPen(Qt::white, 2));
        int cx = avatarRect.center().x(), cy = avatarRect.center().y();
        painter.drawEllipse(QPoint(cx, cy - 4), 6, 6);
        painter.drawArc(cx - 10, cy + 2, 20, 16, 0, 180 * 16);
    }
    
    int textLeft = margin + avatarSize + 10;
    painter.setPen(eTheme->textColor());
    QFont titleFont = painter.font();
    titleFont.setPointSize(10);
    titleFont.setWeight(QFont::DemiBold);
    painter.setFont(titleFont);
    painter.drawText(QRect(textLeft, 10, width() - textLeft - margin, 20), Qt::AlignLeft | Qt::AlignVCenter, m_title.isEmpty() ? "用户" : m_title);
    
    painter.setPen(eTheme->textSecondaryColor());
    QFont subFont = painter.font();
    subFont.setPointSize(9);
    subFont.setWeight(QFont::Normal);
    painter.setFont(subFont);
    painter.drawText(QRect(textLeft, 30, width() - textLeft - margin, 20), Qt::AlignLeft | Qt::AlignVCenter, m_subTitle.isEmpty() ? "欢迎使用" : m_subTitle);
}

void ElaUserInfoCard::mousePressEvent(QMouseEvent* event) { Q_UNUSED(event) emit clicked(); }
void ElaUserInfoCard::enterEvent(QEvent* event) { Q_UNUSED(event) m_hoverAnim->stop(); m_hoverAnim->setStartValue(m_hoverProgress); m_hoverAnim->setEndValue(1.0); m_hoverAnim->start(); }
void ElaUserInfoCard::leaveEvent(QEvent* event) { Q_UNUSED(event) m_hoverAnim->stop(); m_hoverAnim->setStartValue(m_hoverProgress); m_hoverAnim->setEndValue(0.0); m_hoverAnim->start(); }

// ==================== ElaNavigationBar ====================
ElaNavigationBar::ElaNavigationBar(QWidget* parent) : QWidget(parent), m_displayMode(ElaNavigationType::Maximal) {
    m_navModel = new ElaNavigationModel(this);
    setupUI();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaNavigationBar::onThemeChanged);
    connect(m_navModel, &ElaNavigationModel::nodeClicked, this, &ElaNavigationBar::onNodeClicked);
    applyTheme();
}

ElaNavigationBar::~ElaNavigationBar() {}

void ElaNavigationBar::setupUI() {
    setObjectName("ElaNavigationBar");
    setFixedWidth(260);
    
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    m_userInfoCard = new ElaUserInfoCard(this);
    m_userInfoCard->setVisible(false);
    connect(m_userInfoCard, &ElaUserInfoCard::clicked, this, &ElaNavigationBar::userInfoCardClicked);
    m_mainLayout->addWidget(m_userInfoCard);
    
    m_searchWidget = new QWidget();
    m_searchWidget->setFixedHeight(52);
    QHBoxLayout* searchLayout = new QHBoxLayout(m_searchWidget);
    searchLayout->setContentsMargins(12, 8, 12, 8);
    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("搜索...");
    m_searchEdit->setFixedHeight(36);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &ElaNavigationBar::onSearchTextChanged);
    searchLayout->addWidget(m_searchEdit);
    m_mainLayout->addWidget(m_searchWidget);
    
    m_navView = new ElaNavigationView();
    m_navView->setModel(m_navModel);
    m_mainLayout->addWidget(m_navView, 1);
    
    m_footerWidget = new QWidget();
    m_footerWidget->setFixedHeight(56);
    QHBoxLayout* footerLayout = new QHBoxLayout(m_footerWidget);
    footerLayout->setContentsMargins(12, 8, 12, 12);
    footerLayout->setSpacing(8);
    
    m_settingsBtn = new QPushButton();
    m_settingsBtn->setFixedSize(36, 36);
    m_settingsBtn->setCursor(Qt::PointingHandCursor);
    m_settingsBtn->setToolTip("设置");
    connect(m_settingsBtn, &QPushButton::clicked, this, &ElaNavigationBar::settingsButtonClicked);
    footerLayout->addWidget(m_settingsBtn);
    
    m_aboutBtn = new QPushButton();
    m_aboutBtn->setFixedSize(36, 36);
    m_aboutBtn->setCursor(Qt::PointingHandCursor);
    m_aboutBtn->setToolTip("关于");
    connect(m_aboutBtn, &QPushButton::clicked, this, &ElaNavigationBar::aboutButtonClicked);
    footerLayout->addWidget(m_aboutBtn);
    
    footerLayout->addStretch();
    
    m_themeBtn = new QPushButton();
    m_themeBtn->setFixedSize(36, 36);
    m_themeBtn->setCursor(Qt::PointingHandCursor);
    m_themeBtn->setToolTip("切换主题");
    connect(m_themeBtn, &QPushButton::clicked, []() { eTheme->setThemeMode(eTheme->isDarkMode() ? ElaThemeType::Light : ElaThemeType::Dark); });
    footerLayout->addWidget(m_themeBtn);
    m_mainLayout->addWidget(m_footerWidget);
}

void ElaNavigationBar::setUserInfoCardVisible(bool isVisible) { m_userInfoCard->setVisible(isVisible); }
void ElaNavigationBar::setUserInfoCardPixmap(QPixmap pix) { m_userInfoCard->setPixmap(pix); }
void ElaNavigationBar::setUserInfoCardTitle(QString title) { m_userInfoCard->setTitle(title); }
void ElaNavigationBar::setUserInfoCardSubTitle(QString subTitle) { m_userInfoCard->setSubTitle(subTitle); }

ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addExpanderNode(QString expanderTitle, QString& expanderKey, ElaIconType::IconName awesome) {
    return m_navModel->addExpanderNode(expanderTitle, expanderKey, QString(), awesome);
}

ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addExpanderNode(QString expanderTitle, QString& expanderKey, QString targetExpanderKey, ElaIconType::IconName awesome) {
    return m_navModel->addExpanderNode(expanderTitle, expanderKey, targetExpanderKey, awesome);
}

ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addPageNode(QString pageTitle, QWidget* page, ElaIconType::IconName awesome) {
    QString key;
    auto result = m_navModel->addPageNode(pageTitle, page, key, QString(), 0, awesome);
    if (result == ElaNavigationType::Success) emit navigationNodeAdded(ElaNavigationType::PageNode, key, page);
    return result;
}

ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addPageNode(QString pageTitle, QWidget* page, QString targetExpanderKey, ElaIconType::IconName awesome) {
    QString key;
    auto result = m_navModel->addPageNode(pageTitle, page, key, targetExpanderKey, 0, awesome);
    if (result == ElaNavigationType::Success) emit navigationNodeAdded(ElaNavigationType::PageNode, key, page);
    return result;
}

ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addPageNode(QString pageTitle, QWidget* page, int keyPoints, ElaIconType::IconName awesome) {
    QString key;
    auto result = m_navModel->addPageNode(pageTitle, page, key, QString(), keyPoints, awesome);
    if (result == ElaNavigationType::Success) emit navigationNodeAdded(ElaNavigationType::PageNode, key, page);
    return result;
}

ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addPageNode(QString pageTitle, QWidget* page, QString targetExpanderKey, int keyPoints, ElaIconType::IconName awesome) {
    QString key;
    auto result = m_navModel->addPageNode(pageTitle, page, key, targetExpanderKey, keyPoints, awesome);
    if (result == ElaNavigationType::Success) emit navigationNodeAdded(ElaNavigationType::PageNode, key, page);
    return result;
}

ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addFooterNode(QString, QString&, int, ElaIconType::IconName) { return ElaNavigationType::Success; }
ElaNavigationType::NodeOperateReturnType ElaNavigationBar::addFooterNode(QString, QWidget*, QString&, int, ElaIconType::IconName) { return ElaNavigationType::Success; }

bool ElaNavigationBar::getNodeIsExpanded(QString expanderKey) const { return m_navModel->isExpanded(expanderKey); }

void ElaNavigationBar::expandNode(QString expanderKey) {
    ElaNavigationNode* node = m_navModel->nodeByKey(expanderKey);
    if (node && node->getIsExpanderNode()) {
        QModelIndex index = m_navModel->getNodeIndex(node);
        if (!m_navView->isExpanded(index)) {
            node->setIsExpanded(true);
            m_navView->expand(index);
        }
    }
}

void ElaNavigationBar::collapseNode(QString expanderKey) {
    ElaNavigationNode* node = m_navModel->nodeByKey(expanderKey);
    if (node && node->getIsExpanderNode()) {
        QModelIndex index = m_navModel->getNodeIndex(node);
        if (m_navView->isExpanded(index)) {
            node->setIsExpanded(false);
            m_navView->collapse(index);
        }
    }
}

void ElaNavigationBar::setNodeKeyPoints(QString nodeKey, int keyPoints) { if (auto n = m_navModel->nodeByKey(nodeKey)) n->setKeyPoints(keyPoints); }
int ElaNavigationBar::getNodeKeyPoints(QString nodeKey) const { auto n = m_navModel->nodeByKey(nodeKey); return n ? n->getKeyPoints() : 0; }
void ElaNavigationBar::setNodeTitle(QString nodeKey, QString nodeTitle) { if (auto n = m_navModel->nodeByKey(nodeKey)) n->setNodeTitle(nodeTitle); }
QString ElaNavigationBar::getNodeTitle(QString nodeKey) const { auto n = m_navModel->nodeByKey(nodeKey); return n ? n->getNodeTitle() : QString(); }

void ElaNavigationBar::navigation(QString pageKey, bool, bool isRouteBack) {
    if (auto node = m_navModel->nodeByKey(pageKey)) {
        m_navModel->setSelectedNode(node);
        emit navigationNodeClicked(node->getIsFooterNode() ? ElaNavigationType::FooterNode : ElaNavigationType::PageNode, pageKey, isRouteBack);
    }
}

QWidget* ElaNavigationBar::getPageByKey(const QString& key) const { return m_navModel->getPageByKey(key); }
void ElaNavigationBar::setNavigationBarWidth(int width) { setFixedWidth(width); }
int ElaNavigationBar::getNavigationBarWidth() const { return this->width(); }

void ElaNavigationBar::setDisplayMode(ElaNavigationType::NavigationDisplayMode mode, bool) {
    m_displayMode = mode;
    switch (mode) {
    case ElaNavigationType::Minimal: setFixedWidth(0); break;
    case ElaNavigationType::Compact: setFixedWidth(60); break;
    default: setFixedWidth(260); break;
    }
}

ElaNavigationType::NavigationDisplayMode ElaNavigationBar::getDisplayMode() const { return m_displayMode; }

void ElaNavigationBar::onThemeChanged(ElaThemeType::ThemeMode) { applyTheme(); }

void ElaNavigationBar::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    bool isDark = eTheme->isDarkMode();
    QLinearGradient gradient(0, 0, width(), height());
    gradient.setColorAt(0, isDark ? QColor(0x2B, 0x2B, 0x2B) : QColor(0xFA, 0xFA, 0xFA));
    gradient.setColorAt(1, isDark ? QColor(0x23, 0x23, 0x23) : QColor(0xF0, 0xF0, 0xF0));
    painter.setPen(Qt::NoPen);
    painter.setBrush(gradient);
    painter.drawRect(rect());
    painter.setPen(eTheme->borderColor());
    painter.drawLine(width() - 1, 0, width() - 1, height());
}

void ElaNavigationBar::onNodeClicked(ElaNavigationType::NavigationNodeType type, const QString& key) { emit navigationNodeClicked(type, key, false); }
void ElaNavigationBar::onSearchTextChanged(const QString&) {}

void ElaNavigationBar::applyTheme() {
    bool isDark = eTheme->isDarkMode();
    m_searchWidget->setStyleSheet("background: transparent;");
    m_searchEdit->setStyleSheet(QString(
        "QLineEdit { background: %1; border: 1px solid %2; border-radius: 8px; padding: 0 12px; color: %3; font-size: 10pt; }"
        "QLineEdit:focus { border: 2px solid %4; background: %5; }"
    ).arg(isDark ? "#3A3A3A" : "#FFFFFF").arg(eTheme->borderColor().name()).arg(eTheme->textColor().name()).arg(eTheme->primaryColor().name()).arg(eTheme->surfaceColor().name()));
    m_footerWidget->setStyleSheet(QString("background: transparent; border-top: 1px solid %1;").arg(eTheme->borderColor().name()));
    QString btnStyle = QString("QPushButton { background: transparent; border: none; border-radius: 8px; } QPushButton:hover { background: %1; }").arg(eTheme->hoverColor().name());
    m_themeBtn->setStyleSheet(btnStyle);
    m_settingsBtn->setStyleSheet(btnStyle);
    m_aboutBtn->setStyleSheet(btnStyle);
    
    QColor color = eTheme->textSecondaryColor();
    int cx = 10, cy = 10;
    
    QPixmap settingsPm(20, 20); settingsPm.fill(Qt::transparent);
    QPainter sp(&settingsPm); sp.setRenderHint(QPainter::Antialiasing); sp.setPen(QPen(color, 1.5)); sp.setBrush(Qt::NoBrush);
    sp.drawEllipse(QPoint(cx, cy), 4, 4);
    for (int i = 0; i < 8; ++i) { double a = i * M_PI / 4; sp.drawLine(cx + 5 * qCos(a), cy + 5 * qSin(a), cx + 8 * qCos(a), cy + 8 * qSin(a)); }
    m_settingsBtn->setIcon(QIcon(settingsPm));
    
    QPixmap aboutPm(20, 20); aboutPm.fill(Qt::transparent);
    QPainter ap(&aboutPm); ap.setRenderHint(QPainter::Antialiasing); ap.setPen(QPen(color, 1.5)); ap.setBrush(Qt::NoBrush);
    ap.drawEllipse(QPoint(cx, cy), 8, 8); ap.setPen(QPen(color, 2)); ap.drawLine(cx, cy - 2, cx, cy + 4);
    ap.setBrush(color); ap.setPen(Qt::NoPen); ap.drawEllipse(QPoint(cx, cy - 5), 1, 1);
    m_aboutBtn->setIcon(QIcon(aboutPm));
    
    QPixmap themePm(20, 20); themePm.fill(Qt::transparent);
    QPainter p(&themePm); p.setRenderHint(QPainter::Antialiasing); p.setPen(QPen(color, 1.5));
    int r = 7;
    if (isDark) {
        QPainterPath moon; moon.addEllipse(cx - r, cy - r, r * 2, r * 2);
        QPainterPath cut; cut.addEllipse(cx - r / 2, cy - r - r / 3, r * 1.5, r * 1.5);
        p.fillPath(moon.subtracted(cut), color);
    } else {
        p.setBrush(color); p.drawEllipse(QPoint(cx, cy), r - 3, r - 3); p.setPen(QPen(color, 2));
        for (int i = 0; i < 8; ++i) { double a = i * M_PI / 4; p.drawLine(cx + (r - 1) * qCos(a), cy + (r - 1) * qSin(a), cx + (r + 2) * qCos(a), cy + (r + 2) * qSin(a)); }
    }
    m_themeBtn->setIcon(QIcon(themePm));
}
