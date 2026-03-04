#ifndef ELANAVIGATIONBAR_H
#define ELANAVIGATIONBAR_H

#include <QWidget>
#include <QTreeView>
#include <QListView>
#include <QStyledItemDelegate>
#include <QAbstractItemModel>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPropertyAnimation>
#include <QVariantAnimation>
#include <QProxyStyle>
#include <QMap>
#include <QList>

#include "ElaDef.h"
#include "ElaTheme.h"

class ElaNavigationBar;
class ElaNavigationView;
class ElaNavigationModel;

// ==================== ElaNavigationNode ====================
class ElaNavigationNode : public QObject
{
    Q_OBJECT
public:
    explicit ElaNavigationNode(const QString& title, ElaNavigationNode* parent = nullptr);
    ~ElaNavigationNode();
    
    QString getNodeKey() const { return m_nodeKey; }
    QString getNodeTitle() const { return m_title; }
    void setNodeTitle(const QString& title) { m_title = title; }
    
    ElaIconType::IconName getAwesome() const { return m_icon; }
    void setAwesome(ElaIconType::IconName icon) { m_icon = icon; }
    
    int getKeyPoints() const { return m_keyPoints; }
    void setKeyPoints(int kp) { m_keyPoints = kp; }
    
    int getDepth() const { return m_depth; }
    void setDepth(int d) { m_depth = d; }
    
    bool getIsExpanded() const { return m_isExpanded; }
    void setIsExpanded(bool expanded);
    
    bool getIsExpanderNode() const { return m_isExpanderNode; }
    void setIsExpanderNode(bool expander) { m_isExpanderNode = expander; }
    
    bool getIsRootNode() const { return m_isRootNode; }
    void setIsRootNode(bool root) { m_isRootNode = root; }
    
    bool getIsFooterNode() const { return m_isFooter; }
    void setIsFooterNode(bool footer) { m_isFooter = footer; }
    
    bool getIsVisible() const { return m_isVisible; }
    void setIsVisible(bool visible) { m_isVisible = visible; }
    
    ElaNavigationNode* getParentNode() const { return m_parent; }
    void setParentNode(ElaNavigationNode* parent) { m_parent = parent; }
    
    QList<ElaNavigationNode*>& getChildrenNodes() { return m_children; }
    const QList<ElaNavigationNode*>& getChildrenNodes() const { return m_children; }
    void appendChildNode(ElaNavigationNode* child);
    
    QWidget* getPage() const { return m_page; }
    void setPage(QWidget* page) { m_page = page; }
    
    QModelIndex getModelIndex() const { return m_modelIndex; }
    void setModelIndex(const QModelIndex& index) { m_modelIndex = index; }
    
    int getRow() const;
    ElaNavigationNode* getOriginalNode();
    void setChildVisible(bool isVisible);
    
    static int s_keyCounter;
    
private:
    QString m_nodeKey;
    QString m_title;
    ElaIconType::IconName m_icon;
    int m_keyPoints;
    int m_depth;
    bool m_isExpanded;
    bool m_isFooter;
    bool m_isVisible;
    bool m_isRootNode;
    bool m_isExpanderNode;
    ElaNavigationNode* m_parent;
    QList<ElaNavigationNode*> m_children;
    QWidget* m_page;
    QModelIndex m_modelIndex;
};

// ==================== ElaNavigationModel ====================
class ElaNavigationModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit ElaNavigationModel(QObject* parent = nullptr);
    ~ElaNavigationModel();
    
    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    
    ElaNavigationType::NodeOperateReturnType addExpanderNode(const QString& title, QString& key, const QString& parentKey = QString(), ElaIconType::IconName icon = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addPageNode(const QString& title, QWidget* page, QString& key, const QString& parentKey = QString(), int keyPoints = 0, ElaIconType::IconName icon = ElaIconType::None);
    
    ElaNavigationNode* getSelectedNode() const { return m_selectedNode; }
    void setSelectedNode(ElaNavigationNode* node);
    ElaNavigationNode* getSelectedExpandedNode() const;
    
    ElaNavigationNode* nodeFromIndex(const QModelIndex& index) const;
    ElaNavigationNode* nodeByKey(const QString& key) const { return m_nodeMap.value(key); }
    QWidget* getPageByKey(const QString& key) const;
    
    bool isExpanded(const QString& key) const;
    QModelIndex getNodeIndex(ElaNavigationNode* node) const;
    
signals:
    void nodeClicked(ElaNavigationType::NavigationNodeType type, const QString& key);
    void nodeStateChanged(QVariantMap data);
    
private:
    ElaNavigationNode* m_rootNode;
    QMap<QString, ElaNavigationNode*> m_nodeMap;
    ElaNavigationNode* m_selectedNode;
};

// ==================== ElaNavigationStyle ====================
class ElaNavigationStyle : public QProxyStyle
{
    Q_OBJECT
    Q_PROPERTY(qreal pOpacity READ pOpacity WRITE setPOpacity)
    Q_PROPERTY(qreal pRotate READ pRotate WRITE setPRotate)
    Q_PROPERTY(qreal pLastSelectMarkTop READ pLastSelectMarkTop WRITE setPLastSelectMarkTop)
    Q_PROPERTY(qreal pLastSelectMarkBottom READ pLastSelectMarkBottom WRITE setPLastSelectMarkBottom)
    Q_PROPERTY(qreal pSelectMarkTop READ pSelectMarkTop WRITE setPSelectMarkTop)
    Q_PROPERTY(qreal pSelectMarkBottom READ pSelectMarkBottom WRITE setPSelectMarkBottom)
public:
    explicit ElaNavigationStyle(QStyle* style = nullptr);
    ~ElaNavigationStyle();
    
    void drawPrimitive(PrimitiveElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget = nullptr) const override;
    void drawControl(ControlElement element, const QStyleOption* option, QPainter* painter, const QWidget* widget = nullptr) const override;
    QSize sizeFromContents(ContentsType type, const QStyleOption* option, const QSize& size, const QWidget* widget) const override;
    
    void setNavigationView(ElaNavigationView* view) { m_navigationView = view; }
    void setPressIndex(const QModelIndex& index) { m_pressIndex = index; }
    
    void navigationNodeStateChange(QVariantMap data);
    
    qreal pOpacity() const { return m_opacity; }
    void setPOpacity(qreal o) { m_opacity = o; }
    qreal pRotate() const { return m_rotate; }
    void setPRotate(qreal r) { m_rotate = r; }
    qreal pLastSelectMarkTop() const { return m_lastSelectMarkTop; }
    void setPLastSelectMarkTop(qreal v) { m_lastSelectMarkTop = v; }
    qreal pLastSelectMarkBottom() const { return m_lastSelectMarkBottom; }
    void setPLastSelectMarkBottom(qreal v) { m_lastSelectMarkBottom = v; }
    qreal pSelectMarkTop() const { return m_selectMarkTop; }
    void setPSelectMarkTop(qreal v) { m_selectMarkTop = v; }
    qreal pSelectMarkBottom() const { return m_selectMarkBottom; }
    void setPSelectMarkBottom(qreal v) { m_selectMarkBottom = v; }
    
private:
    bool compareItemY(ElaNavigationNode* node1, ElaNavigationNode* node2);
    
    ElaNavigationView* m_navigationView;
    QModelIndex m_pressIndex;
    ElaThemeType::ThemeMode m_themeMode;
    
    qreal m_opacity;
    qreal m_rotate;
    qreal m_lastSelectMarkTop;
    qreal m_lastSelectMarkBottom;
    qreal m_selectMarkTop;
    qreal m_selectMarkBottom;
    
    bool m_isSelectMarkDisplay;
    ElaNavigationNode* m_opacityAnimationTargetNode;
    ElaNavigationNode* m_expandAnimationTargetNode;
    ElaNavigationNode* m_lastSelectedNode;
    
    QPropertyAnimation* m_lastSelectMarkTopAnimation;
    QPropertyAnimation* m_lastSelectMarkBottomAnimation;
    QPropertyAnimation* m_selectMarkTopAnimation;
    QPropertyAnimation* m_selectMarkBottomAnimation;
};

// ==================== ElaNavigationView ====================
class ElaNavigationView : public QTreeView
{
    Q_OBJECT
public:
    explicit ElaNavigationView(QWidget* parent = nullptr);
    
    void setModel(ElaNavigationModel* model);
    ElaNavigationModel* navModel() const { return m_navModel; }
    ElaNavigationStyle* navStyle() const { return m_style; }
    
protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const override;
    
private slots:
    void onClicked(const QModelIndex& index);
    void onNodeStateChanged(QVariantMap data);
    
private:
    ElaNavigationModel* m_navModel;
    ElaNavigationStyle* m_style;
};

// ==================== ElaUserInfoCard ====================
class ElaUserInfoCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaUserInfoCard(QWidget* parent = nullptr);
    void setPixmap(const QPixmap& pixmap) { m_pixmap = pixmap; update(); }
    void setTitle(const QString& title) { m_title = title; update(); }
    void setSubTitle(const QString& subTitle) { m_subTitle = subTitle; update(); }
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
signals:
    void clicked();
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
private:
    QPixmap m_pixmap;
    QString m_title;
    QString m_subTitle;
    qreal m_hoverProgress;
    QVariantAnimation* m_hoverAnim;
};

// ==================== ElaNavigationBar ====================
class ELA_EXPORT ElaNavigationBar : public QWidget
{
    Q_OBJECT
public:
    explicit ElaNavigationBar(QWidget* parent = nullptr);
    ~ElaNavigationBar();
    
    void setUserInfoCardVisible(bool isVisible);
    void setUserInfoCardPixmap(QPixmap pix);
    void setUserInfoCardTitle(QString title);
    void setUserInfoCardSubTitle(QString subTitle);
    
    ElaNavigationType::NodeOperateReturnType addExpanderNode(QString expanderTitle, QString& expanderKey, ElaIconType::IconName awesome = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addExpanderNode(QString expanderTitle, QString& expanderKey, QString targetExpanderKey, ElaIconType::IconName awesome = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addPageNode(QString pageTitle, QWidget* page, ElaIconType::IconName awesome = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addPageNode(QString pageTitle, QWidget* page, QString targetExpanderKey, ElaIconType::IconName awesome = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addPageNode(QString pageTitle, QWidget* page, int keyPoints, ElaIconType::IconName awesome = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addPageNode(QString pageTitle, QWidget* page, QString targetExpanderKey, int keyPoints, ElaIconType::IconName awesome = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addFooterNode(QString footerTitle, QString& footerKey, int keyPoints = 0, ElaIconType::IconName awesome = ElaIconType::None);
    ElaNavigationType::NodeOperateReturnType addFooterNode(QString footerTitle, QWidget* page, QString& footerKey, int keyPoints = 0, ElaIconType::IconName awesome = ElaIconType::None);
    
    bool getNodeIsExpanded(QString expanderKey) const;
    void expandNode(QString expanderKey);
    void collapseNode(QString expanderKey);
    void setNodeKeyPoints(QString nodeKey, int keyPoints);
    int getNodeKeyPoints(QString nodeKey) const;
    void setNodeTitle(QString nodeKey, QString nodeTitle);
    QString getNodeTitle(QString nodeKey) const;
    
    void navigation(QString pageKey, bool isLogClicked = true, bool isRouteBack = false);
    QWidget* getPageByKey(const QString& key) const;
    
    void setNavigationBarWidth(int width);
    int getNavigationBarWidth() const;
    void setDisplayMode(ElaNavigationType::NavigationDisplayMode mode, bool isAnimation = true);
    ElaNavigationType::NavigationDisplayMode getDisplayMode() const;
    
signals:
    void userInfoCardClicked();
    void settingsButtonClicked();
    void aboutButtonClicked();
    void navigationNodeClicked(ElaNavigationType::NavigationNodeType nodeType, QString nodeKey, bool isRouteBack);
    void navigationNodeAdded(ElaNavigationType::NavigationNodeType nodeType, QString nodeKey, QWidget* page);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private slots:
    void onThemeChanged(ElaThemeType::ThemeMode themeMode);
    void onNodeClicked(ElaNavigationType::NavigationNodeType type, const QString& key);
    void onSearchTextChanged(const QString& text);
    
private:
    void setupUI();
    void applyTheme();
    
    QVBoxLayout* m_mainLayout;
    ElaUserInfoCard* m_userInfoCard;
    QWidget* m_searchWidget;
    QLineEdit* m_searchEdit;
    ElaNavigationView* m_navView;
    ElaNavigationModel* m_navModel;
    QWidget* m_footerWidget;
    QPushButton* m_settingsBtn;
    QPushButton* m_aboutBtn;
    QPushButton* m_themeBtn;
    ElaNavigationType::NavigationDisplayMode m_displayMode;
};

#endif // ELANAVIGATIONBAR_H
