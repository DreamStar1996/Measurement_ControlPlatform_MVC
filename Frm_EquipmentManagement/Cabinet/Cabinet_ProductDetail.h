#ifndef CABINET_PRODUCTDETAIL_H
#define CABINET_PRODUCTDETAIL_H

#include <QDialog>
#include <QSqlDatabase>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStandardItemModel>
#include <QToolBar>

#include "ElaTheme.h"
#include "ElaWidgets.h"
#include "ElaWidgetsPlus.h"
#include "zoomableimagelabel.h"

/**
 * 产品详情对话框 (cabinet_detail_table) - 技术规格表
 * SQL字段：dimensions, weight, material, color, power_supply, cooling,
 *          protection_level, certifications, tech_params, design_features, application
 * 一对一关系
 * 功能：显示产品详情、更改记录、产品图片，支持导出Word/PDF
 */
class Cabinet_ProductDetail : public QDialog
{
    Q_OBJECT

public:
    explicit Cabinet_ProductDetail(const QString &productId, const QString &productName, QWidget *parent = nullptr);
    ~Cabinet_ProductDetail();
    
    void setDatabase(QSqlDatabase database);

private slots:
    void onThemeChanged(ElaThemeType::ThemeMode mode);
    void onSaveClicked();
    void onCloseClicked();
    void onExportToWord();
    void onExportToPDF();
    void onZoomIn();
    void onZoomOut();
    void onResetZoom();
    void onRotateImage();
    void onSelectImage();

private:
    QVBoxLayout *mainLayout;
    ElaText *titleLabel;
    
    // 基本信息控件
    ElaLineEdit *productIdEdit;
    ElaLineEdit *productNameEdit;
    ElaLineEdit *authorEdit;
    ElaLineEdit *companyEdit;
    ElaLineEdit *createTimeEdit;
    ElaLineEdit *cabinetTypeEdit;
    ElaLineEdit *currentVersionEdit;
    
    // 表单控件
    ElaLineEdit *dimensionsEdit;        // 尺寸规格
    ElaLineEdit *weightEdit;            // 重量
    ElaLineEdit *materialEdit;          // 主体材料
    ElaLineEdit *colorEdit;             // 颜色
    ElaLineEdit *powerSupplyEdit;       // 电源规格
    ElaLineEdit *coolingEdit;           // 散热方式
    ElaLineEdit *protectionLevelEdit;   // 防护等级
    ElaLineEdit *certificationsEdit;    // 认证信息
    ElaPlainTextEdit *techParamsEdit;   // 技术参数
    ElaPlainTextEdit *designFeaturesEdit; // 设计特点
    ElaPlainTextEdit *applicationEdit;  // 应用场景
    ElaPlainTextEdit *descriptionEdit;  // 产品描述
    
    // 更改记录表格
    ElaTableView *changeRecordTable;
    QStandardItemModel *changeRecordModel;
    
    // 图片显示
    QWidget *imageContainer;
    ZoomableImageLabel *zoomableImageLabel;
    QToolBar *imageToolBar;
    QString imagePath;
    int m_rotationAngle;  // 图片旋转角度
    
    // 导出工具栏
    QToolBar *exportToolBar;
    
    QHBoxLayout *buttonLayout;
    ElaPushButton *saveButton;
    ElaPushButton *closeButton;
    
    QSqlDatabase db;
    QString m_productId;
    QString m_productName;
    
    void setupUI();
    void setupImageControls();
    void setupExportControls();
    void applyElaStyle();
    void loadDataFromDatabase();
    void loadProductImage();
    void loadChangeRecords();
    bool saveDataToDatabase();
    
    // 导出功能
    QString generateReportContent();
    QPixmap getCurrentProductImage();
    bool saveAsWord(const QString &fileName);
    bool saveAsPDF(const QString &fileName);
    QString getImagePathFromDatabase();
};

#endif // CABINET_PRODUCTDETAIL_H
