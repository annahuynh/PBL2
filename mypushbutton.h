#ifndef MYPUSHBUTTON_H
#define MYPUSHBUTTON_H

#include <QWidget>
#include <QColor>
#include <QRect>
#include <QString>
#include <QPixmap>

class MyPushButton : public QWidget
{
    Q_OBJECT

private:
    bool hasFocus;
    bool isHovered;
    bool isPressed;
    bool isLined;
    bool isOnlyText;
    QColor color_line;
    QColor color_bacground;
    QColor color_text;
    QString text;
    QFont font;
    QPixmap image;

public:
    explicit MyPushButton(QWidget* parent = nullptr);

    void setRect(const QRect& rec);
    void setColor(QColor line, QColor bacground, QColor text);
    void setText(const QString& text);
    bool setLined(bool line);
    void setFont(const QFont& );
    void setOnlyText(bool check);
    void setImage(const QString& link);

    QRect getRect() const { return rect(); }
    QColor getLineColor() const { return color_line; }
    QColor getBackgroundColor() const { return color_bacground; }
    QColor getTextColor() const { return color_text; }
    QString getText() const { return text; }
    bool getLined() const { return isLined; }
    bool getIsPressed() const { return isPressed; }
    bool getIsHovered() const { return isHovered; }
    bool getHasFocus() const { return hasFocus; }

signals:
    void clicked();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void focusInEvent(QFocusEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
};

#endif // MYPUSHBUTTON_H
