#ifndef ELAMISC_H
#define ELAMISC_H

#include <QWidget>
#include <QDialog>
#include <QDockWidget>
#include <QMenuBar>
#include <QLCDNumber>
#include <QApplication>
#include <QColorDialog>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QSlider>
#include <QGridLayout>
#include <QTimer>
#include <QDate>
#include <QKeySequence>
#include <QKeyEvent>
#include <QVariantMap>
#include "ElaDef.h"
#include "ElaTheme.h"
#include "ElaMessageBar.h"

// ==================== ElaDialog ====================
class ELA_EXPORT ElaDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ElaDialog(QWidget* parent = nullptr);
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaDockWidget ====================
class ELA_EXPORT ElaDockWidget : public QDockWidget
{
    Q_OBJECT
public:
    explicit ElaDockWidget(QWidget* parent = nullptr);
    explicit ElaDockWidget(const QString& title, QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaMenuBar ====================
class ELA_EXPORT ElaMenuBar : public QMenuBar
{
    Q_OBJECT
public:
    explicit ElaMenuBar(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaLCDNumber ====================
class ELA_EXPORT ElaLCDNumber : public QLCDNumber
{
    Q_OBJECT
public:
    explicit ElaLCDNumber(QWidget* parent = nullptr);
    explicit ElaLCDNumber(int numDigits, QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaToolTip ====================
class ELA_EXPORT ElaToolTip : public QWidget
{
    Q_OBJECT
public:
    explicit ElaToolTip(QWidget* parent = nullptr);
    
    void setToolTipText(const QString& text) { m_text = text; adjustSize(); }
    QString getToolTipText() const { return m_text; }
    
    static void showToolTip(const QPoint& pos, const QString& text, QWidget* parent = nullptr);
    static void hideToolTip();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    QString m_text;
    static ElaToolTip* s_toolTip;
};

// ==================== ElaColorDialog ====================
class ELA_EXPORT ElaColorDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ElaColorDialog(QWidget* parent = nullptr);
    explicit ElaColorDialog(const QColor& initial, QWidget* parent = nullptr);
    
    QColor currentColor() const { return m_currentColor; }
    void setCurrentColor(const QColor& color);
    
    static QColor getColor(const QColor& initial = Qt::white, QWidget* parent = nullptr, const QString& title = QString());
    
signals:
    void currentColorChanged(const QColor& color);
    void colorSelected(const QColor& color);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    void setupUI();
    void updateColor();
    
    QColor m_currentColor;
    QWidget* m_colorPreview;
    QSlider* m_hueSlider;
    QSlider* m_satSlider;
    QSlider* m_valSlider;
    QLineEdit* m_hexEdit;
    QLineEdit* m_rEdit;
    QLineEdit* m_gEdit;
    QLineEdit* m_bEdit;
};

// ==================== ElaCalendar ====================
class ELA_EXPORT ElaCalendar : public QWidget
{
    Q_OBJECT
public:
    explicit ElaCalendar(QWidget* parent = nullptr);
    
    QDate selectedDate() const { return m_selectedDate; }
    void setSelectedDate(const QDate& date);
    
    void setMinimumDate(const QDate& date) { m_minDate = date; update(); }
    QDate minimumDate() const { return m_minDate; }
    
    void setMaximumDate(const QDate& date) { m_maxDate = date; update(); }
    QDate maximumDate() const { return m_maxDate; }
    
signals:
    void selectedDateChanged(const QDate& date);
    void dateClicked(const QDate& date);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private slots:
    void prevMonth();
    void nextMonth();
    
private:
    void updateLayout();
    QDate dateAt(const QPoint& pos) const;
    
    QDate m_selectedDate;
    QDate m_viewDate;
    QDate m_minDate;
    QDate m_maxDate;
    QDate m_hoveredDate;
    QList<QRect> m_dayRects;
    QPushButton* m_prevBtn;
    QPushButton* m_nextBtn;
    QLabel* m_monthLabel;
};

// ==================== ElaDrawerArea ====================
class ELA_EXPORT ElaDrawerArea : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(int drawerHeight READ drawerHeight WRITE setDrawerHeight)
public:
    explicit ElaDrawerArea(QWidget* parent = nullptr);
    
    void setDrawerTitle(const QString& title) { m_title = title; update(); }
    QString getDrawerTitle() const { return m_title; }
    
    void setIsExpanded(bool expanded);
    bool getIsExpanded() const { return m_isExpanded; }
    
    void setDrawerWidget(QWidget* widget);
    QWidget* getDrawerWidget() const { return m_drawerWidget; }
    
    int drawerHeight() const { return m_drawerHeight; }
    void setDrawerHeight(int h) { m_drawerHeight = h; updateGeometry(); }
    
signals:
    void expandedChanged(bool expanded);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    QSize sizeHint() const override;
    
private:
    QString m_title;
    bool m_isExpanded;
    int m_drawerHeight;
    int m_headerHeight;
    QWidget* m_drawerWidget;
    QPropertyAnimation* m_expandAnimation;
};

// ==================== ElaEventBus ====================
class ELA_EXPORT ElaEventBus : public QObject
{
    Q_OBJECT
public:
    static ElaEventBus* getInstance();
    
    void post(const QString& eventName, const QVariantMap& data = QVariantMap());
    
signals:
    void eventPosted(const QString& eventName, const QVariantMap& data);
    
private:
    explicit ElaEventBus(QObject* parent = nullptr);
    static ElaEventBus* s_instance;
};

#define eEventBus ElaEventBus::getInstance()

// ==================== ElaApplication ====================
class ELA_EXPORT ElaApplication : public QObject
{
    Q_OBJECT
public:
    static ElaApplication* getInstance();
    
    void init();
    
    void setIsEnableMica(bool enable) { m_isEnableMica = enable; }
    bool getIsEnableMica() const { return m_isEnableMica; }
    
    bool containsCursorToItem(QWidget* widget);
    
private:
    explicit ElaApplication(QObject* parent = nullptr);
    static ElaApplication* s_instance;
    bool m_isEnableMica;
};

#define eApp ElaApplication::getInstance()

// ==================== ElaMessageButton ====================
class ELA_EXPORT ElaMessageButton : public QPushButton
{
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
public:
    explicit ElaMessageButton(QWidget* parent = nullptr);
    explicit ElaMessageButton(const QString& text, QWidget* parent = nullptr);
    
    void setBarType(ElaMessageBarType::PositionPolicy type) { m_barType = type; }
    ElaMessageBarType::PositionPolicy getBarType() const { return m_barType; }
    
    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal p) { m_hoverProgress = p; update(); }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    ElaMessageBarType::PositionPolicy m_barType;
    qreal m_hoverProgress;
    QPropertyAnimation* m_hoverAnimation;
};

// ==================== ElaMultiSelectComboBox ====================
class ELA_EXPORT ElaMultiSelectComboBox : public QWidget
{
    Q_OBJECT
public:
    explicit ElaMultiSelectComboBox(QWidget* parent = nullptr);
    
    void addItem(const QString& text);
    void addItems(const QStringList& texts);
    void removeItem(int index);
    void clear();
    
    QStringList getSelectedItems() const;
    void setSelectedItems(const QStringList& items);
    
    void setCurrentSelection(const QList<int>& indices);
    QList<int> getCurrentSelection() const { return m_selectedIndices; }
    
    void setPlaceholderText(const QString& text) { m_placeholder = text; update(); }
    QString getPlaceholderText() const { return m_placeholder; }
    
signals:
    void selectionChanged(const QStringList& selectedItems);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    
private slots:
    void onPopupItemClicked(int index);
    
private:
    void showPopup();
    void hidePopup();
    
    QStringList m_items;
    QList<int> m_selectedIndices;
    QString m_placeholder;
    QWidget* m_popup;
    bool m_isPopupVisible;
};

// ==================== ElaKeyBinder ====================
class ELA_EXPORT ElaKeyBinder : public QWidget
{
    Q_OBJECT
public:
    explicit ElaKeyBinder(QWidget* parent = nullptr);
    
    void setKeySequence(const QKeySequence& sequence);
    QKeySequence getKeySequence() const { return m_keySequence; }
    
    void clear() { m_keySequence = QKeySequence(); update(); }
    
signals:
    void keySequenceChanged(const QKeySequence& sequence);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    
private:
    QKeySequence m_keySequence;
    bool m_isRecording;
};

// ==================== ElaWidget ====================
class ELA_EXPORT ElaWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ElaWidget(QWidget* parent = nullptr);
    
    void setIsFixedSize(bool isFixed);
    bool getIsFixedSize() const { return m_isFixedSize; }
    
    void setWindowButtonFlags(ElaAppBarType::ButtonFlags flags);
    ElaAppBarType::ButtonFlags getWindowButtonFlags() const { return m_buttonFlags; }
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    bool m_isFixedSize;
    ElaAppBarType::ButtonFlags m_buttonFlags;
};

// ==================== ElaLog ====================
class ELA_EXPORT ElaLog : public QObject
{
    Q_OBJECT
public:
    static ElaLog* getInstance();
    
    void initMessageLog(bool isEnable);
    
    static void messageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg);
    
private:
    explicit ElaLog(QObject* parent = nullptr);
    static ElaLog* s_instance;
    static bool s_isEnable;
};

#define eLog ElaLog::getInstance()

// ==================== ElaNavigationRouter ====================
class ELA_EXPORT ElaNavigationRouter : public QObject
{
    Q_OBJECT
public:
    static ElaNavigationRouter* getInstance();
    
    void addRoute(const QString& routeName, const QString& routeKey);
    void removeRoute(const QString& routeName);
    
    void navigate(const QString& routeName);
    void navigateByKey(const QString& routeKey);
    
    bool canGoBack() const { return m_historyIndex > 0; }
    bool canGoForward() const { return m_historyIndex < m_history.size() - 1; }
    
    void goBack();
    void goForward();
    
signals:
    void navigationRequested(const QString& routeKey);
    
private:
    explicit ElaNavigationRouter(QObject* parent = nullptr);
    static ElaNavigationRouter* s_instance;
    
    QMap<QString, QString> m_routes;
    QStringList m_history;
    int m_historyIndex;
};

#define eRouter ElaNavigationRouter::getInstance()

#endif // ELAMISC_H
