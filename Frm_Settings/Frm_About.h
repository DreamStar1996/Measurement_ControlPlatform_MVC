#ifndef FRM_ABOUT_H
#define FRM_ABOUT_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include "ElaTheme.h"

class Frm_About : public QDialog
{
    Q_OBJECT

public:
    explicit Frm_About(QWidget *parent = nullptr);
    ~Frm_About();

private:
    void setupUI();
    void updateTheme();
    
    QLabel *m_logoLabel;
    QLabel *m_titleLabel;
    QLabel *m_versionLabel;
    QLabel *m_descLabel;
    QLabel *m_authorLabel;
    QLabel *m_copyrightLabel;
    QPushButton *m_closeBtn;
};

#endif // FRM_ABOUT_H
