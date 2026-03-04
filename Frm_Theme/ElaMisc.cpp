#include "ElaMisc.h"
#include "ElaIcon.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QCursor>
#include <QScreen>

// ==================== ElaDialog ====================
ElaDialog::ElaDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
}

void ElaDialog::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 阴影
    for (int i = 0; i < 10; i++) {
        painter.setBrush(QColor(0, 0, 0, 5 - i / 2));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(rect().adjusted(i, i, -i, -i), 8 + i, 8 + i);
    }
    
    // 背景
    painter.setBrush(eTheme->surfaceColor());
    painter.drawRoundedRect(rect().adjusted(10, 10, -10, -10), 8, 8);
}

// ==================== ElaDockWidget ====================
ElaDockWidget::ElaDockWidget(QWidget* parent)
    : QDockWidget(parent)
{
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaDockWidget::updateStyle);
    updateStyle();
}

ElaDockWidget::ElaDockWidget(const QString& title, QWidget* parent)
    : QDockWidget(title, parent)
{
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaDockWidget::updateStyle);
    updateStyle();
}

void ElaDockWidget::updateStyle()
{
    QString bg = eTheme->surfaceColor().name();
    QString border = eTheme->borderColor().name();
    QString text = eTheme->textColor().name();
    
    setStyleSheet(QString(
        "QDockWidget { background: %1; border: 1px solid %2; }"
        "QDockWidget::title { background: %1; color: %3; padding: 8px; }"
    ).arg(bg, border, text));
}

void ElaDockWidget::paintEvent(QPaintEvent* event)
{
    QDockWidget::paintEvent(event);
}

// ==================== ElaMenuBar ====================
ElaMenuBar::ElaMenuBar(QWidget* parent)
    : QMenuBar(parent)
{
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaMenuBar::updateStyle);
    updateStyle();
}

void ElaMenuBar::updateStyle()
{
    QString bg = eTheme->backgroundColor().name();
    QString text = eTheme->textColor().name();
    QString hover = eTheme->hoverColor().name();
    QString selection = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QMenuBar { background: %1; color: %2; border: none; }"
        "QMenuBar::item { padding: 6px 12px; background: transparent; }"
        "QMenuBar::item:hover { background: %3; }"
        "QMenuBar::item:selected { background: %4; color: white; }"
    ).arg(bg, text, hover, selection));
}

void ElaMenuBar::paintEvent(QPaintEvent* event)
{
    QMenuBar::paintEvent(event);
}

// ==================== ElaLCDNumber ====================
ElaLCDNumber::ElaLCDNumber(QWidget* parent)
    : QLCDNumber(parent)
{
    setSegmentStyle(QLCDNumber::Flat);
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaLCDNumber::updateStyle);
    updateStyle();
}

ElaLCDNumber::ElaLCDNumber(int numDigits, QWidget* parent)
    : QLCDNumber(numDigits, parent)
{
    setSegmentStyle(QLCDNumber::Flat);
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaLCDNumber::updateStyle);
    updateStyle();
}

void ElaLCDNumber::updateStyle()
{
    QString bg = eTheme->surfaceColor().name();
    QString fg = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QLCDNumber { background: %1; color: %2; border: none; border-radius: 4px; }"
    ).arg(bg, fg));
}

void ElaLCDNumber::paintEvent(QPaintEvent* event)
{
    QLCDNumber::paintEvent(event);
}

// ==================== ElaToolTip ====================
ElaToolTip* ElaToolTip::s_toolTip = nullptr;

ElaToolTip::ElaToolTip(QWidget* parent)
    : QWidget(parent, Qt::ToolTip | Qt::FramelessWindowHint)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_ShowWithoutActivating);
}

void ElaToolTip::showToolTip(const QPoint& pos, const QString& text, QWidget* parent)
{
    if (!s_toolTip) {
        s_toolTip = new ElaToolTip();
    }
    s_toolTip->setToolTipText(text);
    s_toolTip->move(pos);
    s_toolTip->show();
}

void ElaToolTip::hideToolTip()
{
    if (s_toolTip) {
        s_toolTip->hide();
    }
}

void ElaToolTip::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    // 背景
    painter.setBrush(eTheme->surfaceColor());
    painter.setPen(QPen(eTheme->borderColor(), 1));
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 4, 4);
    
    // 文字
    painter.setPen(eTheme->textColor());
    painter.drawText(rect().adjusted(8, 4, -8, -4), Qt::AlignCenter, m_text);
}

// ==================== ElaColorDialog ====================
ElaColorDialog::ElaColorDialog(QWidget* parent)
    : QDialog(parent)
    , m_currentColor(Qt::white)
{
    setWindowTitle(tr("Select Color"));
    setFixedSize(400, 300);
    setupUI();
}

ElaColorDialog::ElaColorDialog(const QColor& initial, QWidget* parent)
    : QDialog(parent)
    , m_currentColor(initial)
{
    setWindowTitle(tr("Select Color"));
    setFixedSize(400, 300);
    setupUI();
}

void ElaColorDialog::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // 颜色预览
    m_colorPreview = new QWidget(this);
    m_colorPreview->setFixedHeight(60);
    m_colorPreview->setStyleSheet(QString("background: %1; border-radius: 4px;").arg(m_currentColor.name()));
    
    // HSV滑块
    QGridLayout* sliderLayout = new QGridLayout();
    
    m_hueSlider = new QSlider(Qt::Horizontal, this);
    m_hueSlider->setRange(0, 359);
    m_satSlider = new QSlider(Qt::Horizontal, this);
    m_satSlider->setRange(0, 255);
    m_valSlider = new QSlider(Qt::Horizontal, this);
    m_valSlider->setRange(0, 255);
    
    sliderLayout->addWidget(new QLabel("H:"), 0, 0);
    sliderLayout->addWidget(m_hueSlider, 0, 1);
    sliderLayout->addWidget(new QLabel("S:"), 1, 0);
    sliderLayout->addWidget(m_satSlider, 1, 1);
    sliderLayout->addWidget(new QLabel("V:"), 2, 0);
    sliderLayout->addWidget(m_valSlider, 2, 1);
    
    // RGB和Hex输入
    QHBoxLayout* inputLayout = new QHBoxLayout();
    m_hexEdit = new QLineEdit(this);
    m_hexEdit->setPlaceholderText("#RRGGBB");
    m_rEdit = new QLineEdit(this);
    m_rEdit->setFixedWidth(50);
    m_gEdit = new QLineEdit(this);
    m_gEdit->setFixedWidth(50);
    m_bEdit = new QLineEdit(this);
    m_bEdit->setFixedWidth(50);
    
    inputLayout->addWidget(new QLabel("Hex:"));
    inputLayout->addWidget(m_hexEdit);
    inputLayout->addWidget(new QLabel("R:"));
    inputLayout->addWidget(m_rEdit);
    inputLayout->addWidget(new QLabel("G:"));
    inputLayout->addWidget(m_gEdit);
    inputLayout->addWidget(new QLabel("B:"));
    inputLayout->addWidget(m_bEdit);
    
    // 按钮
    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* okBtn = new QPushButton(tr("OK"), this);
    QPushButton* cancelBtn = new QPushButton(tr("Cancel"), this);
    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnLayout->addStretch();
    btnLayout->addWidget(cancelBtn);
    btnLayout->addWidget(okBtn);
    
    mainLayout->addWidget(m_colorPreview);
    mainLayout->addLayout(sliderLayout);
    mainLayout->addLayout(inputLayout);
    mainLayout->addLayout(btnLayout);
    
    // 连接信号
    connect(m_hueSlider, &QSlider::valueChanged, this, &ElaColorDialog::updateColor);
    connect(m_satSlider, &QSlider::valueChanged, this, &ElaColorDialog::updateColor);
    connect(m_valSlider, &QSlider::valueChanged, this, &ElaColorDialog::updateColor);
    
    setCurrentColor(m_currentColor);
}

void ElaColorDialog::setCurrentColor(const QColor& color)
{
    m_currentColor = color;
    
    m_hueSlider->blockSignals(true);
    m_satSlider->blockSignals(true);
    m_valSlider->blockSignals(true);
    
    m_hueSlider->setValue(color.hue());
    m_satSlider->setValue(color.saturation());
    m_valSlider->setValue(color.value());
    
    m_hueSlider->blockSignals(false);
    m_satSlider->blockSignals(false);
    m_valSlider->blockSignals(false);
    
    m_hexEdit->setText(color.name());
    m_rEdit->setText(QString::number(color.red()));
    m_gEdit->setText(QString::number(color.green()));
    m_bEdit->setText(QString::number(color.blue()));
    
    m_colorPreview->setStyleSheet(QString("background: %1; border-radius: 4px;").arg(color.name()));
    
    emit currentColorChanged(color);
}

void ElaColorDialog::updateColor()
{
    QColor color = QColor::fromHsv(m_hueSlider->value(), m_satSlider->value(), m_valSlider->value());
    m_currentColor = color;
    
    m_hexEdit->setText(color.name());
    m_rEdit->setText(QString::number(color.red()));
    m_gEdit->setText(QString::number(color.green()));
    m_bEdit->setText(QString::number(color.blue()));
    
    m_colorPreview->setStyleSheet(QString("background: %1; border-radius: 4px;").arg(color.name()));
    
    emit currentColorChanged(color);
}

QColor ElaColorDialog::getColor(const QColor& initial, QWidget* parent, const QString& title)
{
    ElaColorDialog dialog(initial, parent);
    if (!title.isEmpty()) dialog.setWindowTitle(title);
    
    if (dialog.exec() == QDialog::Accepted) {
        return dialog.currentColor();
    }
    return QColor();
}

void ElaColorDialog::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.fillRect(rect(), eTheme->backgroundColor());
    QDialog::paintEvent(event);
}

// ==================== ElaCalendar ====================
ElaCalendar::ElaCalendar(QWidget* parent)
    : QWidget(parent)
    , m_selectedDate(QDate::currentDate())
    , m_viewDate(QDate::currentDate())
{
    setFixedSize(280, 300);
    
    m_prevBtn = new QPushButton("<", this);
    m_prevBtn->setGeometry(10, 10, 30, 30);
    connect(m_prevBtn, &QPushButton::clicked, this, &ElaCalendar::prevMonth);
    
    m_nextBtn = new QPushButton(">", this);
    m_nextBtn->setGeometry(240, 10, 30, 30);
    connect(m_nextBtn, &QPushButton::clicked, this, &ElaCalendar::nextMonth);
    
    m_monthLabel = new QLabel(this);
    m_monthLabel->setGeometry(40, 10, 200, 30);
    m_monthLabel->setAlignment(Qt::AlignCenter);
    
    setMouseTracking(true);
    updateLayout();
}

void ElaCalendar::setSelectedDate(const QDate& date)
{
    if (date != m_selectedDate) {
        m_selectedDate = date;
        m_viewDate = date;
        updateLayout();
        emit selectedDateChanged(date);
        update();
    }
}

void ElaCalendar::prevMonth()
{
    m_viewDate = m_viewDate.addMonths(-1);
    updateLayout();
    update();
}

void ElaCalendar::nextMonth()
{
    m_viewDate = m_viewDate.addMonths(1);
    updateLayout();
    update();
}

void ElaCalendar::updateLayout()
{
    m_monthLabel->setText(m_viewDate.toString("yyyy年MM月"));
    
    m_dayRects.clear();
    QDate firstDay(m_viewDate.year(), m_viewDate.month(), 1);
    int startCol = firstDay.dayOfWeek() % 7;
    int daysInMonth = m_viewDate.daysInMonth();
    
    int cellW = 36;
    int cellH = 30;
    int startX = 10;
    int startY = 80;
    
    for (int day = 1; day <= daysInMonth; day++) {
        int col = (startCol + day - 1) % 7;
        int row = (startCol + day - 1) / 7;
        m_dayRects.append(QRect(startX + col * cellW, startY + row * cellH, cellW, cellH));
    }
}

QDate ElaCalendar::dateAt(const QPoint& pos) const
{
    for (int i = 0; i < m_dayRects.size(); i++) {
        if (m_dayRects[i].contains(pos)) {
            return QDate(m_viewDate.year(), m_viewDate.month(), i + 1);
        }
    }
    return QDate();
}

void ElaCalendar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    // 背景
    painter.fillRect(rect(), eTheme->backgroundColor());
    
    // 星期标题
    QStringList weekDays = {"日", "一", "二", "三", "四", "五", "六"};
    painter.setPen(eTheme->textSecondaryColor());
    for (int i = 0; i < 7; i++) {
        painter.drawText(QRect(10 + i * 36, 50, 36, 25), Qt::AlignCenter, weekDays[i]);
    }
    
    // 日期
    QDate today = QDate::currentDate();
    for (int i = 0; i < m_dayRects.size(); i++) {
        QDate date(m_viewDate.year(), m_viewDate.month(), i + 1);
        QRect rect = m_dayRects[i];
        
        if (date == m_selectedDate) {
            painter.setBrush(eTheme->primaryColor());
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(rect.adjusted(4, 2, -4, -2), 4, 4);
            painter.setPen(Qt::white);
        } else if (date == m_hoveredDate) {
            painter.setBrush(eTheme->hoverColor());
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(rect.adjusted(4, 2, -4, -2), 4, 4);
            painter.setPen(eTheme->textColor());
        } else if (date == today) {
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(eTheme->primaryColor(), 1));
            painter.drawRoundedRect(rect.adjusted(4, 2, -4, -2), 4, 4);
            painter.setPen(eTheme->primaryColor());
        } else {
            painter.setPen(eTheme->textColor());
        }
        
        painter.drawText(rect, Qt::AlignCenter, QString::number(i + 1));
    }
}

void ElaCalendar::mousePressEvent(QMouseEvent* event)
{
    QDate date = dateAt(event->pos());
    if (date.isValid()) {
        setSelectedDate(date);
        emit dateClicked(date);
    }
    QWidget::mousePressEvent(event);
}

void ElaCalendar::mouseMoveEvent(QMouseEvent* event)
{
    QDate newHover = dateAt(event->pos());
    if (newHover != m_hoveredDate) {
        m_hoveredDate = newHover;
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void ElaCalendar::leaveEvent(QEvent* event)
{
    m_hoveredDate = QDate();
    update();
    QWidget::leaveEvent(event);
}

// ==================== ElaDrawerArea ====================
ElaDrawerArea::ElaDrawerArea(QWidget* parent)
    : QWidget(parent)
    , m_isExpanded(false)
    , m_drawerHeight(0)
    , m_headerHeight(40)
    , m_drawerWidget(nullptr)
{
    m_expandAnimation = new QPropertyAnimation(this, "drawerHeight", this);
    m_expandAnimation->setDuration(200);
}

void ElaDrawerArea::setIsExpanded(bool expanded)
{
    if (expanded != m_isExpanded) {
        m_isExpanded = expanded;
        
        int targetHeight = expanded ? (m_drawerWidget ? m_drawerWidget->sizeHint().height() : 100) : 0;
        m_expandAnimation->stop();
        m_expandAnimation->setStartValue(m_drawerHeight);
        m_expandAnimation->setEndValue(targetHeight);
        m_expandAnimation->start();
        
        emit expandedChanged(expanded);
    }
}

void ElaDrawerArea::setDrawerWidget(QWidget* widget)
{
    m_drawerWidget = widget;
    if (widget) {
        widget->setParent(this);
    }
}

QSize ElaDrawerArea::sizeHint() const
{
    return QSize(200, m_headerHeight + m_drawerHeight);
}

void ElaDrawerArea::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    // 头部背景
    painter.setBrush(eTheme->surfaceColor());
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(0, 0, width(), m_headerHeight, 6, 6);
    
    // 展开/折叠图标
    painter.setPen(eTheme->textColor());
    painter.setFont(ElaIcon::getIconFont(12));
    QString icon = m_isExpanded ? QChar(ElaIconType::ChevronUp) : QChar(ElaIconType::ChevronDown);
    painter.drawText(QRect(width() - 35, 0, 30, m_headerHeight), Qt::AlignCenter, icon);
    
    // 标题
    painter.setFont(font());
    painter.drawText(QRect(15, 0, width() - 50, m_headerHeight), Qt::AlignVCenter | Qt::AlignLeft, m_title);
    
    // 内容区域
    if (m_drawerHeight > 0 && m_drawerWidget) {
        m_drawerWidget->setGeometry(0, m_headerHeight, width(), m_drawerHeight);
        m_drawerWidget->setVisible(true);
    } else if (m_drawerWidget) {
        m_drawerWidget->setVisible(false);
    }
}

void ElaDrawerArea::mousePressEvent(QMouseEvent* event)
{
    if (event->pos().y() < m_headerHeight) {
        setIsExpanded(!m_isExpanded);
    }
    QWidget::mousePressEvent(event);
}

// ==================== ElaEventBus ====================
ElaEventBus* ElaEventBus::s_instance = nullptr;

ElaEventBus* ElaEventBus::getInstance()
{
    if (!s_instance) {
        s_instance = new ElaEventBus();
    }
    return s_instance;
}

ElaEventBus::ElaEventBus(QObject* parent) : QObject(parent) {}

void ElaEventBus::post(const QString& eventName, const QVariantMap& data)
{
    emit eventPosted(eventName, data);
}

// ==================== ElaApplication ====================
ElaApplication* ElaApplication::s_instance = nullptr;

ElaApplication* ElaApplication::getInstance()
{
    if (!s_instance) {
        s_instance = new ElaApplication();
    }
    return s_instance;
}

ElaApplication::ElaApplication(QObject* parent)
    : QObject(parent)
    , m_isEnableMica(false)
{
}

void ElaApplication::init()
{
    // 初始化应用程序
}

bool ElaApplication::containsCursorToItem(QWidget* widget)
{
    if (!widget) return false;
    QPoint cursorPos = QCursor::pos();
    QRect globalRect = QRect(widget->mapToGlobal(QPoint(0, 0)), widget->size());
    return globalRect.contains(cursorPos);
}

// ==================== ElaMessageButton ====================
ElaMessageButton::ElaMessageButton(QWidget* parent)
    : QPushButton(parent)
    , m_barType(ElaMessageBarType::Top)
    , m_hoverProgress(0)
{
    m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnimation->setDuration(150);
}

ElaMessageButton::ElaMessageButton(const QString& text, QWidget* parent)
    : ElaMessageButton(parent)
{
    setText(text);
}

void ElaMessageButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    QColor bgColor = eTheme->primaryColor();
    bgColor = bgColor.lighter(100 + m_hoverProgress * 20);
    
    painter.setBrush(bgColor);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), 4, 4);
    
    painter.setPen(Qt::white);
    painter.drawText(rect(), Qt::AlignCenter, text());
}

void ElaMessageButton::enterEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(1.0);
    m_hoverAnimation->start();
    QPushButton::enterEvent(event);
}

void ElaMessageButton::leaveEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(0.0);
    m_hoverAnimation->start();
    QPushButton::leaveEvent(event);
}

// ==================== ElaMultiSelectComboBox ====================
ElaMultiSelectComboBox::ElaMultiSelectComboBox(QWidget* parent)
    : QWidget(parent)
    , m_isPopupVisible(false)
    , m_popup(nullptr)
{
    setFixedHeight(32);
    m_placeholder = tr("Select items...");
}

void ElaMultiSelectComboBox::addItem(const QString& text)
{
    m_items.append(text);
}

void ElaMultiSelectComboBox::addItems(const QStringList& texts)
{
    m_items.append(texts);
}

void ElaMultiSelectComboBox::removeItem(int index)
{
    if (index >= 0 && index < m_items.size()) {
        m_items.removeAt(index);
        m_selectedIndices.removeAll(index);
    }
}

void ElaMultiSelectComboBox::clear()
{
    m_items.clear();
    m_selectedIndices.clear();
    update();
}

QStringList ElaMultiSelectComboBox::getSelectedItems() const
{
    QStringList result;
    for (int index : m_selectedIndices) {
        if (index < m_items.size()) {
            result.append(m_items[index]);
        }
    }
    return result;
}

void ElaMultiSelectComboBox::setSelectedItems(const QStringList& items)
{
    m_selectedIndices.clear();
    for (const QString& item : items) {
        int index = m_items.indexOf(item);
        if (index >= 0) {
            m_selectedIndices.append(index);
        }
    }
    update();
}

void ElaMultiSelectComboBox::setCurrentSelection(const QList<int>& indices)
{
    m_selectedIndices = indices;
    update();
    emit selectionChanged(getSelectedItems());
}

void ElaMultiSelectComboBox::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    // 背景
    painter.setBrush(eTheme->surfaceColor());
    painter.setPen(QPen(eTheme->borderColor(), 1));
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 4, 4);
    
    // 文字
    QString text = m_selectedIndices.isEmpty() ? m_placeholder : getSelectedItems().join(", ");
    painter.setPen(m_selectedIndices.isEmpty() ? eTheme->textSecondaryColor() : eTheme->textColor());
    painter.drawText(rect().adjusted(10, 0, -30, 0), Qt::AlignVCenter | Qt::AlignLeft, 
                     fontMetrics().elidedText(text, Qt::ElideRight, width() - 40));
    
    // 下拉箭头
    painter.setFont(ElaIcon::getIconFont(12));
    painter.drawText(QRect(width() - 25, 0, 20, height()), Qt::AlignCenter, QChar(ElaIconType::ChevronDown));
}

void ElaMultiSelectComboBox::mousePressEvent(QMouseEvent* event)
{
    if (m_isPopupVisible) {
        hidePopup();
    } else {
        showPopup();
    }
    QWidget::mousePressEvent(event);
}

void ElaMultiSelectComboBox::showPopup()
{
    if (!m_popup) {
        m_popup = new QWidget(this, Qt::Popup);
        m_popup->setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
        m_popup->setAttribute(Qt::WA_TranslucentBackground);
    }
    
    QVBoxLayout* layout = new QVBoxLayout(m_popup);
    layout->setContentsMargins(5, 5, 5, 5);
    layout->setSpacing(2);
    
    // 清除旧的子部件
    QLayoutItem* item;
    while ((item = layout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    for (int i = 0; i < m_items.size(); i++) {
        QCheckBox* cb = new QCheckBox(m_items[i], m_popup);
        cb->setChecked(m_selectedIndices.contains(i));
        cb->setProperty("index", i);
        connect(cb, &QCheckBox::toggled, [this, i](bool checked) {
            onPopupItemClicked(i);
        });
        layout->addWidget(cb);
    }
    
    m_popup->setFixedWidth(width());
    m_popup->adjustSize();
    
    QPoint pos = mapToGlobal(QPoint(0, height()));
    m_popup->move(pos);
    m_popup->show();
    m_isPopupVisible = true;
}

void ElaMultiSelectComboBox::hidePopup()
{
    if (m_popup) {
        m_popup->hide();
    }
    m_isPopupVisible = false;
}

void ElaMultiSelectComboBox::onPopupItemClicked(int index)
{
    if (m_selectedIndices.contains(index)) {
        m_selectedIndices.removeAll(index);
    } else {
        m_selectedIndices.append(index);
    }
    update();
    emit selectionChanged(getSelectedItems());
}

// ==================== ElaKeyBinder ====================
ElaKeyBinder::ElaKeyBinder(QWidget* parent)
    : QWidget(parent)
    , m_isRecording(false)
{
    setFixedSize(150, 32);
    setFocusPolicy(Qt::StrongFocus);
}

void ElaKeyBinder::setKeySequence(const QKeySequence& sequence)
{
    if (sequence != m_keySequence) {
        m_keySequence = sequence;
        emit keySequenceChanged(sequence);
        update();
    }
}

void ElaKeyBinder::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    // 背景
    QColor bgColor = m_isRecording ? eTheme->primaryColor().lighter(150) : eTheme->surfaceColor();
    painter.setBrush(bgColor);
    painter.setPen(QPen(m_isRecording ? eTheme->primaryColor() : eTheme->borderColor(), 1));
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 4, 4);
    
    // 文字
    QString text = m_isRecording ? tr("Press key...") : 
                   (m_keySequence.isEmpty() ? tr("Click to bind") : m_keySequence.toString());
    painter.setPen(m_isRecording ? eTheme->primaryColor() : eTheme->textColor());
    painter.drawText(rect(), Qt::AlignCenter, text);
}

void ElaKeyBinder::mousePressEvent(QMouseEvent* event)
{
    m_isRecording = true;
    setFocus();
    update();
    QWidget::mousePressEvent(event);
}

void ElaKeyBinder::keyPressEvent(QKeyEvent* event)
{
    if (m_isRecording) {
        int key = event->key();
        if (key == Qt::Key_Escape) {
            m_isRecording = false;
            update();
            return;
        }
        
        Qt::KeyboardModifiers modifiers = event->modifiers();
        QKeySequence sequence(key | modifiers);
        setKeySequence(sequence);
        m_isRecording = false;
        update();
    }
    QWidget::keyPressEvent(event);
}

void ElaKeyBinder::focusOutEvent(QFocusEvent* event)
{
    m_isRecording = false;
    update();
    QWidget::focusOutEvent(event);
}

// ==================== ElaWidget ====================
ElaWidget::ElaWidget(QWidget* parent)
    : QWidget(parent)
    , m_isFixedSize(false)
    , m_buttonFlags(ElaAppBarType::MinimizeButtonHint | ElaAppBarType::MaximizeButtonHint | ElaAppBarType::CloseButtonHint)
{
    setWindowFlags(Qt::Window);
}

void ElaWidget::setIsFixedSize(bool isFixed)
{
    m_isFixedSize = isFixed;
}

void ElaWidget::setWindowButtonFlags(ElaAppBarType::ButtonFlags flags)
{
    m_buttonFlags = flags;
}

void ElaWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), eTheme->backgroundColor());
}

// ==================== ElaLog ====================
ElaLog* ElaLog::s_instance = nullptr;
bool ElaLog::s_isEnable = false;

ElaLog* ElaLog::getInstance()
{
    if (!s_instance) {
        s_instance = new ElaLog();
    }
    return s_instance;
}

ElaLog::ElaLog(QObject* parent) : QObject(parent) {}

void ElaLog::initMessageLog(bool isEnable)
{
    s_isEnable = isEnable;
    if (isEnable) {
        qInstallMessageHandler(messageHandler);
    }
}

void ElaLog::messageHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg)
{
    if (!s_isEnable) return;
    
    QString logMsg;
    switch (type) {
    case QtDebugMsg: logMsg = QString("[DEBUG] %1").arg(msg); break;
    case QtInfoMsg: logMsg = QString("[INFO] %1").arg(msg); break;
    case QtWarningMsg: logMsg = QString("[WARN] %1").arg(msg); break;
    case QtCriticalMsg: logMsg = QString("[ERROR] %1").arg(msg); break;
    case QtFatalMsg: logMsg = QString("[FATAL] %1").arg(msg); break;
    }
    
    fprintf(stderr, "%s\n", logMsg.toLocal8Bit().constData());
}

// ==================== ElaNavigationRouter ====================
ElaNavigationRouter* ElaNavigationRouter::s_instance = nullptr;

ElaNavigationRouter* ElaNavigationRouter::getInstance()
{
    if (!s_instance) {
        s_instance = new ElaNavigationRouter();
    }
    return s_instance;
}

ElaNavigationRouter::ElaNavigationRouter(QObject* parent)
    : QObject(parent)
    , m_historyIndex(-1)
{
}

void ElaNavigationRouter::addRoute(const QString& routeName, const QString& routeKey)
{
    m_routes[routeName] = routeKey;
}

void ElaNavigationRouter::removeRoute(const QString& routeName)
{
    m_routes.remove(routeName);
}

void ElaNavigationRouter::navigate(const QString& routeName)
{
    if (m_routes.contains(routeName)) {
        navigateByKey(m_routes[routeName]);
    }
}

void ElaNavigationRouter::navigateByKey(const QString& routeKey)
{
    // 清除前进历史
    while (m_history.size() > m_historyIndex + 1) {
        m_history.removeLast();
    }
    
    m_history.append(routeKey);
    m_historyIndex = m_history.size() - 1;
    
    emit navigationRequested(routeKey);
}

void ElaNavigationRouter::goBack()
{
    if (canGoBack()) {
        m_historyIndex--;
        emit navigationRequested(m_history[m_historyIndex]);
    }
}

void ElaNavigationRouter::goForward()
{
    if (canGoForward()) {
        m_historyIndex++;
        emit navigationRequested(m_history[m_historyIndex]);
    }
}
