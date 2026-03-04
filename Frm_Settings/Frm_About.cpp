#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "Frm_About.h"
#include <QPainter>
#include <QPixmap>
#include <QGraphicsDropShadowEffect>

Frm_About::Frm_About(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("关于"));
    setFixedSize(420, 480);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    
    setupUI();
    updateTheme();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Frm_About::updateTheme);
}

Frm_About::~Frm_About()
{
}

void Frm_About::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(16);
    mainLayout->setAlignment(Qt::AlignCenter);
    
    // Logo
    m_logoLabel = new QLabel();
    m_logoLabel->setFixedSize(80, 80);
    m_logoLabel->setAlignment(Qt::AlignCenter);
    
    // 绘制Logo
    QPixmap logoPm(80, 80);
    logoPm.fill(Qt::transparent);
    QPainter painter(&logoPm);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 外圆
    painter.setBrush(eTheme->primaryColor());
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(0, 0, 80, 80);
    
    // 内部图案
    painter.setPen(QPen(Qt::white, 3));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(20, 20, 40, 40);
    painter.drawLine(40, 15, 40, 30);
    painter.drawLine(40, 50, 40, 65);
    painter.drawLine(15, 40, 30, 40);
    painter.drawLine(50, 40, 65, 40);
    
    m_logoLabel->setPixmap(logoPm);
    mainLayout->addWidget(m_logoLabel, 0, Qt::AlignCenter);
    
    // 标题
    m_titleLabel = new QLabel(QStringLiteral("测控系统管理平台"));
    m_titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_titleLabel);
    
    // 版本
    m_versionLabel = new QLabel(QStringLiteral("版本 1.0.0"));
    m_versionLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_versionLabel);
    
    mainLayout->addSpacing(10);
    
    // 分隔线
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFixedHeight(1);
    mainLayout->addWidget(line);
    
    mainLayout->addSpacing(10);
    
    // 描述
    m_descLabel = new QLabel(QStringLiteral(
        "本系统用于测控设备的统一管理与监控，\n"
        "集成项目管理、设备管理、数据分析等功能，\n"
        "提供高效的测控解决方案。\n\n"
        "主要功能：\n"
        "• 项目全生命周期管理\n"
        "• 设备状态实时监控\n"
        "• 数据采集与分析\n"
        "• 报表生成与导出"
    ));
    m_descLabel->setAlignment(Qt::AlignLeft);
    m_descLabel->setWordWrap(true);
    mainLayout->addWidget(m_descLabel);
    
    mainLayout->addSpacing(10);
    
    // 分隔线
    QFrame *line2 = new QFrame();
    line2->setFrameShape(QFrame::HLine);
    line2->setFixedHeight(1);
    mainLayout->addWidget(line2);
    
    mainLayout->addSpacing(10);
    
    // 作者信息
    m_authorLabel = new QLabel(QStringLiteral(
        "开发单位：庆安航空电子有限公司\n"
        "开发部门：测控部"
    ));
    m_authorLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_authorLabel);
    
    // 版权信息
    m_copyrightLabel = new QLabel(QStringLiteral("Copyright © 2024 QAAE. All rights reserved."));
    m_copyrightLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_copyrightLabel);
    
    mainLayout->addStretch();
    
    // 关闭按钮
    m_closeBtn = new QPushButton(QStringLiteral("确定"));
    m_closeBtn->setFixedSize(100, 36);
    connect(m_closeBtn, &QPushButton::clicked, this, &Frm_About::accept);
    mainLayout->addWidget(m_closeBtn, 0, Qt::AlignCenter);
}

void Frm_About::updateTheme()
{
    bool isDark = eTheme->isDarkMode();
    
    setStyleSheet(QString("QDialog { background: %1; }").arg(isDark ? "#1A1A1A" : "#FFFFFF"));
    
    m_titleLabel->setStyleSheet(QString(
        "font-size: 20px; font-weight: bold; color: %1;"
    ).arg(isDark ? "#FFFFFF" : "#1A1A1A"));
    
    m_versionLabel->setStyleSheet(QString(
        "font-size: 14px; color: %1;"
    ).arg(isDark ? "#9CA3AF" : "#6B7280"));
    
    m_descLabel->setStyleSheet(QString(
        "font-size: 13px; color: %1; line-height: 1.6;"
    ).arg(isDark ? "#D1D5DB" : "#4B5563"));
    
    m_authorLabel->setStyleSheet(QString(
        "font-size: 12px; color: %1;"
    ).arg(isDark ? "#9CA3AF" : "#6B7280"));
    
    m_copyrightLabel->setStyleSheet(QString(
        "font-size: 11px; color: %1;"
    ).arg(isDark ? "#6B7280" : "#9CA3AF"));
    
    // 分隔线样式
    for (QFrame *line : findChildren<QFrame*>()) {
        if (line->frameShape() == QFrame::HLine) {
            line->setStyleSheet(QString("background: %1;").arg(isDark ? "#3A3A3A" : "#E5E7EB"));
        }
    }
    
    // 关闭按钮样式
    m_closeBtn->setStyleSheet(QString(
        "QPushButton { background: %1; color: white; border: none; border-radius: 6px; font-size: 14px; }"
        "QPushButton:hover { background: %2; }"
    ).arg(eTheme->primaryColor().name())
     .arg(eTheme->primaryColor().darker(110).name()));
    
    // 重新绘制Logo
    QPixmap logoPm(80, 80);
    logoPm.fill(Qt::transparent);
    QPainter painter(&logoPm);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(eTheme->primaryColor());
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(0, 0, 80, 80);
    painter.setPen(QPen(Qt::white, 3));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(20, 20, 40, 40);
    painter.drawLine(40, 15, 40, 30);
    painter.drawLine(40, 50, 40, 65);
    painter.drawLine(15, 40, 30, 40);
    painter.drawLine(50, 40, 65, 40);
    m_logoLabel->setPixmap(logoPm);
}
