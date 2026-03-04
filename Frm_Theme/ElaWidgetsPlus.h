#ifndef ELAWIDGETSPLUS_H
#define ELAWIDGETSPLUS_H

#include <QWidget>
#include <QScrollArea>
#include <QProgressBar>
#include <QAbstractButton>
#include <QDialog>
#include <QFrame>
#include <QLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollBar>
#include <QStatusBar>
#include <QListWidget>
#include <QLineEdit>
#include <QPropertyAnimation>
#include <QPainter>
#include <QTimer>
#include <QMouseEvent>
#include <QToolBar>
#include "ElaDef.h"
#include "ElaTheme.h"

// ==================== ElaScrollArea ====================
class ELA_EXPORT ElaScrollArea : public QScrollArea
{
    Q_OBJECT
public:
    explicit ElaScrollArea(QWidget* parent = nullptr);
    
    void setIsGrabGesture(bool isGrab);
    bool getIsGrabGesture() const { return m_isGrabGesture; }
    
    void setIsOverShoot(bool isOverShoot);
    bool getIsOverShoot() const { return m_isOverShoot; }
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    bool m_isGrabGesture;
    bool m_isOverShoot;
};

// ==================== ElaScrollBar ====================
class ELA_EXPORT ElaScrollBar : public QScrollBar
{
    Q_OBJECT
    Q_PROPERTY(qreal pExpand READ pExpand WRITE setPExpand)
public:
    explicit ElaScrollBar(QWidget* parent = nullptr);
    explicit ElaScrollBar(Qt::Orientation orientation, QWidget* parent = nullptr);
    
    void setIsAnimation(bool isAnimation) { m_isAnimation = isAnimation; }
    bool getIsAnimation() const { return m_isAnimation; }
    
    qreal pExpand() const { return m_expand; }
    void setPExpand(qreal e) { m_expand = e; update(); }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    bool m_isAnimation;
    qreal m_expand;
    QPropertyAnimation* m_expandAnimation;
};

// ==================== ElaProgressBar ====================
class ELA_EXPORT ElaProgressBar : public QProgressBar
{
    Q_OBJECT
public:
    explicit ElaProgressBar(QWidget* parent = nullptr);
    
    void setIsIndeterminate(bool isIndeterminate);
    bool getIsIndeterminate() const { return m_isIndeterminate; }
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    bool m_isIndeterminate;
    qreal m_indeterminatePos;
    QTimer* m_indeterminateTimer;
};

// ==================== ElaProgressRing ====================
class ELA_EXPORT ElaProgressRing : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int value READ value WRITE setValue)
    Q_PROPERTY(int minimum READ minimum WRITE setMinimum)
    Q_PROPERTY(int maximum READ maximum WRITE setMaximum)
public:
    explicit ElaProgressRing(QWidget* parent = nullptr);
    
    int value() const { return m_value; }
    void setValue(int value);
    
    int minimum() const { return m_minimum; }
    void setMinimum(int min);
    
    int maximum() const { return m_maximum; }
    void setMaximum(int max);
    
    void setRange(int min, int max);
    
    void setIsIndeterminate(bool isIndeterminate);
    bool getIsIndeterminate() const { return m_isIndeterminate; }
    
    void setRingWidth(int width) { m_ringWidth = width; update(); }
    int getRingWidth() const { return m_ringWidth; }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    int m_value;
    int m_minimum;
    int m_maximum;
    int m_ringWidth;
    bool m_isIndeterminate;
    qreal m_indeterminateAngle;
    QTimer* m_indeterminateTimer;
};

// ==================== ElaToggleSwitch ====================
class ELA_EXPORT ElaToggleSwitch : public QAbstractButton
{
    Q_OBJECT
    Q_PROPERTY(qreal circleX READ circleX WRITE setCircleX)
public:
    explicit ElaToggleSwitch(QWidget* parent = nullptr);
    
    bool isToggled() const { return isChecked(); }
    void setToggled(bool toggled) { setChecked(toggled); }
    
    qreal circleX() const { return m_circleX; }
    void setCircleX(qreal x) { m_circleX = x; update(); }
    
signals:
    void toggled(bool checked);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    QSize sizeHint() const override;
    
private:
    void startAnimation();
    
    qreal m_circleX;
    QPropertyAnimation* m_animation;
};

// ==================== ElaToggleButton ====================
class ELA_EXPORT ElaToggleButton : public QAbstractButton
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaToggleButton(QWidget* parent = nullptr);
    explicit ElaToggleButton(const QString& text, QWidget* parent = nullptr);
    
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
    
signals:
    void toggled(bool checked);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    QSize sizeHint() const override;
    
private:
    qreal m_hoverProgress;
    QPropertyAnimation* m_hoverAnimation;
};

// ==================== ElaRadioButton ====================
class ELA_EXPORT ElaRadioButton : public QAbstractButton
{
    Q_OBJECT
    Q_PROPERTY(qreal circleSize READ circleSize WRITE setCircleSize)
public:
    explicit ElaRadioButton(QWidget* parent = nullptr);
    explicit ElaRadioButton(const QString& text, QWidget* parent = nullptr);
    
    qreal circleSize() const { return m_circleSize; }
    void setCircleSize(qreal s) { m_circleSize = s; update(); }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    QSize sizeHint() const override;
    
private:
    void startAnimation();
    
    qreal m_circleSize;
    QPropertyAnimation* m_animation;
};

// ==================== ElaContentDialog ====================
class ELA_EXPORT ElaContentDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ElaContentDialog(QWidget* parent = nullptr);
    
    void setLeftButtonText(const QString& text);
    void setMiddleButtonText(const QString& text);
    void setRightButtonText(const QString& text);
    
    void setCentralWidget(QWidget* widget);
    
    void setLeftButtonVisible(bool visible);
    void setMiddleButtonVisible(bool visible);
    void setRightButtonVisible(bool visible);
    
signals:
    void leftButtonClicked();
    void middleButtonClicked();
    void rightButtonClicked();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    void setupUI();
    
    QWidget* m_centralWidget;
    QPushButton* m_leftBtn;
    QPushButton* m_middleBtn;
    QPushButton* m_rightBtn;
    QVBoxLayout* m_mainLayout;
};

// ==================== ElaInteractiveCard ====================
class ELA_EXPORT ElaInteractiveCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaInteractiveCard(QWidget* parent = nullptr);
    
    void setTitle(const QString& title) { m_title = title; update(); }
    QString getTitle() const { return m_title; }
    
    void setSubTitle(const QString& subTitle) { m_subTitle = subTitle; update(); }
    QString getSubTitle() const { return m_subTitle; }
    
    void setCardPixmap(const QPixmap& pixmap) { m_pixmap = pixmap; update(); }
    QPixmap getCardPixmap() const { return m_pixmap; }
    
    void setCardPixmapSize(const QSize& size) { m_pixmapSize = size; update(); }
    QSize getCardPixmapSize() const { return m_pixmapSize; }
    
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
    
signals:
    void clicked();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    QString m_title;
    QString m_subTitle;
    QPixmap m_pixmap;
    QSize m_pixmapSize;
    qreal m_hoverProgress;
    QPropertyAnimation* m_hoverAnimation;
    bool m_isPressed;
};

// ==================== ElaFlowLayout ====================
class ELA_EXPORT ElaFlowLayout : public QLayout
{
    Q_OBJECT
public:
    explicit ElaFlowLayout(QWidget* parent = nullptr, int margin = -1, int hSpacing = -1, int vSpacing = -1);
    ~ElaFlowLayout();
    
    void addItem(QLayoutItem* item) override;
    int horizontalSpacing() const;
    int verticalSpacing() const;
    Qt::Orientations expandingDirections() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int) const override;
    int count() const override;
    QLayoutItem* itemAt(int index) const override;
    QSize minimumSize() const override;
    void setGeometry(const QRect& rect) override;
    QSize sizeHint() const override;
    QLayoutItem* takeAt(int index) override;
    
    void setIsAnimation(bool isAnimation) { m_isAnimation = isAnimation; }
    bool getIsAnimation() const { return m_isAnimation; }
    
private:
    int doLayout(const QRect& rect, bool testOnly) const;
    int smartSpacing(QStyle::PixelMetric pm) const;
    
    QList<QLayoutItem*> m_itemList;
    int m_hSpace;
    int m_vSpace;
    bool m_isAnimation;
};

// ==================== ElaStatusBar ====================
class ELA_EXPORT ElaStatusBar : public QStatusBar
{
    Q_OBJECT
public:
    explicit ElaStatusBar(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaSuggestBox ====================
class ELA_EXPORT ElaSuggestBox : public QWidget
{
    Q_OBJECT
public:
    explicit ElaSuggestBox(QWidget* parent = nullptr);
    
    void addSuggestion(const QString& text, const QVariant& data = QVariant());
    void addSuggestion(ElaIconType::IconName icon, const QString& text, const QVariant& data = QVariant());
    void removeSuggestion(const QString& text);
    void clearSuggestions();
    
    void setPlaceholderText(const QString& text);
    QString text() const;
    void setText(const QString& text);
    
    QLineEdit* lineEdit() const { return m_lineEdit; }
    
signals:
    void suggestionClicked(const QString& text, const QVariant& data);
    void textChanged(const QString& text);
    void returnPressed();
    
protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    
private slots:
    void onTextChanged(const QString& text);
    void onSuggestionClicked(QListWidgetItem* item);
    
private:
    void showSuggestions();
    void hideSuggestions();
    void updateSuggestions(const QString& text);
    
    QLineEdit* m_lineEdit;
    QListWidget* m_suggestionList;
    QList<QPair<QString, QVariant>> m_suggestions;
    QList<ElaIconType::IconName> m_suggestionIcons;
};

// ==================== ElaBreadcrumbBar ====================
class ELA_EXPORT ElaBreadcrumbBar : public QWidget
{
    Q_OBJECT
public:
    explicit ElaBreadcrumbBar(QWidget* parent = nullptr);
    
    void appendBreadcrumb(const QString& text);
    void removeBreadcrumb(const QString& text);
    void clearBreadcrumbs();
    void setBreadcrumbList(const QStringList& breadcrumbs);
    QStringList getBreadcrumbList() const { return m_breadcrumbs; }
    
signals:
    void breadcrumbClicked(const QString& text, int index);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    QStringList m_breadcrumbs;
    int m_hoveredIndex;
    QList<QRect> m_breadcrumbRects;
    void updateLayout();
};

// ==================== ElaToolBar ====================
class ELA_EXPORT ElaToolBar : public QToolBar
{
    Q_OBJECT
public:
    explicit ElaToolBar(QWidget* parent = nullptr);
    explicit ElaToolBar(const QString& title, QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

#endif // ELAWIDGETSPLUS_H
