#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "ElaWidgets.h"
#include "ElaIcon.h"
#include <QStyleOptionButton>
#include <QStyleOptionComboBox>
#include <QStyleOptionSpinBox>
#include <QStyleOptionSlider>

// ==================== ElaComboBox ====================
ElaComboBox::ElaComboBox(QWidget* parent) : QComboBox(parent)
{
    setFixedHeight(36);
    setCursor(Qt::PointingHandCursor);
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaComboBox::updateStyle);
}

void ElaComboBox::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QComboBox {"
        "   border: 1.5px solid %1;"
        "   border-radius: 6px;"
        "   background: %2;"
        "   padding-left: 12px;"
        "   padding-right: 30px;"
        "   color: %3;"
        "}"
        "QComboBox:hover { border-color: %4; }"
        "QComboBox:focus { border: 2px solid %4; }"
        "QComboBox::drop-down { border: none; width: 28px; }"
        "QComboBox::down-arrow { width: 12px; height: 12px; }"
        "QComboBox QAbstractItemView {"
        "   border: 1px solid %1;"
        "   background: %2;"
        "   selection-background-color: %5;"
        "   color: %3;"
        "}"
    ).arg(isDark ? "#505050" : "#C0C0C0")
     .arg(isDark ? "#2D2D2D" : "#FFFFFF")
     .arg(isDark ? "#E0E0E0" : "#333333")
     .arg(primary)
     .arg(isDark ? "#3D3D3D" : "#E8E8E8"));
}

void ElaComboBox::paintEvent(QPaintEvent* event)
{
    QComboBox::paintEvent(event);
    
    // 手动绘制下拉箭头
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    bool isDark = eTheme->isDarkMode();
    QColor arrowColor = isDark ? QColor("#909090") : QColor("#666666");
    
    int arrowX = width() - 20;
    int arrowY = height() / 2;
    
    painter.setPen(arrowColor);
    painter.setBrush(arrowColor);
    
    QPolygon arrow;
    arrow << QPoint(arrowX - 5, arrowY - 2) 
          << QPoint(arrowX + 5, arrowY - 2) 
          << QPoint(arrowX, arrowY + 4);
    painter.drawPolygon(arrow);
}

// ==================== ElaCheckBox ====================
ElaCheckBox::ElaCheckBox(QWidget* parent) : QCheckBox(parent)
{
    setCursor(Qt::PointingHandCursor);
    setMinimumHeight(28);
}

ElaCheckBox::ElaCheckBox(const QString& text, QWidget* parent) : ElaCheckBox(parent)
{
    setText(text);
}

void ElaCheckBox::updateStyle()
{
    update();
}

void ElaCheckBox::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    bool isDark = eTheme->isDarkMode();
    bool isChecked = this->isChecked();
    
    // 复选框区域
    int boxSize = 20;
    QRect boxRect(2, (height() - boxSize) / 2, boxSize, boxSize);
    
    // 绘制复选框背景
    painter.setPen(Qt::NoPen);
    if (isChecked) {
        painter.setBrush(eTheme->primaryColor());
    } else {
        painter.setBrush(isDark ? QColor("#2D2D2D") : QColor("#FFFFFF"));
    }
    painter.drawRoundedRect(boxRect, 4, 4);
    
    // 边框
    if (!isChecked) {
        painter.setPen(QPen(isDark ? QColor("#606060") : QColor("#B0B0B0"), 1.5));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(boxRect.adjusted(1, 1, -1, -1), 3, 3);
    }
    
    // 对勾
    if (isChecked) {
        painter.setPen(QPen(Qt::white, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        int cx = boxRect.center().x();
        int cy = boxRect.center().y();
        QPainterPath checkPath;
        checkPath.moveTo(cx - 4, cy);
        checkPath.lineTo(cx - 1, cy + 3);
        checkPath.lineTo(cx + 5, cy - 3);
        painter.drawPath(checkPath);
    }
    
    // 文字
    painter.setPen(isDark ? QColor("#E0E0E0") : QColor("#333333"));
    QRect textRect(boxRect.right() + 8, 0, width() - boxRect.right() - 8, height());
    painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text());
}

// ==================== ElaSpinBox ====================
ElaSpinBox::ElaSpinBox(QWidget* parent) : QSpinBox(parent)
{
    setFixedHeight(36);
    setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    setCursor(Qt::PointingHandCursor);
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaSpinBox::updateStyle);
}

void ElaSpinBox::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QSpinBox {"
        "   border: 1.5px solid %1;"
        "   border-radius: 6px;"
        "   background: %2;"
        "   padding-left: 10px;"
        "   color: %3;"
        "}"
        "QSpinBox:hover { border-color: %4; }"
        "QSpinBox:focus { border: 2px solid %4; }"
        "QSpinBox::up-button, QSpinBox::down-button {"
        "   background: %5;"
        "   border: none;"
        "   width: 24px;"
        "}"
        "QSpinBox::up-button { subcontrol-position: top right; border-top-right-radius: 5px; }"
        "QSpinBox::down-button { subcontrol-position: bottom right; border-bottom-right-radius: 5px; }"
        "QSpinBox::up-arrow, QSpinBox::down-arrow { width: 10px; height: 10px; }"
    ).arg(isDark ? "#505050" : "#C0C0C0")
     .arg(isDark ? "#2D2D2D" : "#FFFFFF")
     .arg(isDark ? "#E0E0E0" : "#333333")
     .arg(primary)
     .arg(isDark ? "#353535" : "#F5F5F5"));
}

void ElaSpinBox::paintEvent(QPaintEvent* event)
{
    QSpinBox::paintEvent(event);
    
    // 手动绘制箭头
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    bool isDark = eTheme->isDarkMode();
    QColor arrowColor = isDark ? QColor("#B0B0B0") : QColor("#606060");
    
    int btnWidth = 24;
    int arrowX = width() - btnWidth / 2;
    int upY = height() / 4;
    int downY = height() * 3 / 4;
    
    painter.setPen(arrowColor);
    painter.setBrush(arrowColor);
    
    // 上箭头
    QPolygon upArrow;
    upArrow << QPoint(arrowX - 4, upY + 2) 
            << QPoint(arrowX + 4, upY + 2) 
            << QPoint(arrowX, upY - 3);
    painter.drawPolygon(upArrow);
    
    // 下箭头
    QPolygon downArrow;
    downArrow << QPoint(arrowX - 4, downY - 2) 
              << QPoint(arrowX + 4, downY - 2) 
              << QPoint(arrowX, downY + 3);
    painter.drawPolygon(downArrow);
}

// ==================== ElaSlider ====================
ElaSlider::ElaSlider(QWidget* parent) : QSlider(Qt::Horizontal, parent)
{
    setFixedHeight(24);
    setCursor(Qt::PointingHandCursor);
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaSlider::updateStyle);
}

ElaSlider::ElaSlider(Qt::Orientation orientation, QWidget* parent) : QSlider(orientation, parent)
{
    if (orientation == Qt::Horizontal) {
        setFixedHeight(24);
    } else {
        setFixedWidth(24);
    }
    setCursor(Qt::PointingHandCursor);
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaSlider::updateStyle);
}

void ElaSlider::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QSlider::groove:horizontal {"
        "   height: 6px;"
        "   background: %1;"
        "   border-radius: 3px;"
        "}"
        "QSlider::sub-page:horizontal {"
        "   background: %2;"
        "   border-radius: 3px;"
        "}"
        "QSlider::handle:horizontal {"
        "   width: 16px;"
        "   height: 16px;"
        "   margin: -5px 0;"
        "   background: %3;"
        "   border: 2px solid %2;"
        "   border-radius: 10px;"
        "}"
    ).arg(isDark ? "#404040" : "#D0D0D0")
     .arg(primary)
     .arg(isDark ? "#2D2D2D" : "#FFFFFF"));
}

void ElaSlider::paintEvent(QPaintEvent* event)
{
    QSlider::paintEvent(event);
}

// ==================== ElaPushButton ====================
ElaPushButton::ElaPushButton(QWidget* parent) : QPushButton(parent)
{
    setCursor(Qt::PointingHandCursor);
    m_bgColor = "#6366f1";
    m_hoverColor = "#4f46e5";
}

ElaPushButton::ElaPushButton(const QString& text, QWidget* parent) : ElaPushButton(parent)
{
    setText(text);
}

void ElaPushButton::setLightStyle(const QString& bgColor, const QString& hoverColor)
{
    m_bgColor = bgColor;
    m_hoverColor = hoverColor;
}

void ElaPushButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    QRect rect = this->rect();
    
    // 背景
    painter.setPen(Qt::NoPen);
    if (m_isHovered) {
        painter.setBrush(QColor(m_hoverColor));
    } else {
        painter.setBrush(QColor(m_bgColor));
    }
    painter.drawRoundedRect(rect, 8, 8);
    
    // 文字
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPointSize(10);
    painter.setFont(font);
    painter.drawText(rect, Qt::AlignCenter, text());
}

void ElaPushButton::enterEvent(QEvent* event)
{
    Q_UNUSED(event)
    m_isHovered = true;
    update();
}

void ElaPushButton::leaveEvent(QEvent* event)
{
    Q_UNUSED(event)
    m_isHovered = false;
    update();
}

// ==================== ElaLineEdit ====================
ElaLineEdit::ElaLineEdit(QWidget* parent) : QLineEdit(parent)
{
    setFixedHeight(32);
}

void ElaLineEdit::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    bool isDark = eTheme->isDarkMode();
    bool isHovered = underMouse();
    bool hasFocus = this->hasFocus();
    
    QRect rect = this->rect();
    
    // 背景
    painter.setPen(Qt::NoPen);
    if (hasFocus) {
        painter.setBrush(isDark ? QColor("#3D3D3D") : QColor("#FFFFFF"));
    } else if (isHovered) {
        painter.setBrush(isDark ? QColor("#353535") : QColor("#F5F5F5"));
    } else {
        painter.setBrush(isDark ? QColor("#2D2D2D") : QColor("#FFFFFF"));
    }
    painter.drawRoundedRect(rect, 6, 6);
    
    // 边框
    if (hasFocus) {
        painter.setPen(QPen(eTheme->primaryColor(), 2));
    } else if (isHovered) {
        painter.setPen(QPen(eTheme->primaryColor(), 1));
    } else {
        painter.setPen(QPen(isDark ? QColor("#4A4A4A") : QColor("#D0D0D0"), 1));
    }
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(rect.adjusted(1, 1, -1, -1), 5, 5);
    
    // 文字
    painter.setPen(isDark ? QColor("#E0E0E0") : QColor("#333333"));
    QRect textRect = rect.adjusted(12, 0, -12, 0);
    QString displayText = this->text().isEmpty() ? placeholderText() : this->text();
    if (this->text().isEmpty()) {
        painter.setPen(isDark ? QColor("#707070") : QColor("#999999"));
    }
    painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, displayText);
}

// ==================== ElaDoubleSpinBox ====================
ElaDoubleSpinBox::ElaDoubleSpinBox(QWidget* parent) : QDoubleSpinBox(parent)
{
    setFixedHeight(36);
    setButtonSymbols(QAbstractSpinBox::UpDownArrows);
    setCursor(Qt::PointingHandCursor);
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaDoubleSpinBox::updateStyle);
}

void ElaDoubleSpinBox::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QDoubleSpinBox {"
        "   border: 1.5px solid %1;"
        "   border-radius: 6px;"
        "   background: %2;"
        "   padding-left: 10px;"
        "   color: %3;"
        "}"
        "QDoubleSpinBox:hover { border-color: %4; }"
        "QDoubleSpinBox:focus { border: 2px solid %4; }"
        "QDoubleSpinBox::up-button, QDoubleSpinBox::down-button {"
        "   background: %5;"
        "   border: none;"
        "   width: 24px;"
        "}"
        "QDoubleSpinBox::up-button { subcontrol-position: top right; border-top-right-radius: 5px; }"
        "QDoubleSpinBox::down-button { subcontrol-position: bottom right; border-bottom-right-radius: 5px; }"
    ).arg(isDark ? "#505050" : "#C0C0C0")
     .arg(isDark ? "#2D2D2D" : "#FFFFFF")
     .arg(isDark ? "#E0E0E0" : "#333333")
     .arg(primary)
     .arg(isDark ? "#353535" : "#F5F5F5"));
}

void ElaDoubleSpinBox::paintEvent(QPaintEvent* event)
{
    QDoubleSpinBox::paintEvent(event);
}

// ==================== ElaPlainTextEdit ====================
ElaPlainTextEdit::ElaPlainTextEdit(QWidget* parent) : QPlainTextEdit(parent)
{
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaPlainTextEdit::updateStyle);
}

void ElaPlainTextEdit::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QPlainTextEdit {"
        "   border: 1.5px solid %1;"
        "   border-radius: 6px;"
        "   background: %2;"
        "   padding: 8px;"
        "   color: %3;"
        "}"
        "QPlainTextEdit:hover { border-color: %4; }"
        "QPlainTextEdit:focus { border: 2px solid %4; }"
    ).arg(isDark ? "#505050" : "#C0C0C0")
     .arg(isDark ? "#2D2D2D" : "#FFFFFF")
     .arg(isDark ? "#E0E0E0" : "#333333")
     .arg(primary));
}

void ElaPlainTextEdit::paintEvent(QPaintEvent* event)
{
    QPlainTextEdit::paintEvent(event);
}

// ==================== ElaTableView ====================
ElaTableView::ElaTableView(QWidget* parent) : QTableView(parent)
{
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaTableView::updateStyle);
}

void ElaTableView::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QTableView {"
        "   border: 1px solid %1;"
        "   background: %2;"
        "   alternate-background-color: %3;"
        "   gridline-color: %1;"
        "}"
        "QTableView::item {"
        "   padding: 4px;"
        "   color: %4;"
        "}"
        "QTableView::item:selected {"
        "   background: %5;"
        "   color: white;"
        "}"
        "QHeaderView::section {"
        "   background: %6;"
        "   color: %4;"
        "   padding: 6px;"
        "   border: none;"
        "   border-right: 1px solid %1;"
        "   border-bottom: 1px solid %1;"
        "}"
    ).arg(isDark ? "#505050" : "#D0D0D0")
     .arg(isDark ? "#2D2D2D" : "#FFFFFF")
     .arg(isDark ? "#353535" : "#F9F9F9")
     .arg(isDark ? "#E0E0E0" : "#333333")
     .arg(primary)
     .arg(isDark ? "#3D3D3D" : "#F0F0F0"));
}

// ==================== ElaMenu ====================
ElaMenu::ElaMenu(QWidget* parent) : QMenu(parent)
{
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaMenu::updateStyle);
}

ElaMenu::ElaMenu(const QString& title, QWidget* parent) : QMenu(title, parent)
{
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaMenu::updateStyle);
}

void ElaMenu::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    setStyleSheet(QString(
        "QMenu {"
        "   background: %1;"
        "   border: 1px solid %2;"
        "   border-radius: 8px;"
        "   padding: 6px;"
        "}"
        "QMenu::item {"
        "   padding: 8px 30px 8px 20px;"
        "   border-radius: 4px;"
        "   color: %3;"
        "}"
        "QMenu::item:selected {"
        "   background: %4;"
        "   color: white;"
        "}"
        "QMenu::separator {"
        "   height: 1px;"
        "   background: %2;"
        "   margin: 4px 10px;"
        "}"
    ).arg(isDark ? "#2D2D2D" : "#FFFFFF")
     .arg(isDark ? "#505050" : "#D0D0D0")
     .arg(isDark ? "#E0E0E0" : "#333333")
     .arg(primary));
}

// ==================== ElaText ====================
ElaText::ElaText(QWidget* parent) : QLabel(parent)
{
}

ElaText::ElaText(const QString& text, QWidget* parent) : QLabel(text, parent)
{
}

void ElaText::setTextPixelSize(int size)
{
    m_textPixelSize = size;
    QFont f = font();
    f.setPixelSize(size);
    setFont(f);
    update();
}

void ElaText::setTextStyle(ElaThemeType::ThemeMode mode)
{
    Q_UNUSED(mode)
    bool isDark = eTheme->isDarkMode();
    setStyleSheet(QString("color: %1;").arg(isDark ? "#E0E0E0" : "#333333"));
}

void ElaText::paintEvent(QPaintEvent* event)
{
    QLabel::paintEvent(event);
}

// ==================== ElaIconButton ====================
ElaIconButton::ElaIconButton(QWidget* parent) : QPushButton(parent)
{
    setCursor(Qt::PointingHandCursor);
    setFixedSize(32, 32);
}

ElaIconButton::ElaIconButton(const QIcon& icon, QWidget* parent) : ElaIconButton(parent)
{
    setIcon(icon);
}

void ElaIconButton::setIconSize(int size)
{
    m_iconSize = size;
    QPushButton::setIconSize(QSize(size, size));
}

void ElaIconButton::setCircular(bool circular)
{
    m_isCircular = circular;
    update();
}

void ElaIconButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    
    bool isDark = eTheme->isDarkMode();
    QRect rect = this->rect();
    
    // Background
    painter.setPen(Qt::NoPen);
    if (m_isHovered) {
        painter.setBrush(isDark ? QColor("#404040") : QColor("#E8E8E8"));
    } else {
        painter.setBrush(Qt::transparent);
    }
    
    if (m_isCircular) {
        painter.drawEllipse(rect);
    } else {
        painter.drawRoundedRect(rect, 6, 6);
    }
    
    // Icon
    if (!icon().isNull()) {
        QPixmap pixmap = icon().pixmap(m_iconSize, m_iconSize);
        int x = (width() - m_iconSize) / 2;
        int y = (height() - m_iconSize) / 2;
        painter.drawPixmap(x, y, pixmap);
    }
}

void ElaIconButton::enterEvent(QEvent* event)
{
    Q_UNUSED(event)
    m_isHovered = true;
    update();
}

void ElaIconButton::leaveEvent(QEvent* event)
{
    Q_UNUSED(event)
    m_isHovered = false;
    update();
}

// ==================== ElaToolButton ====================
ElaToolButton::ElaToolButton(QWidget* parent) : QPushButton(parent)
{
    setCursor(Qt::PointingHandCursor);
}

void ElaToolButton::setToolButtonStyle(Qt::ToolButtonStyle style)
{
    m_style = style;
    update();
}

void ElaToolButton::paintEvent(QPaintEvent* event)
{
    QPushButton::paintEvent(event);
}

// ==================== ElaCalendarPicker ====================
ElaCalendarPicker::ElaCalendarPicker(QWidget* parent) : QDateEdit(parent)
{
    setCalendarPopup(true);
    setDisplayFormat("yyyy-MM-dd");
    setDate(QDate::currentDate());
    setCursor(Qt::PointingHandCursor);
    
    setupCalendarStyle();
    updateStyle();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaCalendarPicker::updateStyle);
}

void ElaCalendarPicker::setSelectedDate(const QDate& date)
{
    setDate(date);
}

QDate ElaCalendarPicker::selectedDate() const
{
    return date();
}

void ElaCalendarPicker::setupCalendarStyle()
{
    QCalendarWidget* calendar = calendarWidget();
    if (calendar) {
        calendar->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
        calendar->setHorizontalHeaderFormat(QCalendarWidget::ShortDayNames);
        calendar->setGridVisible(false);
    }
}

void ElaCalendarPicker::updateStyle()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    QString bgColor = isDark ? "#2D2D2D" : "#FFFFFF";
    QString textColor = isDark ? "#E0E0E0" : "#333333";
    QString borderColor = isDark ? "#505050" : "#C0C0C0";
    QString hoverBg = isDark ? "#353535" : "#F5F5F5";
    
    // DateEdit样式
    setStyleSheet(QString(
        "QDateEdit {"
        "   border: 1.5px solid %1;"
        "   border-radius: 8px;"
        "   background: %2;"
        "   padding: 8px 12px;"
        "   color: %3;"
        "   font-size: 14px;"
        "   min-width: 130px;"
        "}"
        "QDateEdit:hover { border-color: %4; background: %5; }"
        "QDateEdit:focus { border: 2px solid %4; }"
        "QDateEdit::drop-down {"
        "   subcontrol-origin: padding;"
        "   subcontrol-position: center right;"
        "   width: 30px;"
        "   border: none;"
        "   background: transparent;"
        "}"
        "QDateEdit::down-arrow {"
        "   image: none;"
        "   width: 16px;"
        "   height: 16px;"
        "}"
    ).arg(borderColor).arg(bgColor).arg(textColor).arg(primary).arg(hoverBg));
    
    // 日历弹窗样式
    QCalendarWidget* calendar = calendarWidget();
    if (calendar) {
        calendar->setStyleSheet(QString(
            "QCalendarWidget {"
            "   background: %1;"
            "   border: 1px solid %2;"
            "   border-radius: 12px;"
            "}"
            "QCalendarWidget QToolButton {"
            "   color: %3;"
            "   background: transparent;"
            "   border: none;"
            "   border-radius: 6px;"
            "   padding: 6px;"
            "   font-size: 14px;"
            "   font-weight: bold;"
            "}"
            "QCalendarWidget QToolButton:hover {"
            "   background: %4;"
            "}"
            "QCalendarWidget QMenu {"
            "   background: %1;"
            "   border: 1px solid %2;"
            "   border-radius: 8px;"
            "}"
            "QCalendarWidget QSpinBox {"
            "   background: %1;"
            "   color: %3;"
            "   border: 1px solid %2;"
            "   border-radius: 4px;"
            "   padding: 4px;"
            "}"
            "QCalendarWidget QWidget#qt_calendar_navigationbar {"
            "   background: %1;"
            "   border-bottom: 1px solid %2;"
            "   padding: 8px;"
            "}"
            "QCalendarWidget QTableView {"
            "   background: %1;"
            "   selection-background-color: %5;"
            "   selection-color: white;"
            "   alternate-background-color: %1;"
            "   outline: none;"
            "}"
            "QCalendarWidget QTableView::item {"
            "   padding: 8px;"
            "   border-radius: 6px;"
            "}"
            "QCalendarWidget QTableView::item:hover {"
            "   background: %4;"
            "}"
            "QCalendarWidget QTableView::item:selected {"
            "   background: %5;"
            "   color: white;"
            "}"
            "QCalendarWidget QHeaderView::section {"
            "   background: %1;"
            "   color: %6;"
            "   font-weight: bold;"
            "   padding: 6px;"
            "   border: none;"
            "}"
        ).arg(bgColor).arg(borderColor).arg(textColor).arg(hoverBg).arg(primary)
         .arg(isDark ? "#9CA3AF" : "#6B7280"));
    }
}

void ElaCalendarPicker::paintEvent(QPaintEvent* event)
{
    QDateEdit::paintEvent(event);
    
    // 绘制日历图标
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    bool isDark = eTheme->isDarkMode();
    QColor iconColor = isDark ? QColor("#9CA3AF") : QColor("#6B7280");
    
    int iconSize = 16;
    int x = width() - 35;
    int y = (height() - iconSize) / 2;
    
    painter.setPen(QPen(iconColor, 1.5));
    painter.setBrush(Qt::NoBrush);
    
    // 日历外框
    QRect calRect(x, y + 2, iconSize, iconSize - 2);
    painter.drawRoundedRect(calRect, 2, 2);
    
    // 顶部横线
    painter.drawLine(x, y + 6, x + iconSize, y + 6);
    
    // 日历挂钩
    painter.drawLine(x + 4, y, x + 4, y + 4);
    painter.drawLine(x + 12, y, x + 12, y + 4);
    
    // 日期点
    painter.setBrush(iconColor);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(x + 4, y + 9, 3, 3);
    painter.drawEllipse(x + 9, y + 9, 3, 3);
    painter.drawEllipse(x + 4, y + 13, 3, 3);
}
