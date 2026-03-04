#ifndef NAVPAGE_H
#define NAVPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QHBoxLayout>

/**
 * @class NavPage
 * @brief 分页导航组件
 * 
 * 功能：
 * - 首页/上页/下页/末页按钮
 * - 页码按钮组
 * - 跳转页码功能
 */
class NavPage : public QWidget
{
    Q_OBJECT

public:
    explicit NavPage(QWidget *parent = nullptr);
    
    // 获取组件
    QLabel* getLabInfo() { return m_labInfo; }
    QList<QPushButton*> getBtnAll() { return m_btnAll; }
    
    // 设置属性
    void setShowStyle(bool show);
    void setShowGoPage(bool show);
    void setPageButtonCount(int count);
    
    // 主题更新
    void updateTheme(bool isDark);

signals:
    void selectPage(int page);

public slots:
    void receivePage(quint32 pageCurrent, quint32 pageCount, quint32 resultCount, quint32 resultCurrent);

private slots:
    void onBtnClicked();

private:
    void initUI();
    void initStyle();
    
    bool m_showStyle;
    bool m_showGoPage;
    bool m_isDark;
    int m_pageButtonCount;
    
    QHBoxLayout *m_layout;
    QLabel *m_labInfo;
    QSpinBox *m_spinbox;
    QPushButton *m_btnGoPage;
    
    QList<QPushButton*> m_btnMove;   // 首页/上页/下页/末页
    QList<QPushButton*> m_btnPage;   // 页码按钮
    QList<QPushButton*> m_btnAll;    // 所有按钮
};

#endif // NAVPAGE_H
