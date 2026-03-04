#ifndef ELADBDELEGATE_H
#define ELADBDELEGATE_H

/**
 * ElaDbDelegate - 基于DbDelegate的Ela主题版本
 * 继承自原版DbDelegate，使用ElaTheme颜色系统
 */

#include <QStyledItemDelegate>
#include <QPixmap>
#include <QDialog>
#include <QLabel>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <QFile>
#include <QPainter>
#include "ElaTheme.h"

class QCheckBox;
class QPushButton;
class QProgressBar;

class ElaDbDelegate : public QStyledItemDelegate
{
    Q_OBJECT

public:
    explicit ElaDbDelegate(QObject *parent = nullptr);
    ~ElaDbDelegate();

protected:
    bool eventFilter(QObject *object, QEvent *event) override;
    int getLevel(const QModelIndex &index) const;
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    
    // Ela主题绘制函数
    void drawElaBg(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaCheckBox(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaPushButton(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaProgressBar(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaColor(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaLineEdit(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaPixmap(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaDisable(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaImagePath(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaSerialNumber(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaKey(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void drawElaText(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const;
    
    QString getKeyValue(const QString &data, bool key) const;
    void checkData(const QString &data, bool *exist) const;

private:
    bool delegatePwd;
    bool delegateEdit;
    bool delegateEnable;
    bool drawColorName;

    int delegateMin;
    int delegateMax;

    int delegateColumn;
    int delegateLevel;
    QString delegateType;
    QStringList delegateKey;
    QStringList delegateValue;

    QString checkBoxChecked;
    QString checkBoxUnchecked;

    int checkColumn;
    QString checkType;
    QString checkValue;
    QPixmap checkOkImage;
    QPixmap checkNoImage;
    int checkImageWidth;
    int checkImageHeight;

    bool checkText;
    QColor checkTextColor;
    QColor checkBgColor;

    QPoint mousePoint;
    bool mousePressed;
    QString checkedText;

    QCheckBox *checkBox;
    QPushButton *pushButton;
    QProgressBar *progressBar;

    QString imagePathColumn;
    bool imageKeepAspectRatio;
    bool imageClickZoom;
    int imageZoomSize;

    int serialNumberColumn;
    bool showSerialNumber;

    QDialog *zoomDialog;

private:
    void showZoomedImage(const QString &imagePath, const QPoint &globalPos);
    void applyElaStyle();

private slots:
    void slot_valueChanged();
    void slot_valueChanged(int value);
    void onThemeChanged(ElaThemeType::ThemeMode mode);

public:
    // 设置函数
    void setDelegatePwd(bool delegatePwd);
    void setDelegateEdit(bool delegateEdit);
    void setDelegateEnable(bool delegateEnable);
    void setDrawColorName(bool drawColorName);

    void setDelegateMin(int delegateMin);
    void setDelegateMax(int delegateMax);

    void setDelegateColumn(int delegateColumn);
    void setDelegateLevel(int delegateLevel);
    void setDelegateType(const QString &delegateType);
    void setDelegateKey(const QStringList &delegateKey);
    void setDelegateValue(const QStringList &delegateValue);

    void setCheckBoxText(const QString &checkBoxChecked, const QString &checkBoxUnchecked);

    void setCheckColumn(int checkColumn);
    void setCheckType(const QString &checkType);
    void setCheckValue(const QString &checkValue);
    void setCheckOkImage(const QPixmap &checkOkImage);
    void setCheckNoImage(const QPixmap &checkNoImage);
    void setCheckImageWidth(int checkImageWidth);
    void setCheckImageHeight(int checkImageHeight);

    void setCheckText(bool checkText);
    void setCheckTextColor(const QColor &checkTextColor);
    void setCheckBgColor(const QColor &checkBgColor);

    void setImagePathColumn(const QString &column);
    void setImageKeepAspectRatio(bool keep);
    void setImageClickZoom(bool enable);
    void setImageZoomSize(int size);

    void setSerialNumberColumn(int column);
    void setShowSerialNumber(bool show);

signals:
    void mouseAction(int actionType, bool rightButton);
    void valueChanged(const QString &value);
    void buttonClicked(int btnIndex, const QModelIndex &index);
};

#endif // ELADBDELEGATE_H
