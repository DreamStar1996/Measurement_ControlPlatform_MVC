#ifndef CABINET_PRODUCTCOMPOSITION_H
#define CABINET_PRODUCTCOMPOSITION_H

#include <QDialog>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "ElaTheme.h"
#include "ElaWidgets.h"

/**
 * 产品组成对话框 (ChanZ)
 * 字段：序号,产品配件,生产厂家,产品编号,备注
 */
class Cabinet_ProductComposition : public QDialog
{
    Q_OBJECT

public:
    explicit Cabinet_ProductComposition(const QString &productId, const QString &productName, QWidget *parent = nullptr);
    ~Cabinet_ProductComposition();
    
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

#endif // CABINET_PRODUCTCOMPOSITION_H
