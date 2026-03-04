#if defined(_MSC_VER) && (_MSC_VER >= 1600)
#pragma execution_character_set("utf-8")
#endif

#include "NavPage.h"
#include <QButtonGroup>

NavPage::NavPage(QWidget *parent)
    : QWidget(parent)
    , m_showStyle(true)
    , m_showGoPage(true)
    , m_isDark(false)
    , m_pageButtonCount(5)
    , m_layout(nullptr)
    , m_labInfo(nullptr)
    , m_spinbox(nullptr)
    , m_btnGoPage(nullptr)
{
    initUI();
    initStyle();
}

void NavPage::initUI()
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(8, 8, 8, 8);
    m_layout->setSpacing(8);
    
    // 信息标签
    m_labInfo = new QLabel();
    m_labInfo->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_labInfo);
    
    m_layout->addStretch();
    
    // 首页/上页按钮
    QStringList moveNames = {"首页", "上页", "下页", "末页"};
    for (int i = 0; i < 4; ++i) {
        QPushButton *btn = new QPushButton(moveNames[i]);
        btn->setFixedSize(60, 32);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setObjectName(QString("move%1").arg(i));
        m_btnMove << btn;
    }
    
    // 添加首页、上页
    m_layout->addWidget(m_btnMove[0]);
    m_layout->addWidget(m_btnMove[1]);
    
    // 页码按钮组
    QButtonGroup *btnGroup = new QButtonGroup(this);
    for (int i = 1; i <= m_pageButtonCount; ++i) {
        QPushButton *btn = new QPushButton(QString::number(i));
        btn->setFixedSize(36, 32);
        btn->setCheckable(true);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setObjectName(QString("page%1").arg(i));
        connect(btn, &QPushButton::clicked, this, &NavPage::onBtnClicked);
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
    
    // 页码输入框
    m_spinbox = new QSpinBox();
    m_spinbox->setRange(1, 1);
    m_spinbox->setFixedSize(70, 32);
    m_spinbox->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_spinbox);
    
    // 跳转按钮
    m_btnGoPage = new QPushButton("跳转");
    m_btnGoPage->setFixedSize(60, 32);
    m_btnGoPage->setCursor(Qt::PointingHandCursor);
    connect(m_btnGoPage, &QPushButton::clicked, this, &NavPage::onBtnClicked);
    m_layout->addWidget(m_btnGoPage);
    
    m_layout->addStretch();
    
    // 汇总所有按钮
    m_btnAll << m_btnMove << m_btnPage << m_btnGoPage;
}

void NavPage::initStyle()
{
    updateTheme(m_isDark);
}

void NavPage::updateTheme(bool isDark)
{
    m_isDark = isDark;
    
    QString bgColor = isDark ? "#2D2D2D" : "#F5F5F5";
    QString textColor = isDark ? "#E5E7EB" : "#374151";
    QString hoverBg = isDark ? "#3D3D3D" : "#E5E7EB";
    QString checkedBg = "#3b82f6";
    QString borderColor = isDark ? "#4B5563" : "#D1D5DB";
    
    // 按钮样式
    QString btnStyle = QString(
        "QPushButton { background: %1; color: %2; border: 1px solid %3; border-radius: 6px; font-size: 13px; }"
        "QPushButton:hover { background: %4; }"
        "QPushButton:checked { background: %5; color: white; border-color: %5; }"
        "QPushButton:disabled { color: %6; }"
    ).arg(bgColor).arg(textColor).arg(borderColor).arg(hoverBg).arg(checkedBg)
     .arg(isDark ? "#6B7280" : "#9CA3AF");
    
    for (QPushButton *btn : m_btnAll) {
        btn->setStyleSheet(btnStyle);
    }
    
    // 输入框样式
    m_spinbox->setStyleSheet(QString(
        "QSpinBox { background: %1; color: %2; border: 1px solid %3; border-radius: 6px; padding: 2px 8px; }"
        "QSpinBox::up-button, QSpinBox::down-button { width: 16px; }"
    ).arg(bgColor).arg(textColor).arg(borderColor));
    
    // 信息标签
    m_labInfo->setStyleSheet(QString("color: %1;").arg(isDark ? "#9CA3AF" : "#6B7280"));
}

void NavPage::onBtnClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (btn == m_btnGoPage) {
        emit selectPage(m_spinbox->value());
    } else {
        emit selectPage(btn->text().toInt());
    }
}

void NavPage::receivePage(quint32 pageCurrent, quint32 pageCount, quint32 resultCount, quint32 resultCurrent)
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
    for (QPushButton *btn : m_btnPage) {
        if (btn->text().toInt() == (int)pageCurrent) {
            btn->setChecked(true);
            break;
        }
    }
    
    // 更新信息
    m_labInfo->setText(QString("第 %1/%2 页  共 %3 条").arg(pageCurrent).arg(pageCount).arg(resultCount));
}

void NavPage::setShowStyle(bool show)
{
    m_showStyle = show;
    if (m_showStyle) {
        initStyle();
    } else {
        setStyleSheet("");
    }
}

void NavPage::setShowGoPage(bool show)
{
    m_showGoPage = show;
    m_spinbox->setVisible(show);
    m_btnGoPage->setVisible(show);
}

void NavPage::setPageButtonCount(int count)
{
    m_pageButtonCount = count;
}
