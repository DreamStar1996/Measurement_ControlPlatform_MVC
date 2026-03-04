#ifndef FRM_CABINET_H
#define FRM_CABINET_H

#include <QWidget>
#include <QStandardItemModel>
#include <QSqlDatabase>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTableView>
#include <QHeaderView>

// Ela组件
#include "ElaTheme.h"
#include "ElaWidgets.h"
#include "ElaDbDelegate.h"

// QXlsx头文件
#include "xlsxdocument.h"
#include "xlsxchartsheet.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"

/**
 * 机柜管理主界面
 * 主表字段：选择,序号,产品ID,机柜名称,作者,产品图片,定制公司,创建时间,机柜类型,产品组成,应用项目,产品详情,产品描述,操作
 */
class Frm_Cabinet : public QWidget
{
    Q_OBJECT

public:
    explicit Frm_Cabinet(QWidget *parent = nullptr);
    ~Frm_Cabinet();
    
    void setDatabase(QSqlDatabase database);

private slots:
    void initForm();
    void initData();
    void initDelegate();
    void onButtonClicked(int btnIndex, const QModelIndex &index);
    void onValueChanged(const QString &value);
    void onThemeChanged(ElaThemeType::ThemeMode mode);

    // 主功能槽函数
    void onSearchButtonClicked();
    void onResetButtonClicked();
    void onAddButtonClicked();
    void onDeleteButtonClicked();
    void onSelectAllClicked(bool checked);
    void onSubTableSearchClicked();
    void onSubTableResetClicked();
    void updateSubTableFields();

    // 导入导出槽函数
    void onImportExcelClicked();
    void onExportExcelClicked();
    void onDownloadTemplateClicked();

private:
    // ========== UI组件 ==========
    QVBoxLayout *mainLayout;
    
    // 主表检索区域
    QWidget *searchGroupWidget;
    ElaComboBox *searchConditionCombo;
    ElaLineEdit *searchKeywordEdit;
    ElaPushButton *searchButton;
    ElaPushButton *resetButton;
    
    // 子表关联检索区域
    QWidget *subTableSearchGroupWidget;
    ElaComboBox *subTableSearchTypeCombo;
    ElaComboBox *subTableFieldCombo;
    ElaLineEdit *subTableKeywordEdit;
    ElaPushButton *subTableSearchButton;
    ElaPushButton *subTableResetButton;
    ElaText *subTableHintLabel;
    
    // 表格区域（包含操作按钮）
    QWidget *tableSectionWidget;
    ElaPushButton *addButton;
    ElaPushButton *deleteButton;
    ElaPushButton *importButton;
    ElaPushButton *exportButton;
    ElaPushButton *downloadTemplateButton;
    ElaText *selectedCountLabel;
    ElaCheckBox *selectAllCheckBox;
    
    // 表格
    ElaTableView *tableView;
    
    // ========== 数据成员 ==========
    QStandardItemModel *model;
    QSqlDatabase db;
    QList<ElaDbDelegate*> delegates;

    // ========== 界面创建方法 ==========
    void setupUI();
    void setupSearchGroup();
    void setupSubTableSearchGroup();
    void setupTableSection();
    void applyElaStyle();

    // ========== 数据方法 ==========
    void loadDataFromDatabase();
    void loadDataFromDatabase(const QString &whereClause);
    QString findImageFromOtherLocations(const QString &productId, const QString &productName);
    void setItemAlignment(int row);

    // 主功能方法
    void deleteSelectedProducts();
    void refreshTable();
    QString buildSearchCondition();
    QString buildSubTableSearchCondition();
    int getSelectedCount();
    QList<QString> getSelectedProductIds();

    // 子表对话框
    void showCompositionDialog(const QString &productId, const QString &productName);
    void showProjectDialog(const QString &productId, const QString &productName);
    void showDetailDialog(const QString &productId, const QString &productName);

    // 辅助方法
    bool checkDatabaseConnection();
    void showErrorMessage(const QString &title, const QString &message);
    void showInfoMessage(const QString &title, const QString &message);

    // 导入导出方法
    bool importFromExcel(const QString &fileName);
    bool exportToExcel(const QString &fileName);
    bool createTemplateFile(const QString &fileName);

    // 导入子方法
    bool importMainTableData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount);
    bool importCompositionData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount);
    bool importProjectData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount);
    bool importDetailData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount);
    bool importChangeRecordData(QXlsx::Document &xlsx, QSqlQuery &query, int &importedCount);

    // 导出子方法
    void exportMainTableData(QXlsx::Document &xlsx, int &exportedCount);
    void exportCompositionData(QXlsx::Document &xlsx, int &exportedCount);
    void exportProjectData(QXlsx::Document &xlsx, int &exportedCount);
    void exportDetailData(QXlsx::Document &xlsx, int &exportedCount);
    void exportChangeRecordData(QXlsx::Document &xlsx, int &exportedCount);

    // 辅助方法
    bool validateImportData(QXlsx::Document &xlsx, QString &errorMsg);
    QString generateNewProductId();
    QVariant safeReadCell(QXlsx::Worksheet *sheet, int row, int col);
    QString safeReadString(QXlsx::Worksheet *sheet, int row, int col);
    int safeReadInt(QXlsx::Worksheet *sheet, int row, int col);
    double safeReadDouble(QXlsx::Worksheet *sheet, int row, int col);
    QDate safeReadDate(QXlsx::Worksheet *sheet, int row, int col);
};

#endif // FRM_CABINET_H
