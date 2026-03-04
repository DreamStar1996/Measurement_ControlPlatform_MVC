#include "ElaWidgetsPlus.h"
#include "ElaIcon.h"

#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QApplication>
#include <QStyle>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

// ==================== ElaScrollArea ====================
ElaScrollArea::ElaScrollArea(QWidget* parent)
    : QScrollArea(parent)
    , m_isGrabGesture(false)
    , m_isOverShoot(false)
{
    setFrameShape(QFrame::NoFrame);
    setWidgetResizable(true);
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaScrollArea::updateStyle);
    updateStyle();
}

void ElaScrollArea::updateStyle()
{
    QString bgColor = eTheme->isDarkMode() ? "#1E1E1E" : "#FFFFFF";
    setStyleSheet(QString("QScrollArea { background: %1; border: none; }").arg(bgColor));
}

void ElaScrollArea::paintEvent(QPaintEvent* event)
{
    QScrollArea::paintEvent(event);
}

// ==================== ElaScrollBar ====================
ElaScrollBar::ElaScrollBar(QWidget* parent)
    : QScrollBar(parent)
    , m_isAnimation(true)
    , m_expand(0)
{
    m_expandAnimation = new QPropertyAnimation(this, "pExpand", this);
    m_expandAnimation->setDuration(150);
}

ElaScrollBar::ElaScrollBar(Qt::Orientation orientation, QWidget* parent)
    : QScrollBar(orientation, parent)
    , m_isAnimation(true)
    , m_expand(0)
{
    m_expandAnimation = new QPropertyAnimation(this, "pExpand", this);
    m_expandAnimation->setDuration(150);
}

void ElaScrollBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    
    QColor bgColor = eTheme->isDarkMode() ? QColor(60, 60, 60) : QColor(220, 220, 220);
    QColor handleColor = eTheme->isDarkMode() ? QColor(100, 100, 100) : QColor(180, 180, 180);
    
    int baseWidth = 6 + m_expand * 4;
    
    if (orientation() == Qt::Vertical) {
        // 背景
        QRect bgRect(width() - baseWidth - 2, 0, baseWidth, height());
        painter.setBrush(bgColor);
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(bgRect, baseWidth / 2, baseWidth / 2);
        
        // 滑块
        qreal range = maximum() - minimum();
        if (range > 0) {
            qreal ratio = (qreal)(value() - minimum()) / range;
            qreal handleHeight = qMax(30.0, (qreal)height() * pageStep() / (range + pageStep()));
            qreal handleY = ratio * (height() - handleHeight);
            
            QRectF handleRect(width() - baseWidth - 2, handleY, baseWidth, handleHeight);
            painter.setBrush(handleColor);
            painter.drawRoundedRect(handleRect, baseWidth / 2, baseWidth / 2);
        }
    } else {
        // 水平滚动条
        QRect bgRect(0, height() - baseWidth - 2, width(), baseWidth);
        painter.setBrush(bgColor);
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(bgRect, baseWidth / 2, baseWidth / 2);
        
        qreal range = maximum() - minimum();
        if (range > 0) {
            qreal ratio = (qreal)(value() - minimum()) / range;
            qreal handleWidth = qMax(30.0, (qreal)width() * pageStep() / (range + pageStep()));
            qreal handleX = ratio * (width() - handleWidth);
            
            QRectF handleRect(handleX, height() - baseWidth - 2, handleWidth, baseWidth);
            painter.setBrush(handleColor);
            painter.drawRoundedRect(handleRect, baseWidth / 2, baseWidth / 2);
        }
    }
}

void ElaScrollBar::mousePressEvent(QMouseEvent* event)
{
    QScrollBar::mousePressEvent(event);
}

void ElaScrollBar::mouseReleaseEvent(QMouseEvent* event)
{
    QScrollBar::mouseReleaseEvent(event);
}

void ElaScrollBar::enterEvent(QEvent* event)
{
    if (m_isAnimation) {
        m_expandAnimation->stop();
        m_expandAnimation->setStartValue(m_expand);
        m_expandAnimation->setEndValue(1.0);
        m_expandAnimation->start();
    }
    QScrollBar::enterEvent(event);
}

void ElaScrollBar::leaveEvent(QEvent* event)
{
    if (m_isAnimation) {
        m_expandAnimation->stop();
        m_expandAnimation->setStartValue(m_expand);
        m_expandAnimation->setEndValue(0.0);
        m_expandAnimation->start();
    }
    QScrollBar::leaveEvent(event);
}

// ==================== ElaProgressBar ====================
ElaProgressBar::ElaProgressBar(QWidget* parent)
    : QProgressBar(parent)
    , m_isIndeterminate(false)
    , m_indeterminatePos(0)
{
    setTextVisible(false);
    setFixedHeight(4);
    
    m_indeterminateTimer = new QTimer(this);
    connect(m_indeterminateTimer, &QTimer::timeout, [this]() {
        m_indeterminatePos += 0.02;
        if (m_indeterminatePos > 1.0) m_indeterminatePos = 0;
        update();
    });
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaProgressBar::updateStyle);
    updateStyle();
}

void ElaProgressBar::setIsIndeterminate(bool isIndeterminate)
{
    m_isIndeterminate = isIndeterminate;
    if (isIndeterminate) {
        m_indeterminateTimer->start(16);
    } else {
        m_indeterminateTimer->stop();
    }
}

void ElaProgressBar::updateStyle()
{
    update();
}

void ElaProgressBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    
    QColor bgColor = eTheme->isDarkMode() ? QColor(60, 60, 60) : QColor(220, 220, 220);
    QColor fgColor = eTheme->primaryColor();
    
    // 背景
    painter.setBrush(bgColor);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), height() / 2, height() / 2);
    
    if (m_isIndeterminate) {
        // 不确定进度动画
        qreal barWidth = width() * 0.3;
        qreal x = m_indeterminatePos * (width() + barWidth) - barWidth;
        QRectF barRect(x, 0, barWidth, height());
        painter.setBrush(fgColor);
        painter.drawRoundedRect(barRect, height() / 2, height() / 2);
    } else {
        // 确定进度
        qreal progress = (qreal)(value() - minimum()) / (maximum() - minimum());
        QRectF barRect(0, 0, width() * progress, height());
        painter.setBrush(fgColor);
        painter.drawRoundedRect(barRect, height() / 2, height() / 2);
    }
}

// ==================== ElaProgressRing ====================
ElaProgressRing::ElaProgressRing(QWidget* parent)
    : QWidget(parent)
    , m_value(0)
    , m_minimum(0)
    , m_maximum(100)
    , m_ringWidth(4)
    , m_isIndeterminate(false)
    , m_indeterminateAngle(0)
{
    setFixedSize(40, 40);
    
    m_indeterminateTimer = new QTimer(this);
    connect(m_indeterminateTimer, &QTimer::timeout, [this]() {
        m_indeterminateAngle += 6;
        if (m_indeterminateAngle >= 360) m_indeterminateAngle = 0;
        update();
    });
}

void ElaProgressRing::setValue(int value)
{
    m_value = qBound(m_minimum, value, m_maximum);
    update();
}

void ElaProgressRing::setMinimum(int min)
{
    m_minimum = min;
    if (m_value < min) m_value = min;
    update();
}

void ElaProgressRing::setMaximum(int max)
{
    m_maximum = max;
    if (m_value > max) m_value = max;
    update();
}

void ElaProgressRing::setRange(int min, int max)
{
    m_minimum = min;
    m_maximum = max;
    m_value = qBound(min, m_value, max);
    update();
}

void ElaProgressRing::setIsIndeterminate(bool isIndeterminate)
{
    m_isIndeterminate = isIndeterminate;
    if (isIndeterminate) {
        m_indeterminateTimer->start(16);
    } else {
        m_indeterminateTimer->stop();
    }
}

void ElaProgressRing::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    
    QColor bgColor = eTheme->isDarkMode() ? QColor(60, 60, 60) : QColor(220, 220, 220);
    QColor fgColor = eTheme->primaryColor();
    
    int size = qMin(width(), height());
    QRectF ringRect((width() - size) / 2 + m_ringWidth, 
                    (height() - size) / 2 + m_ringWidth,
                    size - m_ringWidth * 2, 
                    size - m_ringWidth * 2);
    
    QPen bgPen(bgColor, m_ringWidth, Qt::SolidLine, Qt::RoundCap);
    QPen fgPen(fgColor, m_ringWidth, Qt::SolidLine, Qt::RoundCap);
    
    // 背景圆环
    painter.setPen(bgPen);
    painter.drawEllipse(ringRect);
    
    if (m_isIndeterminate) {
        // 不确定进度旋转动画
        painter.setPen(fgPen);
        painter.drawArc(ringRect, (90 - m_indeterminateAngle) * 16, -90 * 16);
    } else {
        // 确定进度
        qreal progress = (qreal)(m_value - m_minimum) / (m_maximum - m_minimum);
        int spanAngle = -progress * 360 * 16;
        painter.setPen(fgPen);
        painter.drawArc(ringRect, 90 * 16, spanAngle);
    }
}

// ==================== ElaToggleSwitch ====================
ElaToggleSwitch::ElaToggleSwitch(QWidget* parent)
    : QAbstractButton(parent)
    , m_circleX(4)
{
    setCheckable(true);
    setFixedSize(44, 24);
    
    m_animation = new QPropertyAnimation(this, "circleX", this);
    m_animation->setDuration(150);
    
    connect(this, &QAbstractButton::toggled, this, &ElaToggleSwitch::toggled);
    connect(this, &QAbstractButton::toggled, this, &ElaToggleSwitch::startAnimation);
}

void ElaToggleSwitch::startAnimation()
{
    m_animation->stop();
    m_animation->setStartValue(m_circleX);
    m_animation->setEndValue(isChecked() ? width() - 20 : 4);
    m_animation->start();
}

void ElaToggleSwitch::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    
    QColor bgColor, circleColor;
    if (isChecked()) {
        bgColor = eTheme->primaryColor();
        circleColor = Qt::white;
    } else {
        bgColor = eTheme->isDarkMode() ? QColor(80, 80, 80) : QColor(200, 200, 200);
        circleColor = eTheme->isDarkMode() ? QColor(180, 180, 180) : Qt::white;
    }
    
    // 背景
    painter.setBrush(bgColor);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect(), height() / 2, height() / 2);
    
    // 圆形滑块
    painter.setBrush(circleColor);
    painter.drawEllipse(QRectF(m_circleX, 4, 16, 16));
}

void ElaToggleSwitch::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos())) {
        toggle();
    }
    QAbstractButton::mouseReleaseEvent(event);
}

QSize ElaToggleSwitch::sizeHint() const
{
    return QSize(44, 24);
}

// ==================== ElaToggleButton ====================
ElaToggleButton::ElaToggleButton(QWidget* parent)
    : QAbstractButton(parent)
    , m_hoverProgress(0)
{
    setCheckable(true);
    
    m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnimation->setDuration(150);
    
    connect(this, &QAbstractButton::toggled, this, &ElaToggleButton::toggled);
}

ElaToggleButton::ElaToggleButton(const QString& text, QWidget* parent)
    : ElaToggleButton(parent)
{
    setText(text);
}

void ElaToggleButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    QColor bgColor, textColor, borderColor;
    if (isChecked()) {
        bgColor = eTheme->primaryColor();
        textColor = Qt::white;
        borderColor = eTheme->primaryColor();
    } else {
        bgColor = eTheme->isDarkMode() ? 
            QColor(60 + m_hoverProgress * 20, 60 + m_hoverProgress * 20, 60 + m_hoverProgress * 20) :
            QColor(255 - m_hoverProgress * 20, 255 - m_hoverProgress * 20, 255 - m_hoverProgress * 20);
        textColor = eTheme->textColor();
        borderColor = eTheme->borderColor();
    }
    
    // 背景
    painter.setBrush(bgColor);
    painter.setPen(QPen(borderColor, 1));
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 4, 4);
    
    // 文字
    painter.setPen(textColor);
    painter.drawText(rect(), Qt::AlignCenter, text());
}

void ElaToggleButton::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos())) {
        toggle();
    }
    QAbstractButton::mouseReleaseEvent(event);
}

void ElaToggleButton::enterEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(1.0);
    m_hoverAnimation->start();
    QAbstractButton::enterEvent(event);
}

void ElaToggleButton::leaveEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(0.0);
    m_hoverAnimation->start();
    QAbstractButton::leaveEvent(event);
}

QSize ElaToggleButton::sizeHint() const
{
    QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(text()) + 30, 30);
}

// ==================== ElaRadioButton ====================
ElaRadioButton::ElaRadioButton(QWidget* parent)
    : QAbstractButton(parent)
    , m_circleSize(0)
{
    setCheckable(true);
    setAutoExclusive(true);
    
    m_animation = new QPropertyAnimation(this, "circleSize", this);
    m_animation->setDuration(150);
    
    connect(this, &QAbstractButton::toggled, this, &ElaRadioButton::startAnimation);
}

ElaRadioButton::ElaRadioButton(const QString& text, QWidget* parent)
    : ElaRadioButton(parent)
{
    setText(text);
}

void ElaRadioButton::startAnimation()
{
    m_animation->stop();
    m_animation->setStartValue(m_circleSize);
    m_animation->setEndValue(isChecked() ? 8.0 : 0.0);
    m_animation->start();
}

void ElaRadioButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    QColor borderColor = isChecked() ? eTheme->primaryColor() : eTheme->borderColor();
    QColor fillColor = eTheme->primaryColor();
    
    // 外圆
    QRectF outerRect(4, (height() - 18) / 2, 18, 18);
    painter.setBrush(Qt::transparent);
    painter.setPen(QPen(borderColor, 2));
    painter.drawEllipse(outerRect);
    
    // 内圆
    if (m_circleSize > 0) {
        QRectF innerRect(4 + (18 - m_circleSize) / 2, 
                         (height() - 18) / 2 + (18 - m_circleSize) / 2,
                         m_circleSize, m_circleSize);
        painter.setBrush(fillColor);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(innerRect);
    }
    
    // 文字
    painter.setPen(eTheme->textColor());
    QRect textRect(28, 0, width() - 28, height());
    painter.drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, text());
}

void ElaRadioButton::mouseReleaseEvent(QMouseEvent* event)
{
    if (rect().contains(event->pos()) && !isChecked()) {
        setChecked(true);
    }
    QAbstractButton::mouseReleaseEvent(event);
}

QSize ElaRadioButton::sizeHint() const
{
    QFontMetrics fm(font());
    return QSize(28 + fm.horizontalAdvance(text()) + 10, 24);
}

// ==================== ElaContentDialog ====================
ElaContentDialog::ElaContentDialog(QWidget* parent)
    : QDialog(parent)
    , m_centralWidget(nullptr)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setModal(true);
    
    setupUI();
}

void ElaContentDialog::setupUI()
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(20, 20, 20, 20);
    m_mainLayout->setSpacing(15);
    
    // 按钮区域
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);
    
    m_leftBtn = new QPushButton(tr("Cancel"), this);
    m_middleBtn = new QPushButton(tr("No"), this);
    m_rightBtn = new QPushButton(tr("Yes"), this);
    
    m_leftBtn->setMinimumSize(80, 32);
    m_middleBtn->setMinimumSize(80, 32);
    m_rightBtn->setMinimumSize(80, 32);
    
    m_middleBtn->setVisible(false);
    
    connect(m_leftBtn, &QPushButton::clicked, [this]() { emit leftButtonClicked(); reject(); });
    connect(m_middleBtn, &QPushButton::clicked, [this]() { emit middleButtonClicked(); });
    connect(m_rightBtn, &QPushButton::clicked, [this]() { emit rightButtonClicked(); accept(); });
    
    btnLayout->addStretch();
    btnLayout->addWidget(m_leftBtn);
    btnLayout->addWidget(m_middleBtn);
    btnLayout->addWidget(m_rightBtn);
    
    m_mainLayout->addStretch();
    m_mainLayout->addLayout(btnLayout);
}

void ElaContentDialog::setLeftButtonText(const QString& text) { m_leftBtn->setText(text); }
void ElaContentDialog::setMiddleButtonText(const QString& text) { m_middleBtn->setText(text); }
void ElaContentDialog::setRightButtonText(const QString& text) { m_rightBtn->setText(text); }

void ElaContentDialog::setCentralWidget(QWidget* widget)
{
    if (m_centralWidget) {
        m_mainLayout->removeWidget(m_centralWidget);
    }
    m_centralWidget = widget;
    if (widget) {
        m_mainLayout->insertWidget(0, widget, 1);
    }
}

void ElaContentDialog::setLeftButtonVisible(bool visible) { m_leftBtn->setVisible(visible); }
void ElaContentDialog::setMiddleButtonVisible(bool visible) { m_middleBtn->setVisible(visible); }
void ElaContentDialog::setRightButtonVisible(bool visible) { m_rightBtn->setVisible(visible); }

void ElaContentDialog::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing);
    
    // 阴影效果
    QColor shadowColor(0, 0, 0, 50);
    for (int i = 0; i < 10; i++) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0, 0, 0, 5 - i / 2));
        painter.drawRoundedRect(rect().adjusted(i, i, -i, -i), 8 + i, 8 + i);
    }
    
    // 背景
    painter.setBrush(eTheme->surfaceColor());
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect().adjusted(10, 10, -10, -10), 8, 8);
}

// ==================== ElaInteractiveCard ====================
ElaInteractiveCard::ElaInteractiveCard(QWidget* parent)
    : QWidget(parent)
    , m_hoverProgress(0)
    , m_isPressed(false)
    , m_pixmapSize(64, 64)
{
    setFixedSize(180, 200);
    setCursor(Qt::PointingHandCursor);
    
    m_hoverAnimation = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnimation->setDuration(150);
}

void ElaInteractiveCard::paintEvent(QPaintEvent* event)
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
    if (!m_pixmap.isNull()) {
        QRect pixRect((width() - m_pixmapSize.width()) / 2, 20, m_pixmapSize.width(), m_pixmapSize.height());
        painter.drawPixmap(pixRect, m_pixmap.scaled(m_pixmapSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    
    // 标题
    painter.setPen(eTheme->textColor());
    QFont titleFont = font();
    titleFont.setPointSize(11);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    painter.drawText(QRect(10, 100, width() - 20, 24), Qt::AlignCenter, m_title);
    
    // 副标题
    painter.setPen(eTheme->textSecondaryColor());
    QFont subFont = font();
    subFont.setPointSize(9);
    painter.setFont(subFont);
    painter.drawText(QRect(10, 124, width() - 20, 60), Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, m_subTitle);
}

void ElaInteractiveCard::mousePressEvent(QMouseEvent* event)
{
    m_isPressed = true;
    QWidget::mousePressEvent(event);
}

void ElaInteractiveCard::mouseReleaseEvent(QMouseEvent* event)
{
    if (m_isPressed && rect().contains(event->pos())) {
        emit clicked();
    }
    m_isPressed = false;
    QWidget::mouseReleaseEvent(event);
}

void ElaInteractiveCard::enterEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(1.0);
    m_hoverAnimation->start();
    QWidget::enterEvent(event);
}

void ElaInteractiveCard::leaveEvent(QEvent* event)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hoverProgress);
    m_hoverAnimation->setEndValue(0.0);
    m_hoverAnimation->start();
    QWidget::leaveEvent(event);
}

// ==================== ElaFlowLayout ====================
ElaFlowLayout::ElaFlowLayout(QWidget* parent, int margin, int hSpacing, int vSpacing)
    : QLayout(parent)
    , m_hSpace(hSpacing)
    , m_vSpace(vSpacing)
    , m_isAnimation(false)
{
    setContentsMargins(margin, margin, margin, margin);
}

ElaFlowLayout::~ElaFlowLayout()
{
    QLayoutItem* item;
    while ((item = takeAt(0)))
        delete item;
}

void ElaFlowLayout::addItem(QLayoutItem* item) { m_itemList.append(item); }
int ElaFlowLayout::horizontalSpacing() const { return m_hSpace >= 0 ? m_hSpace : smartSpacing(QStyle::PM_LayoutHorizontalSpacing); }
int ElaFlowLayout::verticalSpacing() const { return m_vSpace >= 0 ? m_vSpace : smartSpacing(QStyle::PM_LayoutVerticalSpacing); }
Qt::Orientations ElaFlowLayout::expandingDirections() const { return Qt::Orientations(); }
bool ElaFlowLayout::hasHeightForWidth() const { return true; }
int ElaFlowLayout::heightForWidth(int width) const { return doLayout(QRect(0, 0, width, 0), true); }
int ElaFlowLayout::count() const { return m_itemList.size(); }
QLayoutItem* ElaFlowLayout::itemAt(int index) const { return m_itemList.value(index); }
QSize ElaFlowLayout::minimumSize() const { return QSize(); }

void ElaFlowLayout::setGeometry(const QRect& rect)
{
    QLayout::setGeometry(rect);
    doLayout(rect, false);
}

QSize ElaFlowLayout::sizeHint() const
{
    return minimumSize();
}

QLayoutItem* ElaFlowLayout::takeAt(int index)
{
    if (index >= 0 && index < m_itemList.size())
        return m_itemList.takeAt(index);
    return nullptr;
}

int ElaFlowLayout::doLayout(const QRect& rect, bool testOnly) const
{
    int left, top, right, bottom;
    getContentsMargins(&left, &top, &right, &bottom);
    QRect effectiveRect = rect.adjusted(+left, +top, -right, -bottom);
    int x = effectiveRect.x();
    int y = effectiveRect.y();
    int lineHeight = 0;

    for (QLayoutItem* item : m_itemList) {
        QWidget* wid = item->widget();
        int spaceX = horizontalSpacing();
        int spaceY = verticalSpacing();
        
        int nextX = x + item->sizeHint().width() + spaceX;
        if (nextX - spaceX > effectiveRect.right() && lineHeight > 0) {
            x = effectiveRect.x();
            y = y + lineHeight + spaceY;
            nextX = x + item->sizeHint().width() + spaceX;
            lineHeight = 0;
        }

        if (!testOnly)
            item->setGeometry(QRect(QPoint(x, y), item->sizeHint()));

        x = nextX;
        lineHeight = qMax(lineHeight, item->sizeHint().height());
    }
    return y + lineHeight - rect.y() + bottom;
}

int ElaFlowLayout::smartSpacing(QStyle::PixelMetric pm) const
{
    QObject* parent = this->parent();
    if (!parent) {
        return -1;
    } else if (parent->isWidgetType()) {
        QWidget* pw = static_cast<QWidget*>(parent);
        return pw->style()->pixelMetric(pm, nullptr, pw);
    } else {
        return static_cast<QLayout*>(parent)->spacing();
    }
}

// ==================== ElaStatusBar ====================
ElaStatusBar::ElaStatusBar(QWidget* parent)
    : QStatusBar(parent)
{
    setFixedHeight(28);
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaStatusBar::updateStyle);
    updateStyle();
}

void ElaStatusBar::updateStyle()
{
    QString bg = eTheme->isDarkMode() ? "#2D2D2D" : "#F3F3F3";
    QString fg = eTheme->isDarkMode() ? "#FFFFFF" : "#000000";
    setStyleSheet(QString("QStatusBar { background: %1; color: %2; border-top: 1px solid %3; }")
        .arg(bg, fg, eTheme->borderColor().name()));
}

void ElaStatusBar::paintEvent(QPaintEvent* event)
{
    QStatusBar::paintEvent(event);
}

// ==================== ElaSuggestBox ====================
ElaSuggestBox::ElaSuggestBox(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    
    m_lineEdit = new QLineEdit(this);
    m_lineEdit->installEventFilter(this);
    
    m_suggestionList = new QListWidget(this);
    m_suggestionList->setWindowFlags(Qt::Popup);
    m_suggestionList->setFocusPolicy(Qt::NoFocus);
    m_suggestionList->setVisible(false);
    
    layout->addWidget(m_lineEdit);
    
    connect(m_lineEdit, &QLineEdit::textChanged, this, &ElaSuggestBox::onTextChanged);
    connect(m_lineEdit, &QLineEdit::returnPressed, this, &ElaSuggestBox::returnPressed);
    connect(m_suggestionList, &QListWidget::itemClicked, this, &ElaSuggestBox::onSuggestionClicked);
}

void ElaSuggestBox::addSuggestion(const QString& text, const QVariant& data)
{
    m_suggestions.append(qMakePair(text, data));
    m_suggestionIcons.append(ElaIconType::None);
}

void ElaSuggestBox::addSuggestion(ElaIconType::IconName icon, const QString& text, const QVariant& data)
{
    m_suggestions.append(qMakePair(text, data));
    m_suggestionIcons.append(icon);
}

void ElaSuggestBox::removeSuggestion(const QString& text)
{
    for (int i = 0; i < m_suggestions.size(); i++) {
        if (m_suggestions[i].first == text) {
            m_suggestions.removeAt(i);
            m_suggestionIcons.removeAt(i);
            break;
        }
    }
}

void ElaSuggestBox::clearSuggestions()
{
    m_suggestions.clear();
    m_suggestionIcons.clear();
}

void ElaSuggestBox::setPlaceholderText(const QString& text) { m_lineEdit->setPlaceholderText(text); }
QString ElaSuggestBox::text() const { return m_lineEdit->text(); }
void ElaSuggestBox::setText(const QString& text) { m_lineEdit->setText(text); }

bool ElaSuggestBox::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_lineEdit) {
        if (event->type() == QEvent::FocusOut) {
            QTimer::singleShot(100, this, &ElaSuggestBox::hideSuggestions);
        }
    }
    return QWidget::eventFilter(watched, event);
}

void ElaSuggestBox::onTextChanged(const QString& text)
{
    emit textChanged(text);
    updateSuggestions(text);
}

void ElaSuggestBox::onSuggestionClicked(QListWidgetItem* item)
{
    int index = m_suggestionList->row(item);
    if (index >= 0 && index < m_suggestions.size()) {
        m_lineEdit->setText(m_suggestions[index].first);
        emit suggestionClicked(m_suggestions[index].first, m_suggestions[index].second);
    }
    hideSuggestions();
}

void ElaSuggestBox::showSuggestions()
{
    if (m_suggestionList->count() > 0) {
        QPoint pos = m_lineEdit->mapToGlobal(QPoint(0, m_lineEdit->height()));
        m_suggestionList->setGeometry(pos.x(), pos.y(), m_lineEdit->width(), 
            qMin(200, m_suggestionList->count() * 30 + 4));
        m_suggestionList->show();
    }
}

void ElaSuggestBox::hideSuggestions()
{
    m_suggestionList->hide();
}

void ElaSuggestBox::updateSuggestions(const QString& text)
{
    m_suggestionList->clear();
    if (text.isEmpty()) {
        hideSuggestions();
        return;
    }
    
    for (int i = 0; i < m_suggestions.size(); i++) {
        if (m_suggestions[i].first.contains(text, Qt::CaseInsensitive)) {
            QListWidgetItem* item = new QListWidgetItem(m_suggestions[i].first);
            if (m_suggestionIcons[i] != ElaIconType::None) {
                item->setIcon(ElaIcon::getIcon(m_suggestionIcons[i]));
            }
            m_suggestionList->addItem(item);
        }
    }
    
    if (m_suggestionList->count() > 0) {
        showSuggestions();
    } else {
        hideSuggestions();
    }
}

// ==================== ElaBreadcrumbBar ====================
ElaBreadcrumbBar::ElaBreadcrumbBar(QWidget* parent)
    : QWidget(parent)
    , m_hoveredIndex(-1)
{
    setFixedHeight(30);
    setMouseTracking(true);
}

void ElaBreadcrumbBar::appendBreadcrumb(const QString& text)
{
    m_breadcrumbs.append(text);
    updateLayout();
    update();
}

void ElaBreadcrumbBar::removeBreadcrumb(const QString& text)
{
    m_breadcrumbs.removeAll(text);
    updateLayout();
    update();
}

void ElaBreadcrumbBar::clearBreadcrumbs()
{
    m_breadcrumbs.clear();
    updateLayout();
    update();
}

void ElaBreadcrumbBar::setBreadcrumbList(const QStringList& breadcrumbs)
{
    m_breadcrumbs = breadcrumbs;
    updateLayout();
    update();
}

void ElaBreadcrumbBar::updateLayout()
{
    m_breadcrumbRects.clear();
    int x = 5;
    QFontMetrics fm(font());
    for (int i = 0; i < m_breadcrumbs.size(); i++) {
        int w = fm.horizontalAdvance(m_breadcrumbs[i]) + 20;
        m_breadcrumbRects.append(QRect(x, 0, w, height()));
        x += w + 15; // 包含分隔符空间
    }
}

void ElaBreadcrumbBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    
    QFontMetrics fm(font());
    
    for (int i = 0; i < m_breadcrumbs.size(); i++) {
        QRect rect = m_breadcrumbRects.value(i);
        
        // 背景（悬停时）
        if (i == m_hoveredIndex) {
            painter.setBrush(eTheme->hoverColor());
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(rect, 4, 4);
        }
        
        // 文字
        QColor textColor = (i == m_breadcrumbs.size() - 1) ? 
            eTheme->textColor() : eTheme->primaryColor();
        painter.setPen(textColor);
        painter.drawText(rect, Qt::AlignCenter, m_breadcrumbs[i]);
        
        // 分隔符
        if (i < m_breadcrumbs.size() - 1) {
            painter.setPen(eTheme->textSecondaryColor());
            int sepX = rect.right() + 5;
            painter.drawText(QRect(sepX, 0, 15, height()), Qt::AlignCenter, ">");
        }
    }
}

void ElaBreadcrumbBar::mousePressEvent(QMouseEvent* event)
{
    for (int i = 0; i < m_breadcrumbRects.size(); i++) {
        if (m_breadcrumbRects[i].contains(event->pos())) {
            emit breadcrumbClicked(m_breadcrumbs[i], i);
            break;
        }
    }
    QWidget::mousePressEvent(event);
}

void ElaBreadcrumbBar::mouseMoveEvent(QMouseEvent* event)
{
    int newHover = -1;
    for (int i = 0; i < m_breadcrumbRects.size(); i++) {
        if (m_breadcrumbRects[i].contains(event->pos())) {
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

void ElaBreadcrumbBar::leaveEvent(QEvent* event)
{
    m_hoveredIndex = -1;
    update();
    QWidget::leaveEvent(event);
}

// ==================== ElaToolBar ====================
ElaToolBar::ElaToolBar(QWidget* parent)
    : QToolBar(parent)
{
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaToolBar::updateStyle);
    updateStyle();
}

ElaToolBar::ElaToolBar(const QString& title, QWidget* parent)
    : QToolBar(title, parent)
{
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaToolBar::updateStyle);
    updateStyle();
}

void ElaToolBar::updateStyle()
{
    QString bg = eTheme->isDarkMode() ? "#2D2D2D" : "#F9F9F9";
    QString border = eTheme->borderColor().name();
    setStyleSheet(QString("QToolBar { background: %1; border-bottom: 1px solid %2; spacing: 5px; }").arg(bg, border));
}

void ElaToolBar::paintEvent(QPaintEvent* event)
{
    QToolBar::paintEvent(event);
}
