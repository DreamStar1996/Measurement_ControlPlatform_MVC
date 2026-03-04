#ifndef CABINET_PROJECTAPPLICATION_H
#define CABINET_PROJECTAPPLICATION_H

#include <QDialog>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "ElaTheme.h"
#include "ElaWidgets.h"

/**
 * 应用项目对话框 (YingX)
 * 字段：序号,项目,项目编号,项目描述,备注
 */
class Cabinet_ProjectApplication : public QDialog
{
    Q_OBJECT

public:
    explicit Cabinet_ProjectApplication(const QString &productId, const QString &productName, QWidget *parent = nullptr);
    ~Cabinet_ProjectApplication();
    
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

#endif // CABINET_PROJECTAPPLICATION_H
