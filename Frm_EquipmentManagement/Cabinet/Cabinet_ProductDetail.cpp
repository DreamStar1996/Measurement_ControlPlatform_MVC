#include "Cabinet_ProductDetail.h"
#include "ElaMessageBar.h"

#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QFormLayout>
#include <QScrollArea>
#include <QSplitter>
#include <QGroupBox>
#include <QFileDialog>
#include <QTextDocument>
#include <QTextCursor>
#include <QPrinter>
#include <QTextDocumentWriter>
#include <QDateTime>
#include <QPainter>
#include <QDir>
#include <QApplication>
#include <QTransform>

/**
 * 产品详情 (cabinet_detail_table) - 技术规格表
 * 功能：显示产品详情、更改记录、产品图片，支持导出Word/PDF
 */
Cabinet_ProductDetail::Cabinet_ProductDetail(const QString &productId, const QString &productName, QWidget *parent)
    : QDialog(parent)
    , m_productId(productId)
    , m_productName(productName)
    , changeRecordModel(nullptr)
    , zoomableImageLabel(nullptr)
    , m_rotationAngle(0)
{
    setWindowTitle(QString("产品详情 - %1 (%2)").arg(productName, productId));
    setAttribute(Qt::WA_DeleteOnClose);
    resize(1200, 800);
    
    setupUI();
    setupImageControls();
    setupExportControls();
    
    connect(eTheme, &ElaTheme::themeModeChanged, this, &Cabinet_ProductDetail::onThemeChanged);
}

Cabinet_ProductDetail::~Cabinet_ProductDetail()
{
    if (changeRecordModel) {
        delete changeRecordModel;
    }
}

void Cabinet_ProductDetail::setDatabase(QSqlDatabase database)
{
    db = database;
    loadDataFromDatabase();
    loadProductImage();
    loadChangeRecords();
    applyElaStyle();
}

void Cabinet_ProductDetail::setupUI()
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    titleLabel = new ElaText(QString("产品技术规格 - %1").arg(m_productName), this);
    titleLabel->setTextPixelSize(16);
    mainLayout->addWidget(titleLabel);
    
    // 使用分割器
    QSplitter *mainSplitter = new QSplitter(Qt::Horizontal, this);
    
    // 左侧：表单信息
    QWidget *leftWidget = new QWidget();
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(0, 0, 10, 0);
    
    // 滚动区域
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    
    QWidget *formWidget = new QWidget();
    QVBoxLayout *formMainLayout = new QVBoxLayout(formWidget);
    formMainLayout->setSpacing(15);
    
    // 基本信息组
    QGroupBox *basicGroup = new QGroupBox("基本信息");
    QFormLayout *basicLayout = new QFormLayout(basicGroup);
    basicLayout->setSpacing(10);
    
    productIdEdit = new ElaLineEdit(basicGroup);
    productIdEdit->setReadOnly(true);
    basicLayout->addRow("产品ID：", productIdEdit);
    
    productNameEdit = new ElaLineEdit(basicGroup);
    productNameEdit->setReadOnly(true);
    basicLayout->addRow("产品名称：", productNameEdit);
    
    authorEdit = new ElaLineEdit(basicGroup);
    authorEdit->setReadOnly(true);
    basicLayout->addRow("作者：", authorEdit);
    
    companyEdit = new ElaLineEdit(basicGroup);
    companyEdit->setReadOnly(true);
    basicLayout->addRow("定制公司：", companyEdit);
    
    createTimeEdit = new ElaLineEdit(basicGroup);
    createTimeEdit->setReadOnly(true);
    basicLayout->addRow("创建时间：", createTimeEdit);
    
    cabinetTypeEdit = new ElaLineEdit(basicGroup);
    cabinetTypeEdit->setReadOnly(true);
    basicLayout->addRow("机柜类型：", cabinetTypeEdit);
    
    currentVersionEdit = new ElaLineEdit(basicGroup);
    currentVersionEdit->setReadOnly(true);
    basicLayout->addRow("当前版本：", currentVersionEdit);
    
    formMainLayout->addWidget(basicGroup);
    
    // 技术规格组
    QGroupBox *specGroup = new QGroupBox("技术规格");
    QFormLayout *specLayout = new QFormLayout(specGroup);
    specLayout->setSpacing(10);
    
    dimensionsEdit = new ElaLineEdit(specGroup);
    dimensionsEdit->setPlaceholderText("例如: 600x800x2000mm");
    specLayout->addRow("尺寸规格：", dimensionsEdit);
    
    weightEdit = new ElaLineEdit(specGroup);
    weightEdit->setPlaceholderText("例如: 85.5 (单位:kg)");
    specLayout->addRow("重量(kg)：", weightEdit);
    
    materialEdit = new ElaLineEdit(specGroup);
    materialEdit->setPlaceholderText("例如: 冷轧钢板");
    specLayout->addRow("主体材料：", materialEdit);
    
    colorEdit = new ElaLineEdit(specGroup);
    colorEdit->setPlaceholderText("例如: 黑色");
    specLayout->addRow("颜色：", colorEdit);
    
    powerSupplyEdit = new ElaLineEdit(specGroup);
    powerSupplyEdit->setPlaceholderText("例如: AC 220V");
    specLayout->addRow("电源规格：", powerSupplyEdit);
    
    coolingEdit = new ElaLineEdit(specGroup);
    coolingEdit->setPlaceholderText("例如: 强制风冷");
    specLayout->addRow("散热方式：", coolingEdit);
    
    protectionLevelEdit = new ElaLineEdit(specGroup);
    protectionLevelEdit->setPlaceholderText("例如: IP54");
    specLayout->addRow("防护等级：", protectionLevelEdit);
    
    certificationsEdit = new ElaLineEdit(specGroup);
    certificationsEdit->setPlaceholderText("例如: ISO9001, CE");
    specLayout->addRow("认证信息：", certificationsEdit);
    
    formMainLayout->addWidget(specGroup);
    
    // 详细信息组
    QGroupBox *detailGroup = new QGroupBox("详细信息");
    QVBoxLayout *detailLayout = new QVBoxLayout(detailGroup);
    detailLayout->setSpacing(10);
    
    ElaText *techLabel = new ElaText("技术参数：", detailGroup);
    techLabel->setTextPixelSize(13);
    techParamsEdit = new ElaPlainTextEdit(detailGroup);
    techParamsEdit->setPlaceholderText("请输入技术参数...");
    techParamsEdit->setMaximumHeight(80);
    detailLayout->addWidget(techLabel);
    detailLayout->addWidget(techParamsEdit);
    
    ElaText *designLabel = new ElaText("设计特点：", detailGroup);
    designLabel->setTextPixelSize(13);
    designFeaturesEdit = new ElaPlainTextEdit(detailGroup);
    designFeaturesEdit->setPlaceholderText("请输入设计特点...");
    designFeaturesEdit->setMaximumHeight(80);
    detailLayout->addWidget(designLabel);
    detailLayout->addWidget(designFeaturesEdit);
    
    ElaText *appLabel = new ElaText("应用场景：", detailGroup);
    appLabel->setTextPixelSize(13);
    applicationEdit = new ElaPlainTextEdit(detailGroup);
    applicationEdit->setPlaceholderText("请输入应用场景...");
    applicationEdit->setMaximumHeight(80);
    detailLayout->addWidget(appLabel);
    detailLayout->addWidget(applicationEdit);
    
    ElaText *descLabel = new ElaText("产品描述：", detailGroup);
    descLabel->setTextPixelSize(13);
    descriptionEdit = new ElaPlainTextEdit(detailGroup);
    descriptionEdit->setPlaceholderText("请输入产品描述...");
    descriptionEdit->setMaximumHeight(80);
    detailLayout->addWidget(descLabel);
    detailLayout->addWidget(descriptionEdit);
    
    formMainLayout->addWidget(detailGroup);
    formMainLayout->addStretch();
    
    scrollArea->setWidget(formWidget);
    leftLayout->addWidget(scrollArea);
    
    // 右侧：图片和更改记录
    QWidget *rightWidget = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(10, 0, 0, 0);
    
    // 产品图片区域
    QGroupBox *imageGroup = new QGroupBox("产品图片");
    QVBoxLayout *imageLayout = new QVBoxLayout(imageGroup);
    
    imageContainer = new QWidget();
    imageContainer->setMinimumSize(300, 250);
    zoomableImageLabel = new ZoomableImageLabel(imageContainer);
    zoomableImageLabel->setMinimumSize(280, 230);
    
    QVBoxLayout *containerLayout = new QVBoxLayout(imageContainer);
    containerLayout->setContentsMargins(0, 0, 0, 0);
    containerLayout->addWidget(zoomableImageLabel);
    
    imageLayout->addWidget(imageContainer);
    rightLayout->addWidget(imageGroup);
    
    // 更改记录表格
    QGroupBox *changeGroup = new QGroupBox("更改记录");
    QVBoxLayout *changeLayout = new QVBoxLayout(changeGroup);
    
    changeRecordTable = new ElaTableView(changeGroup);
    changeRecordTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    changeRecordTable->setSelectionMode(QAbstractItemView::SingleSelection);
    changeRecordTable->setAlternatingRowColors(true);
    changeRecordTable->horizontalHeader()->setStretchLastSection(true);
    changeRecordTable->verticalHeader()->setDefaultSectionSize(30);
    
    changeRecordModel = new QStandardItemModel(this);
    QStringList headers = {"序号", "版本号", "更改日期", "更改内容", "更改人"};
    changeRecordModel->setHorizontalHeaderLabels(headers);
    changeRecordTable->setModel(changeRecordModel);
    
    changeRecordTable->setColumnWidth(0, 50);
    changeRecordTable->setColumnWidth(1, 80);
    changeRecordTable->setColumnWidth(2, 100);
    changeRecordTable->setColumnWidth(3, 200);
    changeRecordTable->setColumnWidth(4, 80);
    
    changeLayout->addWidget(changeRecordTable);
    rightLayout->addWidget(changeGroup);
    
    mainSplitter->addWidget(leftWidget);
    mainSplitter->addWidget(rightWidget);
    mainSplitter->setStretchFactor(0, 3);
    mainSplitter->setStretchFactor(1, 2);
    
    mainLayout->addWidget(mainSplitter, 1);
    
    // 按钮行
    buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    saveButton = new ElaPushButton("保存", this);
    saveButton->setFixedSize(100, 36);
    connect(saveButton, &QPushButton::clicked, this, &Cabinet_ProductDetail::onSaveClicked);
    buttonLayout->addWidget(saveButton);
    
    closeButton = new ElaPushButton("关闭", this);
    closeButton->setFixedSize(100, 36);
    connect(closeButton, &QPushButton::clicked, this, &Cabinet_ProductDetail::onCloseClicked);
    buttonLayout->addWidget(closeButton);
    
    mainLayout->addLayout(buttonLayout);
}

void Cabinet_ProductDetail::setupImageControls()
{
    imageToolBar = new QToolBar(this);
    imageToolBar->setIconSize(QSize(16, 16));
    
    QAction *zoomInAction = imageToolBar->addAction("放大");
    QAction *zoomOutAction = imageToolBar->addAction("缩小");
    QAction *resetAction = imageToolBar->addAction("重置");
    QAction *rotateAction = imageToolBar->addAction("旋转");
    imageToolBar->addSeparator();
    QAction *selectAction = imageToolBar->addAction("选择图片");
    
    connect(zoomInAction, &QAction::triggered, this, &Cabinet_ProductDetail::onZoomIn);
    connect(zoomOutAction, &QAction::triggered, this, &Cabinet_ProductDetail::onZoomOut);
    connect(resetAction, &QAction::triggered, this, &Cabinet_ProductDetail::onResetZoom);
    connect(rotateAction, &QAction::triggered, this, &Cabinet_ProductDetail::onRotateImage);
    connect(selectAction, &QAction::triggered, this, &Cabinet_ProductDetail::onSelectImage);
    
    // 插入到图片容器上方
    QGroupBox *imageGroup = qobject_cast<QGroupBox*>(imageContainer->parentWidget());
    if (imageGroup) {
        QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(imageGroup->layout());
        if (layout) {
            layout->insertWidget(0, imageToolBar);
        }
    }
}

void Cabinet_ProductDetail::setupExportControls()
{
    exportToolBar = new QToolBar(this);
    exportToolBar->setIconSize(QSize(16, 16));
    
    QAction *exportWordAction = exportToolBar->addAction("导出Word");
    QAction *exportPDFAction = exportToolBar->addAction("导出PDF");
    
    connect(exportWordAction, &QAction::triggered, this, &Cabinet_ProductDetail::onExportToWord);
    connect(exportPDFAction, &QAction::triggered, this, &Cabinet_ProductDetail::onExportToPDF);
    
    mainLayout->insertWidget(1, exportToolBar);
}

void Cabinet_ProductDetail::applyElaStyle()
{
    bool isDark = (eTheme->getThemeMode() == ElaThemeType::Dark);
    
    // 颜色定义 - 和问题清单完全一致
    QString bgColor = isDark ? "#2d2d2d" : "#ffffff";
    QString textColor = isDark ? "#e5e7eb" : "#1f2937";
    QString subTextColor = isDark ? "#9ca3af" : "#6b7280";
    QString borderColor = isDark ? "#404040" : "#e5e7eb";
    QString groupBgColor = isDark ? "#363636" : "#f8fafc";
    QString hoverColor = isDark ? "#3d3d3d" : "#f3f4f6";
    QString selectColor = isDark ? "#1e40af" : "#3b82f6";
    QString alternateBg = isDark ? "#262626" : "#f5f5f5";
    QString scrollBg = isDark ? "#555555" : "#c0c0c0";
    
    // 主窗口样式
    setStyleSheet(QString(
        "QDialog { background: %1; }"
        "QGroupBox { "
        "   background: %2; "
        "   border: 1px solid %3; "
        "   border-radius: 8px; "
        "   margin-top: 12px; "
        "   padding-top: 10px; "
        "   font-weight: bold; "
        "   color: %4; "
        "}"
        "QGroupBox::title { "
        "   subcontrol-origin: margin; "
        "   subcontrol-position: top left; "
        "   left: 12px; "
        "   padding: 0 8px; "
        "   background: %2; "
        "   color: %4; "
        "}"
        "QScrollArea { background: transparent; border: none; }"
        "QSplitter::handle { background: %3; width: 2px; }"
        "QLabel { color: %4; background: transparent; border: none; }"
        "ElaText { color: %4; background: transparent; border: none; }"
        "QFormLayout QLabel { color: %4; background: transparent; border: none; }"
    ).arg(bgColor).arg(groupBgColor).arg(borderColor).arg(textColor));
    
    // 标题标签样式
    if (titleLabel) {
        titleLabel->setStyleSheet(QString("color: %1; background: transparent; border: none; font-weight: bold;").arg(textColor));
    }
    
    // 更改记录表格样式 - 和问题清单主表完全一致
    if (changeRecordTable) {
        changeRecordTable->setStyleSheet(QString(
            "ElaTableView { background: %1; border: none; color: %2; gridline-color: transparent; }"
            "ElaTableView::item { padding: 6px 8px; border: none; color: %2; }"
            "ElaTableView::item:hover { background: %3; }"
            "ElaTableView::item:selected { background: %4; color: white; }"
            "ElaTableView::item:alternate { background: %5; }"
            "QHeaderView::section { background: %6; color: %2; font-weight: bold; padding: 8px 6px; border: none; border-bottom: 2px solid %7; }"
            "QHeaderView::section:hover { background: %3; }"
            "QScrollBar:vertical { background: %1; width: 8px; border-radius: 4px; }"
            "QScrollBar::handle:vertical { background: %8; border-radius: 4px; min-height: 30px; }"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
            "QScrollBar:horizontal { background: %1; height: 8px; border-radius: 4px; }"
            "QScrollBar::handle:horizontal { background: %8; border-radius: 4px; min-width: 30px; }"
            "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; }"
        ).arg(bgColor).arg(textColor).arg(hoverColor).arg(selectColor).arg(alternateBg).arg(groupBgColor).arg(borderColor).arg(scrollBg));
        
        changeRecordTable->setAlternatingRowColors(true);
        
        // 强制刷新表格
        changeRecordTable->viewport()->update();
        changeRecordTable->horizontalHeader()->viewport()->update();
        
        // 触发模型数据变化信号以刷新代理
        if (changeRecordModel && changeRecordModel->rowCount() > 0 && changeRecordModel->columnCount() > 0) {
            emit changeRecordModel->dataChanged(changeRecordModel->index(0, 0), 
                changeRecordModel->index(changeRecordModel->rowCount() - 1, changeRecordModel->columnCount() - 1));
        }
    }
    
    // 更新所有ElaText标签
    QList<ElaText*> elaTexts = findChildren<ElaText*>();
    for (ElaText *text : elaTexts) {
        text->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
    
    // 更新所有QLabel标签
    QList<QLabel*> labels = findChildren<QLabel*>();
    for (QLabel *label : labels) {
        label->setStyleSheet(QString("color: %1; background: transparent; border: none;").arg(textColor));
    }
}

void Cabinet_ProductDetail::onThemeChanged(ElaThemeType::ThemeMode mode)
{
    Q_UNUSED(mode);
    applyElaStyle();
}

void Cabinet_ProductDetail::loadDataFromDatabase()
{
    if (!db.isOpen()) {
        return;
    }
    
    // 查询主表基本信息
    QSqlQuery mainQuery(db);
    QString mainSql = QString("SELECT product_name, author, company, create_time, cabinet_type, description, current_version "
                              "FROM cabinet_main_table WHERE product_id = '%1'").arg(m_productId);
    
    if (mainQuery.exec(mainSql) && mainQuery.next()) {
        productIdEdit->setText(m_productId);
        productNameEdit->setText(mainQuery.value("product_name").toString());
        authorEdit->setText(mainQuery.value("author").toString());
        companyEdit->setText(mainQuery.value("company").toString());
        createTimeEdit->setText(mainQuery.value("create_time").toDateTime().toString("yyyy-MM-dd"));
        cabinetTypeEdit->setText(mainQuery.value("cabinet_type").toString());
        currentVersionEdit->setText(mainQuery.value("current_version").toString());
        descriptionEdit->setPlainText(mainQuery.value("description").toString());
    }
    
    // 查询详情表
    QSqlQuery detailQuery(db);
    QString detailSql = QString("SELECT dimensions, weight, material, color, power_supply, cooling, "
                                "protection_level, certifications, tech_params, design_features, application "
                                "FROM cabinet_detail_table WHERE product_id = '%1'").arg(m_productId);
    
    if (detailQuery.exec(detailSql) && detailQuery.next()) {
        dimensionsEdit->setText(detailQuery.value("dimensions").toString());
        weightEdit->setText(detailQuery.value("weight").toString());
        materialEdit->setText(detailQuery.value("material").toString());
        colorEdit->setText(detailQuery.value("color").toString());
        powerSupplyEdit->setText(detailQuery.value("power_supply").toString());
        coolingEdit->setText(detailQuery.value("cooling").toString());
        protectionLevelEdit->setText(detailQuery.value("protection_level").toString());
        certificationsEdit->setText(detailQuery.value("certifications").toString());
        techParamsEdit->setPlainText(detailQuery.value("tech_params").toString());
        designFeaturesEdit->setPlainText(detailQuery.value("design_features").toString());
        applicationEdit->setPlainText(detailQuery.value("application").toString());
    }
}

void Cabinet_ProductDetail::loadProductImage()
{
    imagePath = getImagePathFromDatabase();
    
    if (!imagePath.isEmpty() && QFile::exists(imagePath)) {
        QPixmap pixmap(imagePath);
        if (!pixmap.isNull() && zoomableImageLabel) {
            zoomableImageLabel->setPixmap(pixmap);
        }
    } else {
        // 显示默认图片
        if (zoomableImageLabel) {
            QPixmap defaultPixmap(280, 230);
            defaultPixmap.fill(QColor(240, 240, 240));
            QPainter painter(&defaultPixmap);
            painter.setPen(QColor(150, 150, 150));
            painter.setFont(QFont("Microsoft YaHei", 12));
            painter.drawText(defaultPixmap.rect(), Qt::AlignCenter, "暂无产品图片");
            zoomableImageLabel->setPixmap(defaultPixmap);
        }
    }
}

void Cabinet_ProductDetail::loadChangeRecords()
{
    if (!db.isOpen() || !changeRecordModel) {
        return;
    }
    
    changeRecordModel->removeRows(0, changeRecordModel->rowCount());
    
    QSqlQuery query(db);
    QString sql = QString("SELECT version, change_date, change_content, operator "
                          "FROM cabinet_change_record_table WHERE product_id = '%1' "
                          "ORDER BY change_date DESC").arg(m_productId);
    
    if (query.exec(sql)) {
        int row = 0;
        while (query.next()) {
            changeRecordModel->setItem(row, 0, new QStandardItem(QString::number(row + 1)));
            changeRecordModel->setItem(row, 1, new QStandardItem(query.value("version").toString()));
            changeRecordModel->setItem(row, 2, new QStandardItem(query.value("change_date").toDate().toString("yyyy-MM-dd")));
            changeRecordModel->setItem(row, 3, new QStandardItem(query.value("change_content").toString()));
            changeRecordModel->setItem(row, 4, new QStandardItem(query.value("operator").toString()));
            row++;
        }
    }
}

QString Cabinet_ProductDetail::getImagePathFromDatabase()
{
    if (!db.isOpen()) {
        return "";
    }
    
    QSqlQuery query(db);
    QString sql = QString("SELECT image_path FROM cabinet_main_table WHERE product_id = '%1'").arg(m_productId);
    
    if (query.exec(sql) && query.next()) {
        QString path = query.value("image_path").toString();
        if (!path.isEmpty()) {
            // 尝试多种路径
            if (QFile::exists(path)) {
                return path;
            }
            // 相对路径
            QString appPath = QApplication::applicationDirPath();
            QString relativePath = appPath + "/" + path;
            if (QFile::exists(relativePath)) {
                return relativePath;
            }
            // images子目录
            QString imagesPath = appPath + "/images/Composition_Cabinet/" + QFileInfo(path).fileName();
            if (QFile::exists(imagesPath)) {
                return imagesPath;
            }
        }
    }
    return "";
}

bool Cabinet_ProductDetail::saveDataToDatabase()
{
    if (!db.isOpen()) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "错误", "数据库未连接", 3000, this);
        return false;
    }
    
    // 检查是否已存在记录
    QSqlQuery checkQuery(db);
    checkQuery.prepare("SELECT COUNT(*) FROM cabinet_detail_table WHERE product_id = ?");
    checkQuery.addBindValue(m_productId);
    checkQuery.exec();
    checkQuery.next();
    bool exists = checkQuery.value(0).toInt() > 0;
    
    QSqlQuery query(db);
    if (exists) {
        query.prepare("UPDATE cabinet_detail_table SET dimensions=?, weight=?, material=?, color=?, "
                      "power_supply=?, cooling=?, protection_level=?, certifications=?, "
                      "tech_params=?, design_features=?, application=? WHERE product_id=?");
    } else {
        query.prepare("INSERT INTO cabinet_detail_table (dimensions, weight, material, color, "
                      "power_supply, cooling, protection_level, certifications, "
                      "tech_params, design_features, application, product_id) "
                      "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    }
    
    query.addBindValue(dimensionsEdit->text());
    query.addBindValue(weightEdit->text());
    query.addBindValue(materialEdit->text());
    query.addBindValue(colorEdit->text());
    query.addBindValue(powerSupplyEdit->text());
    query.addBindValue(coolingEdit->text());
    query.addBindValue(protectionLevelEdit->text());
    query.addBindValue(certificationsEdit->text());
    query.addBindValue(techParamsEdit->toPlainText());
    query.addBindValue(designFeaturesEdit->toPlainText());
    query.addBindValue(applicationEdit->toPlainText());
    query.addBindValue(m_productId);
    
    if (!query.exec()) {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "错误", "保存失败: " + query.lastError().text(), 3000, this);
        return false;
    }
    
    ElaMessageBar::success(ElaMessageBarType::TopRight, "成功", "产品详情保存成功", 2000, this);
    return true;
}

void Cabinet_ProductDetail::onSaveClicked()
{
    saveDataToDatabase();
}

void Cabinet_ProductDetail::onCloseClicked()
{
    close();
}

void Cabinet_ProductDetail::onZoomIn()
{
    if (zoomableImageLabel) {
        zoomableImageLabel->zoomIn();
    }
}

void Cabinet_ProductDetail::onZoomOut()
{
    if (zoomableImageLabel) {
        zoomableImageLabel->zoomOut();
    }
}

void Cabinet_ProductDetail::onResetZoom()
{
    if (zoomableImageLabel) {
        zoomableImageLabel->resetZoom();
    }
}

void Cabinet_ProductDetail::onRotateImage()
{
    // 累积旋转角度
    m_rotationAngle = (m_rotationAngle + 90) % 360;
    
    // 从原始图片进行旋转
    if (!imagePath.isEmpty() && QFile::exists(imagePath)) {
        QPixmap pixmap(imagePath);
        if (!pixmap.isNull() && zoomableImageLabel) {
            QTransform transform;
            transform.rotate(m_rotationAngle);
            QPixmap rotatedPixmap = pixmap.transformed(transform, Qt::SmoothTransformation);
            zoomableImageLabel->setPixmap(rotatedPixmap);
        }
    }
}

void Cabinet_ProductDetail::onSelectImage()
{
    QString fileName = QFileDialog::getOpenFileName(this, "选择产品图片", "",
                                                    "图片文件 (*.png *.jpg *.jpeg *.bmp)");
    if (!fileName.isEmpty()) {
        imagePath = fileName;
        QPixmap pixmap(fileName);
        if (!pixmap.isNull() && zoomableImageLabel) {
            zoomableImageLabel->setPixmap(pixmap);
        }
    }
}

void Cabinet_ProductDetail::onExportToWord()
{
    QString fileName = QFileDialog::getSaveFileName(this, "导出Word文档",
                                                    QString("%1_产品详情").arg(m_productName),
                                                    "Word文档 (*.doc *.docx)");
    if (fileName.isEmpty()) {
        return;
    }
    
    if (!fileName.endsWith(".doc", Qt::CaseInsensitive) &&
        !fileName.endsWith(".docx", Qt::CaseInsensitive)) {
        fileName += ".doc";
    }
    
    if (saveAsWord(fileName)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, "导出成功", "Word文档导出成功！", 2000, this);
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "导出失败", "Word文档导出失败！", 3000, this);
    }
}

void Cabinet_ProductDetail::onExportToPDF()
{
    QString fileName = QFileDialog::getSaveFileName(this, "导出PDF文档",
                                                    QString("%1_产品详情").arg(m_productName),
                                                    "PDF文档 (*.pdf)");
    if (fileName.isEmpty()) {
        return;
    }
    
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
        fileName += ".pdf";
    }
    
    if (saveAsPDF(fileName)) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, "导出成功", "PDF文档导出成功！", 2000, this);
    } else {
        ElaMessageBar::error(ElaMessageBarType::TopRight, "导出失败", "PDF文档导出失败！", 3000, this);
    }
}

QString Cabinet_ProductDetail::generateReportContent()
{
    QString content;
    
    // CSS样式
    content += "<style>";
    content += "body { font-family: 'Microsoft YaHei', Arial, sans-serif; font-size: 12pt; line-height: 1.5; }";
    content += "h2 { font-size: 16pt; text-align: center; margin-bottom: 20px; color: #333; }";
    content += "h3 { font-size: 14pt; margin-top: 20px; margin-bottom: 10px; color: #444; border-bottom: 1px solid #ccc; padding-bottom: 5px; }";
    content += "table { width: 100%; border-collapse: collapse; margin: 10px 0; font-size: 11pt; }";
    content += "th { background-color: #f2f2f2; font-weight: bold; text-align: center; padding: 8px; border: 1px solid #ddd; }";
    content += "td { padding: 8px; border: 1px solid #ddd; text-align: left; }";
    content += ".description { border: 1px solid #ccc; padding: 15px; background-color: #f9f9f9; margin: 10px 0; }";
    content += ".header-info { text-align: center; color: #666; margin-bottom: 20px; font-size: 10pt; }";
    content += "</style>";
    
    // 标题
    content += "<h2>" + m_productName + "</h2>";
    content += "<div class='header-info'>生成时间: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") + "</div>";
    content += "<hr>";
    
    // 基本信息
    content += "<h3>基本信息</h3>";
    content += "<table>";
    content += "<tr><td width='20%'><b>产品ID</b></td><td>" + productIdEdit->text() + "</td></tr>";
    content += "<tr><td><b>产品名称</b></td><td>" + productNameEdit->text() + "</td></tr>";
    content += "<tr><td><b>作者</b></td><td>" + authorEdit->text() + "</td></tr>";
    content += "<tr><td><b>定制公司</b></td><td>" + companyEdit->text() + "</td></tr>";
    content += "<tr><td><b>创建时间</b></td><td>" + createTimeEdit->text() + "</td></tr>";
    content += "<tr><td><b>机柜类型</b></td><td>" + cabinetTypeEdit->text() + "</td></tr>";
    content += "<tr><td><b>当前版本</b></td><td>" + currentVersionEdit->text() + "</td></tr>";
    content += "</table>";
    
    // 技术规格
    content += "<h3>技术规格</h3>";
    content += "<table>";
    content += "<tr><td width='20%'><b>尺寸规格</b></td><td>" + dimensionsEdit->text() + "</td></tr>";
    content += "<tr><td><b>重量</b></td><td>" + weightEdit->text() + " kg</td></tr>";
    content += "<tr><td><b>主体材料</b></td><td>" + materialEdit->text() + "</td></tr>";
    content += "<tr><td><b>颜色</b></td><td>" + colorEdit->text() + "</td></tr>";
    content += "<tr><td><b>电源规格</b></td><td>" + powerSupplyEdit->text() + "</td></tr>";
    content += "<tr><td><b>散热方式</b></td><td>" + coolingEdit->text() + "</td></tr>";
    content += "<tr><td><b>防护等级</b></td><td>" + protectionLevelEdit->text() + "</td></tr>";
    content += "<tr><td><b>认证信息</b></td><td>" + certificationsEdit->text() + "</td></tr>";
    content += "</table>";
    
    // 详细信息
    content += "<h3>技术参数</h3>";
    content += "<div class='description'>" + techParamsEdit->toPlainText().replace("\n", "<br>") + "</div>";
    
    content += "<h3>设计特点</h3>";
    content += "<div class='description'>" + designFeaturesEdit->toPlainText().replace("\n", "<br>") + "</div>";
    
    content += "<h3>应用场景</h3>";
    content += "<div class='description'>" + applicationEdit->toPlainText().replace("\n", "<br>") + "</div>";
    
    content += "<h3>产品描述</h3>";
    content += "<div class='description'>" + descriptionEdit->toPlainText().replace("\n", "<br>") + "</div>";
    
    // 更改记录
    content += "<h3>更改记录</h3>";
    if (changeRecordModel && changeRecordModel->rowCount() > 0) {
        content += "<table>";
        content += "<tr><th width='8%'>序号</th><th width='12%'>版本号</th><th width='15%'>更改日期</th><th>更改内容</th><th width='12%'>更改人</th></tr>";
        for (int row = 0; row < changeRecordModel->rowCount(); ++row) {
            content += "<tr>";
            for (int col = 0; col < changeRecordModel->columnCount(); ++col) {
                QStandardItem *item = changeRecordModel->item(row, col);
                content += "<td>" + (item ? item->text() : "") + "</td>";
            }
            content += "</tr>";
        }
        content += "</table>";
    } else {
        content += "<p><i>暂无更改记录</i></p>";
    }
    
    return content;
}

QPixmap Cabinet_ProductDetail::getCurrentProductImage()
{
    if (!imagePath.isEmpty() && QFile::exists(imagePath)) {
        QPixmap pixmap(imagePath);
        if (!pixmap.isNull()) {
            return pixmap;
        }
    }
    
    // 创建默认图片
    QPixmap defaultPixmap(400, 300);
    defaultPixmap.fill(QColor(240, 240, 240));
    QPainter painter(&defaultPixmap);
    painter.setPen(QColor(100, 100, 100));
    painter.setFont(QFont("Microsoft YaHei", 12));
    painter.drawText(defaultPixmap.rect(), Qt::AlignCenter,
                     QString("产品图片\n%1\n%2").arg(m_productName).arg(m_productId));
    return defaultPixmap;
}

bool Cabinet_ProductDetail::saveAsWord(const QString &fileName)
{
    try {
        QTextDocument document;
        QFont defaultFont("Microsoft YaHei", 10);
        document.setDefaultFont(defaultFont);
        
        QString content = generateReportContent();
        document.setHtml(content);
        
        QTextCursor cursor(&document);
        cursor.movePosition(QTextCursor::End);
        cursor.insertBlock();
        cursor.insertBlock();
        
        // 插入图片
        QTextCharFormat titleFormat;
        titleFormat.setFontPointSize(12);
        titleFormat.setFontWeight(QFont::Bold);
        cursor.insertText("产品图片:", titleFormat);
        cursor.insertBlock();
        
        QPixmap productImage = getCurrentProductImage();
        if (!productImage.isNull()) {
            QPixmap scaledImage = productImage.scaled(500, 375, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            cursor.insertImage(scaledImage.toImage());
        }
        
        QTextDocumentWriter writer(fileName);
        if (fileName.endsWith(".docx", Qt::CaseInsensitive)) {
            writer.setFormat("ODF");
        } else {
            writer.setFormat("HTML");
        }
        
        return writer.write(&document);
    }
    catch (...) {
        return false;
    }
}

bool Cabinet_ProductDetail::saveAsPDF(const QString &fileName)
{
    try {
        QTextDocument document;
        QFont defaultFont("Microsoft YaHei", 11);
        document.setDefaultFont(defaultFont);
        
        QString content = generateReportContent();
        document.setHtml(content);
        
        QTextCursor cursor(&document);
        cursor.movePosition(QTextCursor::End);
        cursor.insertBlock();
        cursor.insertBlock();
        
        QTextCharFormat titleFormat;
        titleFormat.setFontPointSize(14);
        titleFormat.setFontWeight(QFont::Bold);
        cursor.insertText("产品图片:", titleFormat);
        cursor.insertBlock();
        
        QPixmap productImage = getCurrentProductImage();
        if (!productImage.isNull()) {
            QPixmap scaledImage = productImage.scaled(500, 375, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            cursor.insertImage(scaledImage.toImage());
        }
        
        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);
        printer.setPageSize(QPageSize(QPageSize::A4));
        printer.setPageMargins(QMarginsF(20, 20, 20, 20));
        printer.setDocName(QString("%1_产品详情").arg(m_productName));
        printer.setCreator("机柜信息管理系统");
        
        document.print(&printer);
        return true;
    }
    catch (...) {
        return false;
    }
}
