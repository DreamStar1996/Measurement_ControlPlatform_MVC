#ifndef FRM_DBPAGE_H
#define FRM_DBPAGE_H

#include <QWidget>
#include <QTableView>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QLineEdit>
#include <QFrame>
#include <QSqlDatabase>
#include <QSqlQueryModel>

class ElaNavPage;
class ElaComboBox;
class ElaPushButton;

/**
 * @class Frm_DBPage
 * @brief 数据库全查询页面
 */
class Frm_DBPage : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_DBPage(QWidget *parent = nullptr);
    ~Frm_DBPage();

private slots:
    void onConnectClicked();
    void onLoadDataClicked();
    void onTableChanged(int index);
    void onFieldChanged(int index);
    void onPageSelected(int page);
    void onFirstPage();
    void onPrevPage();
    void onNextPage();
    void onLastPage();
    void onExportClicked();
    void updateTheme();

private:
    void setupUI();
    void connectSignals();
    void loadTables();
    void loadFields(const QString &tableName);
    void queryData();
    
    bool m_isDark;
    bool m_isConnected;
    QString m_connName;
    
    int m_pageCurrent;
    int m_pageTotal;
    int m_recordsTotal;
    int m_recordsPerPage;
    QString m_currentTable;
    
    // 左侧
    QTableView *m_tableView;
    QSqlQueryModel *m_queryModel;
    ElaNavPage *m_navPage;
    
    // 右侧
    QFrame *m_configPanel;
    ElaComboBox *m_dbTypeCombo;
    QLineEdit *m_dbNameEdit;
    ElaPushButton *m_connectBtn;
    
    ElaComboBox *m_tableCombo;
    ElaComboBox *m_fieldCombo;
    QLineEdit *m_countFieldEdit;
    QLineEdit *m_orderSqlEdit;
    
    QLabel *m_timeLabel;
    QLabel *m_recordsLabel;
    QLabel *m_pagesLabel;
    
    ElaPushButton *m_loadBtn;
    ElaPushButton *m_exportBtn;
};

#endif // FRM_DBPAGE_H
