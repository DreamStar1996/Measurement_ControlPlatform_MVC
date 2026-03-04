#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "ElaMessageBar.h"
#include "ElaTheme.h"

#include <QApplication>
#include <QPainter>
#include <QPainterPath>
#include <QHBoxLayout>
#include <QResizeEvent>
#include <QGraphicsOpacityEffect>

// 静态成员初始化
int ElaMessageBar::s_defaultDisplayMsec = 3000;

ElaMessageBar::ElaMessageBar(ElaMessageBarType::PositionPolicy policy, ElaMessageBarType::MessageMode mode,
                             const QString &title, const QString &text, int displayMsec, QWidget* parent)
    : QWidget(parent), m_policy(policy), m_mode(mode), m_title(title), m_text(text),
      m_opacity(0), m_progress(1.0), m_displayMsec(displayMsec), m_isClosing(false), m_progressAnim(nullptr)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);
    setFixedHeight(64);  // 增加高度以容纳进度条
    setMinimumWidth(350);
    setMaximumWidth(500);
    
    // 计算宽度
    QFontMetrics fm(font());
    int textWidth = fm.horizontalAdvance(title + "  " + text) + 120;
    setFixedWidth(qBound(350, textWidth, 500));
    
    // 关闭按钮 - 使用简单文本
    m_closeBtn = new QPushButton("X", this);
    m_closeBtn->setFixedSize(28, 28);
    m_closeBtn->setCursor(Qt::PointingHandCursor);
    m_closeBtn->setStyleSheet(
        "QPushButton { background: transparent; border: none; font-size: 14px; font-weight: bold; color: #666; font-family: Arial; }"
        "QPushButton:hover { background: rgba(0,0,0,0.1); border-radius: 4px; }");
    connect(m_closeBtn, &QPushButton::clicked, this, &ElaMessageBar::closeAnimation);
    
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 12, 8);  // 底部留出进度条空间
    layout->addStretch();
    layout->addWidget(m_closeBtn);
    
    parent->installEventFilter(this);
    
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, &ElaMessageBar::closeAnimation);
    
    startAnimation();
}

ElaMessageBar::~ElaMessageBar()
{
}

void ElaMessageBar::startAnimation()
{
    // 计算初始和目标位置
    QWidget *parent = parentWidget();
    int targetY = 0;
    int startY = 0;
    int targetX = 0;
    
    switch (m_policy) {
    case ElaMessageBarType::Top:
        targetX = parent->width() / 2 - width() / 2;
        targetY = 20;
        startY = -height();
        break;
    case ElaMessageBarType::TopLeft:
        targetX = 20;
        targetY = 20;
        startY = -height();
        break;
    case ElaMessageBarType::TopRight:
        targetX = parent->width() - width() - 20;
        targetY = 20;
        startY = -height();
        break;
    case ElaMessageBarType::Bottom:
        targetX = parent->width() / 2 - width() / 2;
        targetY = parent->height() - height() - 20;
        startY = parent->height();
        break;
    case ElaMessageBarType::BottomLeft:
        targetX = 20;
        targetY = parent->height() - height() - 20;
        startY = parent->height();
        break;
    case ElaMessageBarType::BottomRight:
        targetX = parent->width() - width() - 20;
        targetY = parent->height() - height() - 20;
        startY = parent->height();
        break;
    }
    
    move(targetX, startY);
    show();
    
    // 位置动画
    QPropertyAnimation *posAnim = new QPropertyAnimation(this, "pos");
    posAnim->setDuration(300);
    posAnim->setStartValue(QPoint(targetX, startY));
    posAnim->setEndValue(QPoint(targetX, targetY));
    posAnim->setEasingCurve(QEasingCurve::OutCubic);
    posAnim->start(QAbstractAnimation::DeleteWhenStopped);
    
    // 透明度动画
    QPropertyAnimation *opacityAnim = new QPropertyAnimation(this, "opacity");
    opacityAnim->setDuration(300);
    opacityAnim->setStartValue(0.0);
    opacityAnim->setEndValue(1.0);
    opacityAnim->start(QAbstractAnimation::DeleteWhenStopped);
    
    // 进度条动画 (1.0 -> 0.0)
    m_progressAnim = new QPropertyAnimation(this, "progress");
    m_progressAnim->setDuration(m_displayMsec);
    m_progressAnim->setStartValue(1.0);
    m_progressAnim->setEndValue(0.0);
    m_progressAnim->setEasingCurve(QEasingCurve::Linear);
    connect(m_progressAnim, &QPropertyAnimation::finished, this, &ElaMessageBar::closeAnimation);
    m_progressAnim->start(QAbstractAnimation::DeleteWhenStopped);
}

void ElaMessageBar::closeAnimation()
{
    if (m_isClosing) return;
    m_isClosing = true;
    m_timer->stop();
    
    // 停止进度条动画
    if (m_progressAnim && m_progressAnim->state() == QAbstractAnimation::Running) {
        m_progressAnim->stop();
    }
    
    QPropertyAnimation *opacityAnim = new QPropertyAnimation(this, "opacity");
    opacityAnim->setDuration(200);
    opacityAnim->setStartValue(1.0);
    opacityAnim->setEndValue(0.0);
    connect(opacityAnim, &QPropertyAnimation::finished, this, &QWidget::close);
    opacityAnim->start(QAbstractAnimation::DeleteWhenStopped);
}

void ElaMessageBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);
    painter.setOpacity(m_opacity);
    
    bool isDark = eTheme->isDarkMode();
    QColor bgColor, borderColor, iconBgColor, titleColor, textColor, progressColor;
    
    switch (m_mode) {
    case ElaMessageBarType::Success:
        bgColor = isDark ? QColor(0x1F, 0x3D, 0x2A) : QColor(0xDF, 0xF6, 0xDD);
        borderColor = isDark ? QColor(0x2E, 0x7D, 0x32) : QColor(0x4C, 0xAF, 0x50);
        iconBgColor = QColor(0x4C, 0xAF, 0x50);
        titleColor = isDark ? QColor(0xA5, 0xD6, 0xA7) : QColor(0x2E, 0x7D, 0x32);
        textColor = isDark ? QColor(0xC8, 0xE6, 0xC9) : QColor(0x1B, 0x5E, 0x20);
        progressColor = QColor(0x4C, 0xAF, 0x50);
        break;
    case ElaMessageBarType::Warning:
        bgColor = isDark ? QColor(0x3D, 0x2E, 0x1A) : QColor(0xFF, 0xF3, 0xCD);
        borderColor = isDark ? QColor(0xF5, 0x7C, 0x00) : QColor(0xFF, 0xA0, 0x00);
        iconBgColor = QColor(0xFF, 0xA0, 0x00);
        titleColor = isDark ? QColor(0xFF, 0xCC, 0x80) : QColor(0xE6, 0x5C, 0x00);
        textColor = isDark ? QColor(0xFF, 0xE0, 0xB2) : QColor(0x8D, 0x6E, 0x00);
        progressColor = QColor(0xFF, 0xA0, 0x00);
        break;
    case ElaMessageBarType::Information:
        bgColor = isDark ? QColor(0x1A, 0x2E, 0x3D) : QColor(0xE3, 0xF2, 0xFD);
        borderColor = isDark ? QColor(0x19, 0x76, 0xD2) : QColor(0x21, 0x96, 0xF3);
        iconBgColor = QColor(0x21, 0x96, 0xF3);
        titleColor = isDark ? QColor(0x90, 0xCA, 0xF9) : QColor(0x15, 0x65, 0xC0);
        textColor = isDark ? QColor(0xBB, 0xDE, 0xFB) : QColor(0x0D, 0x47, 0xA1);
        progressColor = QColor(0x21, 0x96, 0xF3);
        break;
    case ElaMessageBarType::Error:
        bgColor = isDark ? QColor(0x3D, 0x1A, 0x1A) : QColor(0xFD, 0xED, 0xED);
        borderColor = isDark ? QColor(0xD3, 0x2F, 0x2F) : QColor(0xF4, 0x43, 0x36);
        iconBgColor = QColor(0xF4, 0x43, 0x36);
        titleColor = isDark ? QColor(0xEF, 0x9A, 0x9A) : QColor(0xC6, 0x28, 0x28);
        textColor = isDark ? QColor(0xFF, 0xCD, 0xD2) : QColor(0xB7, 0x1C, 0x1C);
        progressColor = QColor(0xF4, 0x43, 0x36);
        break;
    }
    
    // 绘制阴影
    QPainterPath shadowPath;
    shadowPath.addRoundedRect(rect().adjusted(4, 4, -4, -4), 10, 10);
    painter.fillPath(shadowPath.translated(0, 2), QColor(0, 0, 0, 30));
    
    // 绘制背景
    QPainterPath bgPath;
    bgPath.addRoundedRect(rect().adjusted(4, 4, -4, -4), 10, 10);
    painter.fillPath(bgPath, bgColor);
    
    // 绘制左边框
    painter.setPen(QPen(borderColor, 4));
    painter.drawLine(8, 14, 8, height() - 18);
    
    // 绘制图标背景圆
    int iconX = 20;
    int iconY = (height() - 8)/2 - 14;  // 调整图标位置
    int iconSize = 28;
    painter.setBrush(iconBgColor);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(iconX, iconY, iconSize, iconSize);
    
    // 使用几何图形绘制图标（兼容Win7，不依赖字体）
    int cx = iconX + iconSize / 2;
    int cy = iconY + iconSize / 2;
    painter.setPen(QPen(Qt::white, 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);
    
    switch (m_mode) {
    case ElaMessageBarType::Success:
        // 绘制勾号 ✓
        {
            QPainterPath checkPath;
            checkPath.moveTo(cx - 6, cy);
            checkPath.lineTo(cx - 2, cy + 5);
            checkPath.lineTo(cx + 7, cy - 5);
            painter.drawPath(checkPath);
        }
        break;
    case ElaMessageBarType::Warning:
        // 绘制感叹号 !
        painter.drawLine(cx, cy - 6, cx, cy + 1);
        painter.setBrush(Qt::white);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(cx - 2, cy + 4, 4, 4);
        break;
    case ElaMessageBarType::Information:
        // 绘制 i 符号
        painter.setBrush(Qt::white);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(cx - 2, cy - 8, 4, 4);
        painter.setPen(QPen(Qt::white, 2.5));
        painter.drawLine(cx, cy - 2, cx, cy + 7);
        break;
    case ElaMessageBarType::Error:
        // 绘制 X
        painter.drawLine(cx - 5, cy - 5, cx + 5, cy + 5);
        painter.drawLine(cx + 5, cy - 5, cx - 5, cy + 5);
        break;
    }
    
    // 绘制标题
    painter.setPen(titleColor);
    QFont titleFont("Microsoft YaHei", 11);
    titleFont.setBold(true);
    painter.setFont(titleFont);
    int titleWidth = painter.fontMetrics().horizontalAdvance(m_title);
    painter.drawText(QRect(58, 0, titleWidth + 10, height() - 8), Qt::AlignVCenter, m_title);
    
    // 绘制文本
    painter.setPen(textColor);
    QFont textFont("Microsoft YaHei", 10);
    painter.setFont(textFont);
    painter.drawText(QRect(58 + titleWidth + 12, 0, width() - 58 - titleWidth - 60, height() - 8), 
                     Qt::AlignVCenter | Qt::TextWordWrap, m_text);
    
    // ==================== 绘制底部进度条 ====================
    int progressBarHeight = 4;
    int progressBarY = height() - progressBarHeight - 4;
    int progressBarLeft = 8;
    int progressBarRight = width() - 8;
    int progressBarWidth = progressBarRight - progressBarLeft;
    
    // 进度条背景
    QColor progressBgColor = isDark ? QColor(0, 0, 0, 40) : QColor(0, 0, 0, 20);
    painter.setPen(Qt::NoPen);
    painter.setBrush(progressBgColor);
    painter.drawRoundedRect(progressBarLeft, progressBarY, progressBarWidth, progressBarHeight, 2, 2);
    
    // 进度条前景（从右向左减少）
    int progressWidth = static_cast<int>(progressBarWidth * m_progress);
    if (progressWidth > 0) {
        painter.setBrush(progressColor);
        painter.drawRoundedRect(progressBarLeft, progressBarY, progressWidth, progressBarHeight, 2, 2);
    }
}

bool ElaMessageBar::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == parentWidget() && event->type() == QEvent::Resize) {
        QResizeEvent* resizeEvent = static_cast<QResizeEvent*>(event);
        QWidget *parent = parentWidget();
        
        switch (m_policy) {
        case ElaMessageBarType::Top:
            move(parent->width() / 2 - width() / 2, y());
            break;
        case ElaMessageBarType::TopRight:
            move(parent->width() - width() - 20, y());
            break;
        case ElaMessageBarType::Bottom:
            move(parent->width() / 2 - width() / 2, parent->height() - height() - 20);
            break;
        case ElaMessageBarType::BottomLeft:
            move(20, parent->height() - height() - 20);
            break;
        case ElaMessageBarType::BottomRight:
            move(parent->width() - width() - 20, parent->height() - height() - 20);
            break;
        default:
            break;
        }
    }
    return QWidget::eventFilter(watched, event);
}

void ElaMessageBar::success(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    if (!parent) {
        QList<QWidget*> widgetList = QApplication::topLevelWidgets();
        for (auto widget : widgetList) {
            if (widget->isWindow() && widget->isVisible()) {
                parent = widget;
                break;
            }
        }
        if (!parent) return;
    }
    // 如果displayMsec <= 0，使用默认值
    int actualMsec = (displayMsec <= 0) ? s_defaultDisplayMsec : displayMsec;
    new ElaMessageBar(policy, ElaMessageBarType::Success, title, text, actualMsec, parent);
}

void ElaMessageBar::warning(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    if (!parent) {
        QList<QWidget*> widgetList = QApplication::topLevelWidgets();
        for (auto widget : widgetList) {
            if (widget->isWindow() && widget->isVisible()) {
                parent = widget;
                break;
            }
        }
        if (!parent) return;
    }
    int actualMsec = (displayMsec <= 0) ? s_defaultDisplayMsec : displayMsec;
    new ElaMessageBar(policy, ElaMessageBarType::Warning, title, text, actualMsec, parent);
}

void ElaMessageBar::information(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    if (!parent) {
        QList<QWidget*> widgetList = QApplication::topLevelWidgets();
        for (auto widget : widgetList) {
            if (widget->isWindow() && widget->isVisible()) {
                parent = widget;
                break;
            }
        }
        if (!parent) return;
    }
    int actualMsec = (displayMsec <= 0) ? s_defaultDisplayMsec : displayMsec;
    new ElaMessageBar(policy, ElaMessageBarType::Information, title, text, actualMsec, parent);
}

void ElaMessageBar::error(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    if (!parent) {
        QList<QWidget*> widgetList = QApplication::topLevelWidgets();
        for (auto widget : widgetList) {
            if (widget->isWindow() && widget->isVisible()) {
                parent = widget;
                break;
            }
        }
        if (!parent) return;
    }
    int actualMsec = (displayMsec <= 0) ? s_defaultDisplayMsec : displayMsec;
    new ElaMessageBar(policy, ElaMessageBarType::Error, title, text, actualMsec, parent);
}

// ==================== 数据库操作消息便捷方法 ====================
// 自动使用Top位置（正上方弹出）

void ElaMessageBar::dbSuccess(const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    success(ElaMessageBarType::Top, title, text, displayMsec, parent);
}

void ElaMessageBar::dbWarning(const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    warning(ElaMessageBarType::Top, title, text, displayMsec, parent);
}

void ElaMessageBar::dbInfo(const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    information(ElaMessageBarType::Top, title, text, displayMsec, parent);
}

void ElaMessageBar::dbError(const QString &title, const QString &text, int displayMsec, QWidget* parent)
{
    error(ElaMessageBarType::Top, title, text, displayMsec, parent);
}
