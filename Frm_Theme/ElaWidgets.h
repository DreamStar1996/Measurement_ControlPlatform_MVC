#ifndef ELAWIDGETS_H
#define ELAWIDGETS_H

#include <QComboBox>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QSlider>
#include <QPushButton>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTableView>
#include <QMenu>
#include <QLabel>
#include <QProxyStyle>
#include <QPainter>
#include <QStyleOption>
#include "ElaTheme.h"

// ==================== ElaComboBox ====================
class ElaComboBox : public QComboBox
{
    Q_OBJECT
public:
    explicit ElaComboBox(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaCheckBox ====================
class ElaCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    explicit ElaCheckBox(QWidget* parent = nullptr);
    explicit ElaCheckBox(const QString& text, QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaSpinBox ====================
class ElaSpinBox : public QSpinBox
{
    Q_OBJECT
public:
    explicit ElaSpinBox(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaDoubleSpinBox ====================
class ElaDoubleSpinBox : public QDoubleSpinBox
{
    Q_OBJECT
public:
    explicit ElaDoubleSpinBox(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaSlider ====================
class ElaSlider : public QSlider
{
    Q_OBJECT
public:
    explicit ElaSlider(QWidget* parent = nullptr);
    explicit ElaSlider(Qt::Orientation orientation, QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaPushButton ====================
class ElaPushButton : public QPushButton
{
    Q_OBJECT
public:
    explicit ElaPushButton(QWidget* parent = nullptr);
    explicit ElaPushButton(const QString& text, QWidget* parent = nullptr);
    
    void setLightStyle(const QString& bgColor, const QString& hoverColor);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    bool m_isHovered = false;
    QString m_bgColor;
    QString m_hoverColor;
};

// ==================== ElaLineEdit ====================
class ElaLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit ElaLineEdit(QWidget* parent = nullptr);
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaPlainTextEdit ====================
class ElaPlainTextEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit ElaPlainTextEdit(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
};

// ==================== ElaTableView ====================
class ElaTableView : public QTableView
{
    Q_OBJECT
public:
    explicit ElaTableView(QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
};

// ==================== ElaMenu ====================
class ElaMenu : public QMenu
{
    Q_OBJECT
public:
    explicit ElaMenu(QWidget* parent = nullptr);
    explicit ElaMenu(const QString& title, QWidget* parent = nullptr);
    
public slots:
    void updateStyle();
};

// ==================== ElaText ====================
class ElaText : public QLabel
{
    Q_OBJECT
    Q_PROPERTY(int textPixelSize READ textPixelSize WRITE setTextPixelSize)
    
public:
    explicit ElaText(QWidget* parent = nullptr);
    explicit ElaText(const QString& text, QWidget* parent = nullptr);
    
    int textPixelSize() const { return m_textPixelSize; }
    void setTextPixelSize(int size);
    
    void setTextStyle(ElaThemeType::ThemeMode mode);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    int m_textPixelSize = 12;
};

// ==================== ElaIconButton ====================
class ElaIconButton : public QPushButton
{
    Q_OBJECT
public:
    explicit ElaIconButton(QWidget* parent = nullptr);
    explicit ElaIconButton(const QIcon& icon, QWidget* parent = nullptr);
    
    void setIconSize(int size);
    void setCircular(bool circular);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    
private:
    bool m_isHovered = false;
    bool m_isCircular = false;
    int m_iconSize = 16;
};

// ==================== ElaToolButton ====================
class ElaToolButton : public QPushButton
{
    Q_OBJECT
public:
    explicit ElaToolButton(QWidget* parent = nullptr);
    
    void setToolButtonStyle(Qt::ToolButtonStyle style);
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    Qt::ToolButtonStyle m_style = Qt::ToolButtonIconOnly;
};

// ==================== ElaCalendarPicker ====================
#include <QDateEdit>
#include <QCalendarWidget>

class ElaCalendarPicker : public QDateEdit
{
    Q_OBJECT
public:
    explicit ElaCalendarPicker(QWidget* parent = nullptr);
    
    void setSelectedDate(const QDate& date);
    QDate selectedDate() const;
    
public slots:
    void updateStyle();
    
protected:
    void paintEvent(QPaintEvent* event) override;
    
private:
    void setupCalendarStyle();
};

#endif // ELAWIDGETS_H
