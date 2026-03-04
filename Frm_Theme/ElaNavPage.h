#ifndef ELANAVPAGE_H
#define ELANAVPAGE_H

#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>

class ElaPushButton;
class ElaSpinBox;

/**
 * @class ElaNavPage
 * @brief 分页导航组件
 * 
 * 功能：
 * - 首页/上页/下页/末页按钮
 * - 页码按钮组
 * - 跳转页码功能
 */
class ElaNavPage : public QWidget
{
    Q_OBJECT

public:
    explicit ElaNavPage(QWidget *parent = nullptr);
    
    // 获取组件
    QLabel* getLabInfo() { return m_labInfo; }
    QList<ElaPushButton*> getBtnMove() { return m_btnMove; }
    QList<ElaPushButton*> getBtnPage() { return m_btnPage; }
    
    // 设置属性
    void setShowGoPage(bool show);
    void setPageButtonCount(int count);

signals:
    void selectPage(int page);

public slots:
    void receivePage(quint32 pageCurrent, quint32 pageCount, quint32 resultCount, quint32 resultCurrent);
    void updateTheme();

private slots:
    void onBtnClicked();
    void onPageBtnClicked();

private:
    void initUI();
    
    bool m_showGoPage;
    int m_pageButtonCount;
    
    QHBoxLayout *m_layout;
    QLabel *m_labInfo;
    ElaSpinBox *m_spinbox;
    ElaPushButton *m_btnGoPage;
    
    QList<ElaPushButton*> m_btnMove;   // 首页/上页/下页/末页
    QList<ElaPushButton*> m_btnPage;   // 页码按钮
};

#endif // ELANAVPAGE_H
