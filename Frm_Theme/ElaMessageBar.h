#ifndef ELAMESSAGEBAR_H
#define ELAMESSAGEBAR_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QPropertyAnimation>

// 消息类型
namespace ElaMessageBarType {
    enum MessageMode {
        Success,
        Warning,
        Information,
        Error
    };
    enum PositionPolicy {
        Top,
        TopLeft,
        TopRight,
        Bottom,
        BottomLeft,
        BottomRight
    };
}

class ElaMessageBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal opacity READ opacity WRITE setOpacity)
    Q_PROPERTY(qreal progress READ progress WRITE setProgress)

public:
    static void success(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent = nullptr);
    static void warning(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent = nullptr);
    static void information(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent = nullptr);
    static void error(ElaMessageBarType::PositionPolicy policy, const QString &title, const QString &text, int displayMsec, QWidget* parent = nullptr);
    
    // 数据库操作消息 - 自动使用Top位置
    static void dbSuccess(const QString &title, const QString &text, int displayMsec = 0, QWidget* parent = nullptr);
    static void dbWarning(const QString &title, const QString &text, int displayMsec = 0, QWidget* parent = nullptr);
    static void dbInfo(const QString &title, const QString &text, int displayMsec = 0, QWidget* parent = nullptr);
    static void dbError(const QString &title, const QString &text, int displayMsec = 0, QWidget* parent = nullptr);
    
    /** @brief 设置默认显示时间（毫秒） */
    static void setDefaultDisplayMsec(int msec) { s_defaultDisplayMsec = msec; }
    static int defaultDisplayMsec() { return s_defaultDisplayMsec; }

    qreal opacity() const { return m_opacity; }
    void setOpacity(qreal opacity) { m_opacity = opacity; update(); }
    
    qreal progress() const { return m_progress; }
    void setProgress(qreal progress) { m_progress = progress; update(); }

protected:
    void paintEvent(QPaintEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    explicit ElaMessageBar(ElaMessageBarType::PositionPolicy policy, ElaMessageBarType::MessageMode mode,
                          const QString &title, const QString &text, int displayMsec, QWidget* parent);
    ~ElaMessageBar();
    
    void startAnimation();
    void closeAnimation();
    
    ElaMessageBarType::PositionPolicy m_policy;
    ElaMessageBarType::MessageMode m_mode;
    QString m_title;
    QString m_text;
    qreal m_opacity;
    qreal m_progress;           ///< 进度条进度 (1.0 -> 0.0)
    int m_displayMsec;
    QPushButton *m_closeBtn;
    QTimer *m_timer;
    QPropertyAnimation *m_progressAnim;  ///< 进度条动画
    bool m_isClosing;
    
    static int s_defaultDisplayMsec;  ///< 默认显示时间
};

#endif // ELAMESSAGEBAR_H
