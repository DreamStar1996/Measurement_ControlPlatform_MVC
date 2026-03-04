#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "ElaNavPage.h"
#include "ElaWidgets.h"
#include "ElaTheme.h"
#include <QButtonGroup>

ElaNavPage::ElaNavPage(QWidget *parent)
    : QWidget(parent)
    , m_showGoPage(true)
    , m_pageButtonCount(5)
    , m_layout(nullptr)
    , m_labInfo(nullptr)
    , m_spinbox(nullptr)
    , m_btnGoPage(nullptr)
{
    initUI();
    updateTheme();
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaNavPage::updateTheme);
}

void ElaNavPage::initUI()
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(12, 8, 12, 8);
    m_layout->setSpacing(8);
    
    // 信息标签
    m_labInfo = new QLabel();
    m_labInfo->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_labInfo);
    
    m_layout->addStretch();
    
    // 首页/上页/下页/末页按钮
    QStringList moveNames = {
        QStringLiteral("首页"), 
        QStringLiteral("上页"), 
        QStringLiteral("下页"), 
        QStringLiteral("末页")
    };
    
    for (int i = 0; i < 4; ++i) {
        ElaPushButton *btn = new ElaPushButton(moveNames[i]);
        btn->setFixedSize(60, 32);
        btn->setObjectName(QString("move%1").arg(i));
        m_btnMove << btn;
    }
    
    // 添加首页、上页
    m_layout->addWidget(m_btnMove[0]);
    m_layout->addWidget(m_btnMove[1]);
    
    // 页码按钮组
    QButtonGroup *btnGroup = new QButtonGroup(this);
    for (int i = 1; i <= m_pageButtonCount; ++i) {
        ElaPushButton *btn = new ElaPushButton(QString::number(i));
        btn->setFixedSize(36, 32);
        btn->setCheckable(true);
        btn->setObjectName(QString("page%1").arg(i));
        connect(btn, &ElaPushButton::clicked, this, &ElaNavPage::onPageBtnClicked);
        btnGroup->addButton(btn);
        m_btnPage << btn;
        m_layout->addWidget(btn);
    }
    if (!m_btnPage.isEmpty()) {
        m_btnPage.first()->setChecked(true);
    }
    
    // 添加下页、末页
    m_layout->addWidget(m_btnMove[2]);
    m_layout->addWidget(m_btnMove[3]);
    
    // 页码输入框 - 使用ElaSpinBox
    m_spinbox = new ElaSpinBox();
    m_spinbox->setRange(1, 1);
    m_spinbox->setFixedSize(80, 32);
    m_spinbox->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_spinbox);
    
    // 跳转按钮
    m_btnGoPage = new ElaPushButton(QStringLiteral("跳转"));
    m_btnGoPage->setFixedSize(60, 32);
    connect(m_btnGoPage, &ElaPushButton::clicked, this, &ElaNavPage::onBtnClicked);
    m_layout->addWidget(m_btnGoPage);
    
    m_layout->addStretch();
}

void ElaNavPage::updateTheme()
{
    bool isDark = eTheme->isDarkMode();
    QString primary = eTheme->primaryColor().name();
    
    // 信息标签
    m_labInfo->setStyleSheet(QString("color: %1; font-size: 13px;")
        .arg(isDark ? "#9CA3AF" : "#6B7280"));
    
    // 普通按钮样式
    QString btnStyle = QString(
        "QPushButton { "
        "   background: %1; "
        "   color: %2; "
        "   border: 1px solid %3; "
        "   border-radius: 6px; "
        "   font-size: 13px; "
        "}"
        "QPushButton:hover { background: %4; }"
        "QPushButton:pressed { background: %5; }"
        "QPushButton:disabled { color: %6; background: %7; }"
    ).arg(isDark ? "#2D2D2D" : "#F5F5F5")      // bg
     .arg(isDark ? "#E5E7EB" : "#374151")      // text
     .arg(isDark ? "#4B5563" : "#D1D5DB")      // border
     .arg(isDark ? "#3D3D3D" : "#E5E7EB")      // hover
     .arg(isDark ? "#454545" : "#D1D5DB")      // pressed
     .arg(isDark ? "#6B7280" : "#9CA3AF")      // disabled text
     .arg(isDark ? "#252525" : "#F0F0F0");     // disabled bg
    
    // 页码按钮样式（可选中）
    QString pageBtnStyle = QString(
        "QPushButton { "
        "   background: %1; "
        "   color: %2; "
        "   border: 1px solid %3; "
        "   border-radius: 6px; "
        "   font-size: 13px; "
        "}"
        "QPushButton:hover { background: %4; border-color: %5; }"
        "QPushButton:checked { background: %5; color: white; border-color: %5; }"
    ).arg(isDark ? "#2D2D2D" : "#F5F5F5")
     .arg(isDark ? "#E5E7EB" : "#374151")
     .arg(isDark ? "#4B5563" : "#D1D5DB")
     .arg(isDark ? "#3D3D3D" : "#E5E7EB")
     .arg(primary);
    
    // 应用样式
    for (ElaPushButton *btn : m_btnMove) {
        btn->setStyleSheet(btnStyle);
    }
    for (ElaPushButton *btn : m_btnPage) {
        btn->setStyleSheet(pageBtnStyle);
    }
    m_btnGoPage->setStyleSheet(btnStyle);
}

void ElaNavPage::onBtnClicked()
{
    emit selectPage(m_spinbox->value());
}

void ElaNavPage::onPageBtnClicked()
{
    ElaPushButton *btn = qobject_cast<ElaPushButton*>(sender());
    if (btn) {
        emit selectPage(btn->text().toInt());
    }
}

void ElaNavPage::receivePage(quint32 pageCurrent, quint32 pageCount, quint32 resultCount, quint32 resultCurrent)
{
    Q_UNUSED(resultCurrent)
    
    // 设置页码范围
    m_spinbox->setRange(1, pageCount);
    
    // 根据页数显示/隐藏按钮
    for (int i = 0; i < m_pageButtonCount; ++i) {
        m_btnPage[i]->setVisible(i < (int)pageCount);
        m_btnPage[i]->setText(QString::number(i + 1));
    }
    
    // 计算页码偏移
    int offset = m_pageButtonCount / 2;
    if (m_pageButtonCount % 2 == 0) offset -= 1;
    
    if ((int)pageCount > m_pageButtonCount) {
        int pageMin = pageCurrent - offset;
        int pageMax = pageCurrent + offset;
        pageMin = pageMin < 1 ? 1 : pageMin;
        pageMax = pageMax > (int)pageCount ? pageCount : pageMax;
        
        while (pageMax - pageMin != (m_pageButtonCount - 1)) {
            if (pageMin == 1) break;
            pageMin--;
        }
        
        int pageTemp = pageMin;
        for (int i = 0; i < m_pageButtonCount; ++i) {
            m_btnPage[i]->setText(QString::number(pageTemp++));
        }
    }
    
    // 选中当前页
    for (ElaPushButton *btn : m_btnPage) {
        btn->setChecked(btn->text().toInt() == (int)pageCurrent);
    }
    
    // 更新信息
    m_labInfo->setText(QString("第 %1/%2 页  共 %3 条").arg(pageCurrent).arg(pageCount).arg(resultCount));
    
    // 更新按钮状态
    m_btnMove[0]->setEnabled(pageCurrent > 1);      // 首页
    m_btnMove[1]->setEnabled(pageCurrent > 1);      // 上页
    m_btnMove[2]->setEnabled(pageCurrent < pageCount);  // 下页
    m_btnMove[3]->setEnabled(pageCurrent < pageCount);  // 末页
}

void ElaNavPage::setShowGoPage(bool show)
{
    m_showGoPage = show;
    m_spinbox->setVisible(show);
    m_btnGoPage->setVisible(show);
}

void ElaNavPage::setPageButtonCount(int count)
{
    m_pageButtonCount = count;
}
