#ifndef NUM_H
#define NUM_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>

class Num : public QWidget
{
    Q_OBJECT

private:
    bool isClose;
    bool isHoverBar;
    bool isPress;
    bool isHover;
    int hoverPlush; // chỉ hiện 3 cột thôi, nhiều hơn phải dùng bar kéo
    int number;
    int sum;
    int value[10];
    QString list[10]; //name of rows

    QColor colorLine;
    QColor colorBacground;
    QColor colorText;

public:
    Num(QWidget* parrent);
    int getSum();

    void setColor(QColor line, QColor bac, QColor text);
    void setNumber(int number);
    void setName(QString* list);

    void clear();
    QString operator[] (int i);

protected:
    void paintEvent(QPaintEvent* e);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);
};

#endif // NUM_H
