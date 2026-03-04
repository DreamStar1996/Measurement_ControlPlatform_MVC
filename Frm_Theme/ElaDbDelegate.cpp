#include "ElaDbDelegate.h"
#include "ElaIcon.h"
#include <QApplication>
#include <QDateTime>
#include <QPainter>
#include <QPainterPath>
#include <QEvent>
#include <QMouseEvent>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QCheckBox>
#include <QDateTimeEdit>
#include <QCalendarWidget>
#include <QProgressBar>
#include <QDebug>
#include <QPixmapCache>
#include <QScreen>
#include <QGuiApplication>
#include <QAbstractItemView>
#include <QDialog>
#include <QLabel>
#include <QDialogButtonBox>
#include <QBoxLayout>
#include <QDir>

ElaDbDelegate::ElaDbDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
    delegatePwd = false;
    delegateEdit = false;
    delegateEnable = true;
    drawColorName = true;

    delegateMin = 0;
    delegateMax = 100;

    delegateColumn = -1;
    delegateLevel = 0;
    delegateType = "QLineEdit";

    checkBoxChecked = "true";
    checkBoxUnchecked = "false";

    checkColumn = -1;
    checkType = "contains";
    checkValue = "报警";
    checkImageWidth = 15;
    checkImageHeight = 15;

    checkText = false;
    checkTextColor = "#FFFFFF";
    checkBgColor = "#FF6B6B";

    mousePressed = false;

    imagePathColumn = "";
    imageKeepAspectRatio = true;
    imageClickZoom = false;
    imageZoomSize = 400;

    serialNumberColumn = -1;
    showSerialNumber = false;

    checkBox = nullptr;
    pushButton = nullptr;
    progressBar = nullptr;
    zoomDialog = nullptr;

    // 连接主题变化信号
    connect(eTheme, &ElaTheme::themeModeChanged, this, &ElaDbDelegate::onThemeChanged);
    
    // 应用Ela样式
    applyElaStyle();

    // 安装事件过滤器
    if (parent) {
        parent->installEventFilter(this);
        QAbstractItemView *view = qobject_cast<QAbstractItemView*>(parent);
        if (view && view->viewport()) {
            view->viewport()->installEventFilter(this);
        }
    }
}

ElaDbDelegate::~ElaDbDelegate()
{
    if (checkBox) checkBox->deleteLater();
    if (pushButton) pushButton->deleteLater();
    if (progressBar) progressBar->deleteLater();
    if (zoomDialog) zoomDialog->deleteLater();
}

void ElaDbDelegate::applyElaStyle()
{
    // 使用Ela主题颜色
}

void ElaDbDelegate::onThemeChanged(ElaThemeType::ThemeMode mode)
{
    Q_UNUSED(mode);
    applyElaStyle();
}

bool ElaDbDelegate::eventFilter(QObject *object, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);

        if (mouseEvent->button() == Qt::LeftButton) {
            QAbstractItemView *view = qobject_cast<QAbstractItemView *>(parent());

            if (view && delegateType == "QImagePath" && imageClickZoom) {
                QModelIndex index = view->indexAt(mouseEvent->pos());

                if (index.isValid() && index.column() == delegateColumn) {
                    QString imagePath = index.data(Qt::DisplayRole).toString();
                    if (!imagePath.isEmpty()) {
                        showZoomedImage(imagePath, mouseEvent->globalPos());
                        return true;
                    }
                }
            }
        }

        bool rightButton = (mouseEvent->button() == Qt::RightButton);
        emit mouseAction(1, rightButton);
    }
    else if (event->type() == QEvent::MouseButtonRelease) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
        bool rightButton = (mouseEvent->button() == Qt::RightButton);
        emit mouseAction(2, rightButton);
    }
    else if (event->type() == QEvent::MouseButtonDblClick) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
        bool rightButton = (mouseEvent->button() == Qt::RightButton);
        emit mouseAction(3, rightButton);
    }

    return QStyledItemDelegate::eventFilter(object, event);
}

int ElaDbDelegate::getLevel(const QModelIndex &index) const
{
    int level = 0;
    QModelIndex parent = index.parent();
    while (parent.isValid()) {
        level++;
        parent = parent.parent();
    }
    return level;
}

QWidget *ElaDbDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(option);
    Q_UNUSED(index);

    QWidget *editor = nullptr;
    
    if (delegateType == "QLineEdit") {
        QLineEdit *lineEdit = new QLineEdit(parent);
        lineEdit->setEchoMode(delegatePwd ? QLineEdit::Password : QLineEdit::Normal);
        lineEdit->setStyleSheet(QString(
            "QLineEdit { background: %1; color: %2; border: 1px solid %3; border-radius: 4px; padding: 2px 6px; }"
            "QLineEdit:focus { border: 1px solid %4; }"
        ).arg(eTheme->surfaceColor().name(), eTheme->textColor().name(), 
              eTheme->borderColor().name(), eTheme->primaryColor().name()));
        editor = lineEdit;
    } else if (delegateType == "QComboBox") {
        QComboBox *comboBox = new QComboBox(parent);
        comboBox->addItems(delegateValue);
        comboBox->setEditable(delegateEdit);
        comboBox->setStyleSheet(QString(
            "QComboBox { background: %1; color: %2; border: 1px solid %3; border-radius: 4px; padding: 2px 6px; }"
        ).arg(eTheme->surfaceColor().name(), eTheme->textColor().name(), eTheme->borderColor().name()));
        connect(comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(slot_valueChanged(int)));
        editor = comboBox;
    } else if (delegateType == "QSpinBox") {
        QSpinBox *spinBox = new QSpinBox(parent);
        spinBox->setRange(delegateMin, delegateMax);
        spinBox->setStyleSheet(QString(
            "QSpinBox { background: %1; color: %2; border: 1px solid %3; border-radius: 4px; }"
        ).arg(eTheme->surfaceColor().name(), eTheme->textColor().name(), eTheme->borderColor().name()));
        connect(spinBox, SIGNAL(valueChanged(int)), this, SLOT(slot_valueChanged(int)));
        editor = spinBox;
    } else if (delegateType == "QDateEdit") {
        QDateEdit *dateEdit = new QDateEdit(parent);
        dateEdit->setCalendarPopup(true);
        dateEdit->setStyleSheet(QString(
            "QDateEdit { background: %1; color: %2; border: 1px solid %3; border-radius: 4px; }"
        ).arg(eTheme->surfaceColor().name(), eTheme->textColor().name(), eTheme->borderColor().name()));
        editor = dateEdit;
    } else if (delegateType == "QDateTimeEdit") {
        QDateTimeEdit *dateTimeEdit = new QDateTimeEdit(parent);
        dateTimeEdit->setCalendarPopup(true);
        dateTimeEdit->setStyleSheet(QString(
            "QDateTimeEdit { background: %1; color: %2; border: 1px solid %3; border-radius: 4px; }"
        ).arg(eTheme->surfaceColor().name(), eTheme->textColor().name(), eTheme->borderColor().name()));
        editor = dateTimeEdit;
    }

    return editor;
}

void ElaDbDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString data = index.data(Qt::EditRole).toString();

    if (delegateType == "QLineEdit") {
        QLineEdit *lineEdit = qobject_cast<QLineEdit *>(editor);
        if (lineEdit) lineEdit->setText(data);
    } else if (delegateType == "QComboBox") {
        QComboBox *comboBox = qobject_cast<QComboBox *>(editor);
        if (comboBox) comboBox->setCurrentText(data);
    } else if (delegateType == "QSpinBox") {
        QSpinBox *spinBox = qobject_cast<QSpinBox *>(editor);
        if (spinBox) spinBox->setValue(data.toInt());
    } else if (delegateType == "QDateEdit") {
        QDateEdit *dateEdit = qobject_cast<QDateEdit *>(editor);
        if (dateEdit) dateEdit->setDate(QDate::fromString(data, "yyyy-MM-dd"));
    } else if (delegateType == "QDateTimeEdit") {
        QDateTimeEdit *dateTimeEdit = qobject_cast<QDateTimeEdit *>(editor);
        if (dateTimeEdit) dateTimeEdit->setDateTime(QDateTime::fromString(data, "yyyy-MM-dd HH:mm:ss"));
    }
}

void ElaDbDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QString data;

    if (delegateType == "QLineEdit") {
        QLineEdit *lineEdit = qobject_cast<QLineEdit *>(editor);
        if (lineEdit) data = lineEdit->text();
    } else if (delegateType == "QComboBox") {
        QComboBox *comboBox = qobject_cast<QComboBox *>(editor);
        if (comboBox) data = comboBox->currentText();
    } else if (delegateType == "QSpinBox") {
        QSpinBox *spinBox = qobject_cast<QSpinBox *>(editor);
        if (spinBox) data = QString::number(spinBox->value());
    } else if (delegateType == "QDateEdit") {
        QDateEdit *dateEdit = qobject_cast<QDateEdit *>(editor);
        if (dateEdit) data = dateEdit->date().toString("yyyy-MM-dd");
    } else if (delegateType == "QDateTimeEdit") {
        QDateTimeEdit *dateTimeEdit = qobject_cast<QDateTimeEdit *>(editor);
        if (dateTimeEdit) data = dateTimeEdit->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    }

    model->setData(index, data, Qt::EditRole);
}

void ElaDbDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(index);
    editor->setGeometry(option.rect);
}

bool ElaDbDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index)
{
    if (event->type() == QEvent::MouseMove) {
        return false;
    }

    if (getLevel(index) < delegateLevel) {
        return false;
    }

    QString data = index.data(Qt::DisplayRole).toString();
    
    if (delegateType == "QCheckBox") {
        if (event->type() == QEvent::MouseButtonRelease) {
            return false;
        }
        checkedText = (data == checkBoxChecked ? checkBoxUnchecked : checkBoxChecked);
        model->setData(index, checkedText, Qt::EditRole);
        emit valueChanged(checkedText);
    } else if (delegateType == "QPushButton") {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
        mousePoint = mouseEvent->pos();
        mousePressed = false;

        QStringList list = data.split("|");
        int count = list.count();
        if (data.isEmpty() || count == 0) {
            return false;
        }

        int x = option.rect.x();
        int y = option.rect.y();
        int width = option.rect.width() / count;
        int height = option.rect.height();

        QList<QRect> btnRect;
        for (int i = 0; i < count; ++i) {
            btnRect << QRect(x + i * width, y, width, height);
        }

        if (event->type() == QEvent::MouseButtonPress) {
            for (int i = 0; i < count; ++i) {
                if (btnRect.at(i).contains(mousePoint)) {
                    mousePressed = true;
                    emit buttonClicked(i, index);
                    break;
                }
            }
        }

        return true;
    }

    return QStyledItemDelegate::editorEvent(event, model, option, index);
}

void ElaDbDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    drawElaBg(painter, option, index);

    if (index.column() == serialNumberColumn && showSerialNumber) {
        drawElaSerialNumber(painter, option, index);
        return;
    }

    if (getLevel(index) < delegateLevel) {
        QStyledItemDelegate::paint(painter, option, index);
        return;
    }

    if (index.column() == delegateColumn) {
        if (delegateType == "QCheckBox") {
            drawElaCheckBox(painter, option, index);
        } else if (delegateType == "QPushButton") {
            drawElaPushButton(painter, option, index);
        } else if (delegateType == "QProgressBar") {
            drawElaProgressBar(painter, option, index);
        } else if (delegateType == "QColor") {
            drawElaColor(painter, option, index);
        } else if (delegateType == "QLineEdit" && delegatePwd) {
            drawElaLineEdit(painter, option, index);
        } else if (delegateType == "QPixmap" && checkColumn >= 0) {
            drawElaPixmap(painter, option, index);
        } else if (delegateType == "QImagePath") {
            drawElaImagePath(painter, option, index);
        } else if (!delegateEnable) {
            drawElaDisable(painter, option, index);
        } else {
            drawElaKey(painter, option, index);
            drawElaText(painter, option, index);
        }
        return;
    }

    QStyledItemDelegate::paint(painter, option, index);
}

void ElaDbDelegate::drawElaBg(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(index);
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    
    QColor hoverColor = eTheme->hoverColor();
    QColor selectColor = eTheme->selectedColor();
    
    if (option.state & QStyle::State_Selected) {
        painter->fillRect(option.rect, selectColor);
    } else if (option.state & QStyle::State_MouseOver) {
        painter->fillRect(option.rect, hoverColor);
    }
    
    painter->restore();
}

void ElaDbDelegate::drawElaCheckBox(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    
    QString data = index.data(Qt::EditRole).toString();
    bool checked = (data == checkBoxChecked);
    
    int size = 18;
    int x = option.rect.x() + (option.rect.width() - size) / 2;
    int y = option.rect.y() + (option.rect.height() - size) / 2;
    QRect checkRect(x, y, size, size);
    
    if (checked) {
        // 选中状态 - 使用主题色
        painter->setBrush(eTheme->primaryColor());
        painter->setPen(Qt::NoPen);
        painter->drawRoundedRect(checkRect, 4, 4);
        
        // 绘制勾选图标
        painter->setPen(QPen(Qt::white, 2));
        painter->drawLine(x + 4, y + size/2, x + size/2 - 1, y + size - 5);
        painter->drawLine(x + size/2 - 1, y + size - 5, x + size - 4, y + 4);
    } else {
        // 未选中状态
        painter->setBrush(eTheme->surfaceColor());
        painter->setPen(QPen(eTheme->borderColor(), 1.5));
        painter->drawRoundedRect(checkRect, 4, 4);
    }
    
    painter->restore();
}

void ElaDbDelegate::drawElaPushButton(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    
    QString data = index.data(Qt::DisplayRole).toString();
    QStringList list = data.split("|");
    int count = list.count();
    
    if (data.isEmpty() || count == 0) {
        painter->restore();
        return;
    }
    
    int x = option.rect.x();
    int y = option.rect.y();
    int height = option.rect.height();
    int margin = 2;
    int spacing = 4;  // 按钮间距
    int btnHeight = qMin(height - margin * 2, 28);  // 限制按钮高度
    int btnWidth = 40;  // 固定按钮宽度
    
    // 计算总按钮宽度，居中显示
    int totalWidth = count * btnWidth + (count - 1) * spacing;
    int startX = x + (option.rect.width() - totalWidth) / 2;
    int startY = y + (height - btnHeight) / 2;
    
    for (int i = 0; i < count; ++i) {
        QRect btnRect(startX + i * (btnWidth + spacing), startY, btnWidth, btnHeight);
        
        // 按钮背景 - 使用不同颜色区分
        QColor btnColor;
        QString btnText = list.at(i);
        if (btnText.contains("删除") || btnText.contains("移除")) {
            btnColor = eTheme->dangerColor();
        } else if (btnText.contains("编辑") || btnText.contains("修改")) {
            btnColor = QColor("#F0AD4E");
        } else {
            btnColor = eTheme->primaryColor();
        }
        
        // 检查是否按下
        bool pressed = mousePressed && btnRect.contains(mousePoint);
        if (pressed) {
            btnColor = btnColor.darker(120);
        }
        
        painter->setBrush(btnColor);
        painter->setPen(Qt::NoPen);
        painter->drawRoundedRect(btnRect, 4, 4);
        
        // 按钮文字 - 使用较小字体
        QFont font = painter->font();
        font.setPointSize(9);
        painter->setFont(font);
        painter->setPen(Qt::white);
        painter->drawText(btnRect, Qt::AlignCenter, btnText);
    }
    
    painter->restore();
}

void ElaDbDelegate::drawElaProgressBar(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    
    int value = index.data(Qt::DisplayRole).toInt();
    value = qBound(delegateMin, value, delegateMax);
    
    int margin = 4;
    QRect barRect = option.rect.adjusted(margin, margin + 6, -margin, -margin - 6);
    
    // 背景
    painter->setBrush(eTheme->isDarkMode() ? QColor(60, 60, 60) : QColor(220, 220, 220));
    painter->setPen(Qt::NoPen);
    painter->drawRoundedRect(barRect, barRect.height() / 2, barRect.height() / 2);
    
    // 进度
    qreal progress = (qreal)(value - delegateMin) / (delegateMax - delegateMin);
    QRect progressRect = barRect;
    progressRect.setWidth(barRect.width() * progress);
    
    // 根据进度值选择颜色
    QColor progressColor;
    if (value < 30) {
        progressColor = eTheme->dangerColor();
    } else if (value < 70) {
        progressColor = QColor("#F0AD4E");
    } else {
        progressColor = eTheme->primaryColor();
    }
    
    painter->setBrush(progressColor);
    painter->drawRoundedRect(progressRect, barRect.height() / 2, barRect.height() / 2);
    
    // 文字
    painter->setPen(eTheme->textColor());
    painter->drawText(option.rect, Qt::AlignCenter, QString("%1%").arg(value));
    
    painter->restore();
}

void ElaDbDelegate::drawElaColor(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    
    QString colorName = index.data(Qt::DisplayRole).toString();
    QColor color(colorName);
    
    int margin = 4;
    QRect colorRect = option.rect.adjusted(margin, margin, -margin, -margin);
    
    if (color.isValid()) {
        painter->setBrush(color);
        painter->setPen(QPen(eTheme->borderColor(), 1));
        painter->drawRoundedRect(colorRect, 4, 4);
        
        if (drawColorName) {
            // 根据背景色计算最佳文字颜色
            int gray = (color.red() * 299 + color.green() * 587 + color.blue() * 114) / 1000;
            painter->setPen(gray > 128 ? Qt::black : Qt::white);
            painter->drawText(colorRect, Qt::AlignCenter, colorName);
        }
    }
    
    painter->restore();
}

void ElaDbDelegate::drawElaLineEdit(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    
    QString data = index.data(Qt::DisplayRole).toString();
    QString pwd = QString("*").repeated(data.length());
    
    painter->setPen(eTheme->textColor());
    painter->drawText(option.rect.adjusted(6, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, pwd);
    
    painter->restore();
}

void ElaDbDelegate::drawElaPixmap(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    
    QString checkValue2 = index.model()->data(index.model()->index(index.row(), checkColumn)).toString();
    bool exist = false;
    checkData(checkValue2, &exist);
    
    QPixmap pix = exist ? checkOkImage : checkNoImage;
    if (!pix.isNull()) {
        int x = option.rect.x() + (option.rect.width() - checkImageWidth) / 2;
        int y = option.rect.y() + (option.rect.height() - checkImageHeight) / 2;
        painter->drawPixmap(x, y, checkImageWidth, checkImageHeight, pix);
    }
    
    painter->restore();
}

void ElaDbDelegate::drawElaDisable(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    
    QString data = index.data(Qt::DisplayRole).toString();
    
    painter->setPen(eTheme->textSecondaryColor());
    painter->fillRect(option.rect, eTheme->isDarkMode() ? QColor(50, 50, 50) : QColor(240, 240, 240));
    painter->drawText(option.rect.adjusted(6, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, data);
    
    painter->restore();
}

void ElaDbDelegate::drawElaImagePath(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    painter->setRenderHint(QPainter::SmoothPixmapTransform);
    
    QString imagePath = index.data(Qt::DisplayRole).toString();
    
    if (!imagePath.isEmpty() && QFile::exists(imagePath)) {
        QPixmap pix;
        if (!QPixmapCache::find(imagePath, &pix)) {
            pix.load(imagePath);
            QPixmapCache::insert(imagePath, pix);
        }
        
        if (!pix.isNull()) {
            int margin = 2;
            QRect imageRect = option.rect.adjusted(margin, margin, -margin, -margin);
            
            if (imageKeepAspectRatio) {
                pix = pix.scaled(imageRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                int x = imageRect.x() + (imageRect.width() - pix.width()) / 2;
                int y = imageRect.y() + (imageRect.height() - pix.height()) / 2;
                painter->drawPixmap(x, y, pix);
            } else {
                painter->drawPixmap(imageRect, pix);
            }
        }
    } else {
        // 绘制占位符
        painter->setPen(eTheme->textSecondaryColor());
        painter->drawText(option.rect, Qt::AlignCenter, "无图片");
    }
    
    painter->restore();
}

void ElaDbDelegate::drawElaSerialNumber(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    
    int rowNumber = index.row() + 1;
    
    painter->setPen(eTheme->textColor());
    painter->drawText(option.rect, Qt::AlignCenter, QString::number(rowNumber));
    
    painter->restore();
}

QString ElaDbDelegate::getKeyValue(const QString &data, bool key) const
{
    for (int i = 0; i < delegateKey.count(); ++i) {
        QStringList list = delegateKey.at(i).split("-");
        if (list.count() == 2) {
            if (key) {
                if (list.at(0) == data) {
                    return list.at(1);
                }
            } else {
                if (list.at(1) == data) {
                    return list.at(0);
                }
            }
        }
    }
    return data;
}

void ElaDbDelegate::drawElaKey(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    painter->save();
    
    QString data = index.data(Qt::DisplayRole).toString();
    QString value = getKeyValue(data, true);
    
    painter->setPen(eTheme->textColor());
    painter->drawText(option.rect.adjusted(6, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, value);
    
    painter->restore();
}

void ElaDbDelegate::checkData(const QString &data, bool *exist) const
{
    *exist = false;
    if (checkType == "==") {
        *exist = (data == checkValue);
    } else if (checkType == ">") {
        *exist = (data.toDouble() > checkValue.toDouble());
    } else if (checkType == ">=") {
        *exist = (data.toDouble() >= checkValue.toDouble());
    } else if (checkType == "<") {
        *exist = (data.toDouble() < checkValue.toDouble());
    } else if (checkType == "<=") {
        *exist = (data.toDouble() <= checkValue.toDouble());
    } else if (checkType == "!=") {
        *exist = (data != checkValue);
    } else if (checkType == "contains") {
        *exist = data.contains(checkValue);
    }
}

void ElaDbDelegate::drawElaText(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    if (!checkText || checkColumn < 0) {
        return;
    }
    
    painter->save();
    
    QString checkValue2 = index.model()->data(index.model()->index(index.row(), checkColumn)).toString();
    bool exist = false;
    checkData(checkValue2, &exist);
    
    if (exist) {
        painter->fillRect(option.rect, checkBgColor);
        painter->setPen(checkTextColor);
        QString data = index.data(Qt::DisplayRole).toString();
        painter->drawText(option.rect.adjusted(6, 0, -6, 0), Qt::AlignVCenter | Qt::AlignLeft, data);
    }
    
    painter->restore();
}

void ElaDbDelegate::showZoomedImage(const QString &imagePath, const QPoint &globalPos)
{
    if (zoomDialog) {
        zoomDialog->close();
        zoomDialog->deleteLater();
    }
    
    QPixmap pix(imagePath);
    if (pix.isNull()) return;
    
    zoomDialog = new QDialog();
    zoomDialog->setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
    zoomDialog->setAttribute(Qt::WA_TranslucentBackground);
    
    QLabel *label = new QLabel(zoomDialog);
    pix = pix.scaled(imageZoomSize, imageZoomSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    label->setPixmap(pix);
    label->setStyleSheet(QString("background: %1; border-radius: 8px; padding: 5px;").arg(eTheme->surfaceColor().name()));
    
    QVBoxLayout *layout = new QVBoxLayout(zoomDialog);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(label);
    
    zoomDialog->adjustSize();
    
    // 计算位置，确保不超出屏幕
    QScreen *screen = QGuiApplication::screenAt(globalPos);
    if (screen) {
        QRect screenRect = screen->availableGeometry();
        int x = globalPos.x();
        int y = globalPos.y();
        
        if (x + zoomDialog->width() > screenRect.right()) {
            x = screenRect.right() - zoomDialog->width();
        }
        if (y + zoomDialog->height() > screenRect.bottom()) {
            y = screenRect.bottom() - zoomDialog->height();
        }
        
        zoomDialog->move(x, y);
    }
    
    zoomDialog->show();
}

void ElaDbDelegate::slot_valueChanged()
{
    emit valueChanged(checkedText);
}

void ElaDbDelegate::slot_valueChanged(int value)
{
    emit valueChanged(QString::number(value));
}

// Setter函数实现
void ElaDbDelegate::setDelegatePwd(bool pwd) { delegatePwd = pwd; }
void ElaDbDelegate::setDelegateEdit(bool edit) { delegateEdit = edit; }
void ElaDbDelegate::setDelegateEnable(bool enable) { delegateEnable = enable; }
void ElaDbDelegate::setDrawColorName(bool draw) { drawColorName = draw; }
void ElaDbDelegate::setDelegateMin(int min) { delegateMin = min; }
void ElaDbDelegate::setDelegateMax(int max) { delegateMax = max; }
void ElaDbDelegate::setDelegateColumn(int column) { delegateColumn = column; }
void ElaDbDelegate::setDelegateLevel(int level) { delegateLevel = level; }
void ElaDbDelegate::setDelegateType(const QString &type) { delegateType = type; }
void ElaDbDelegate::setDelegateKey(const QStringList &key) { delegateKey = key; }
void ElaDbDelegate::setDelegateValue(const QStringList &value) { delegateValue = value; }
void ElaDbDelegate::setCheckBoxText(const QString &checked, const QString &unchecked) { checkBoxChecked = checked; checkBoxUnchecked = unchecked; }
void ElaDbDelegate::setCheckColumn(int column) { checkColumn = column; }
void ElaDbDelegate::setCheckType(const QString &type) { checkType = type; }
void ElaDbDelegate::setCheckValue(const QString &value) { checkValue = value; }
void ElaDbDelegate::setCheckOkImage(const QPixmap &image) { checkOkImage = image; }
void ElaDbDelegate::setCheckNoImage(const QPixmap &image) { checkNoImage = image; }
void ElaDbDelegate::setCheckImageWidth(int width) { checkImageWidth = width; }
void ElaDbDelegate::setCheckImageHeight(int height) { checkImageHeight = height; }
void ElaDbDelegate::setCheckText(bool check) { checkText = check; }
void ElaDbDelegate::setCheckTextColor(const QColor &color) { checkTextColor = color; }
void ElaDbDelegate::setCheckBgColor(const QColor &color) { checkBgColor = color; }
void ElaDbDelegate::setImagePathColumn(const QString &column) { imagePathColumn = column; }
void ElaDbDelegate::setImageKeepAspectRatio(bool keep) { imageKeepAspectRatio = keep; }
void ElaDbDelegate::setImageClickZoom(bool enable) { imageClickZoom = enable; }
void ElaDbDelegate::setImageZoomSize(int size) { imageZoomSize = size; }
void ElaDbDelegate::setSerialNumberColumn(int column) { serialNumberColumn = column; }
void ElaDbDelegate::setShowSerialNumber(bool show) { showSerialNumber = show; }
