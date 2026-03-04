#ifndef CABINET_CHANGERECORD_H
#define CABINET_CHANGERECORD_H

#include <QDialog>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "ElaTheme.h"
#include "ElaWidgets.h"

/**
 * 更改记录对话框 (cabinet_change_record_table)
 * SQL字段：version, change_date, change_content, change_reason, operator, remarks
 * 显示字段：序号,版本号,更改日期,更改内容,更改原因,操作人,备注
 */
class Cabinet_ChangeRecord : public QDialog
{
    Q_OBJECT

public:
    explicit Cabinet_ChangeRecord(const QString &productId, const QString &productName, QWidget *parent = nullptr);
    ~Cabinet_ChangeRecord();
    
    void setDatabase(QSqlDatabase database);

private slots:
    void onThemeChanged(ElaThemeType::ThemeMode mode);
    void onAddClicked();
    void onDeleteClicked();
    void onSaveClicked();
    void onCloseClicked();

private:
    QVBoxLayout *mainLayout;
    ElaText *titleLabel;
    ElaTableView *tableView;
    QStandardItemModel *model;
    
    QHBoxLayout *buttonLayout;
    ElaPushButton *addButton;
    ElaPushButton *deleteButton;
    ElaPushButton *saveButton;
    ElaPushButton *closeButton;
    
    QSqlDatabase db;
    QString m_productId;
    QString m_productName;
    
    void setupUI();
    void applyElaStyle();
    void loadDataFromDatabase();
    bool saveDataToDatabase();
};

#endif // CABINET_CHANGERECORD_H
