#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H

#include <QWidget>
#include <QTimer>

class MyLineEdit : public QWidget
{
    Q_OBJECT

private:
    bool hasFocus;
    bool isHovered;
    bool isOnlyLine;
    QColor color_line;
    QColor color_bacground;
    QColor color_text;
    QFont f;
    QString text;
    int width;
    QTimer *cursorTimer;
    bool cursorVisible;
    bool isPassWord;

public:
    explicit MyLineEdit(QWidget *parent = nullptr);
    bool isLined;
    bool isFocus();
    bool isRound;
    void setRect(const QRect& rec);
    void setColor(QColor line, QColor bacground, QColor text);
    void setText(const QString& text);
    void setFont(const QFont& );
    void setPassWord(bool pass);
    void setOnlyLine(bool );
    void clear();
    QString currentText();

protected:
    void paintEvent(QPaintEvent* p);
    void mousePressEvent(QMouseEvent* e);
    void keyPressEvent(QKeyEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void enterEvent(QEnterEvent* e);
    void leaveEvent(QEvent* e);

signals:
    void returnPressed();
    void textChanged(const QString &text);
    void clickedOut();
};

#endif // MYLINEEDIT_H
