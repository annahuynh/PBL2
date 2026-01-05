#include "num.h"

Num::Num(QWidget* parrent) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    isClose = true;
    isHoverBar = false;
    isPress = false;

    hoverPlush = -1;
    number = 0;
    sum = 0;

    lower();

    for (int i = 0; i < 10; i++) value[i] = 0;

    for (int i = 0; i < 10; i++) list[i] = "";

    colorLine = Qt::black;
    colorBacground = Qt::white;
    colorText = Qt::black;
}

void Num::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int h = height() * 1.5 / 4.5;
    QRect bar(0, 0, width(), h);
    if (isHoverBar) p.fillRect(bar, QBrush(colorBacground.darker(120)));
    else p.fillRect(bar, QBrush(colorBacground));

    QFont font;
    font.setPointSize(h * 0.4);
    p.setFont(font);


    QPen pen2;
    pen2.setColor(colorLine);

    QPen pen3;
    pen3.setColor(colorText);

    p.setPen(pen2);
    p.drawRect(bar);

    p.setPen(pen3);
    p.drawText(bar, Qt::AlignCenter, QString::number(sum));

    font.setPointSize(h * 0.4 / 1.5);
    p.setFont(font);

    QPointF points[3] = {
        QPointF(width() - 20, h / 2 - 3),
        QPointF(width() - 10, h / 2 - 3),
        QPointF(width() - 15, h / 2 + 3)
    };
    p.drawPolygon(points, 3);

    if (!isClose) {
        for (int i = 0; i < number; i++) {
            QRect box(0, h + (h / 1.5) * i, width(), h / 1.5);
            QRect plush1(0, box.y(), 30, h / 1.5), plush2(width() - 30, box.y(), 30, h / 1.5);
            p.fillRect(box, QBrush(colorBacground));

            p.setPen(pen2);
            p.drawRect(box);

            p.drawEllipse(plush1);
            p.drawEllipse(plush2);

            p.drawText(plush1, Qt::AlignHCenter | Qt::AlignLeft, "-");
            p.drawText(plush2, Qt::AlignHCenter | Qt::AlignLeft, "+");

            QString s = list[i];
            s.append(": ");
            s.append(QString::number(value[i]));
            p.setPen(pen3);
            p.drawText(box, Qt::AlignHCenter | Qt::AlignLeft, s);

        }

        if (hoverPlush > 0) {
            QColor color;
            if (isPress) color = colorBacground.darker(150);
            else color = colorBacground.darker(120);
            p.setBrush(QBrush(color));
            p.setPen(colorLine.darker(120));
            if (hoverPlush % 2) {
                int i = (hoverPlush + 1) / 2 - 1;
                QRect plush1(0, h + (h / 1.5) * i, 30, h / 1.5);
                p.drawEllipse(plush1);
                p.drawText(plush1, Qt::AlignHCenter | Qt::AlignLeft, "-");

            }
            else {
                int i = (hoverPlush) / 2 - 1;
                QRect plush2(width() - 30, h + (h / 1.5) * i, 30, h / 1.5);
                p.drawEllipse(plush2);
                p.drawText(plush2, Qt::AlignHCenter | Qt::AlignLeft, "+");
            }
        }
    }
}

void Num::mousePressEvent(QMouseEvent* e) {
    int h = height() * 1.5 / 4.5;
    if (isClose) {
        QRect rec(0, 0, width(), h);
        if (rec.contains(e->pos())) {
            isClose = false;
            raise();
        }
    }
    else {
        QRect rec(0, 0, width(), h);
        if (rec.contains(e->pos())) {
            isClose = true;
            lower();
        }
        else {
            int index = (e->pos().y() - h) / (h / 1.5) + 1;
            if (index > number) {
                hoverPlush = 0;
                isClose = true;
                lower();
                update();
                return;
            }
            if (index < 1) {
                hoverPlush = 0;
                isClose = true;
                lower();
                update();
                return;
            }
            if (QRect(width() - 30, 0, 30, height()).contains(e->pos())) {
                hoverPlush = index * 2;
                isPress = true;
            }
            else if (QRect(0, 0, 30, height()).contains(e->pos())) {
                hoverPlush = index * 2 - 1;
                isPress = true;
            }
            else hoverPlush = 0;
        }
    }
    update();
}

void Num::mouseReleaseEvent(QMouseEvent* e) {
    int h = height() * 1.5 / 4.5;
    if (isPress) {
        int index = (e->pos().y() - h) / (h / 1.5) + 1;
        int currentPlush;
        if (index > number) {
            isPress = false;
            isClose = true;
            lower();
            hoverPlush = 0;
            update();
            return;
        }
        if (index < 1) {
            isPress = false;
            hoverPlush = 0;
            isClose = true;
            lower();
            update();
            return;
        }
        if (QRect(width() - 30, 0, 30, height()).contains(e->pos())) {
            currentPlush = index * 2;
            if (currentPlush == hoverPlush && sum < 10) {
                value[currentPlush / 2 - 1] ++;
                if (number == 3) {
                    if (value[0] < value[2]) {
                        value[2]--;
                        sum--;
                    }
                }
                sum++;
            }
        }
        else if (QRect(0, 0, 30, height()).contains(e->pos())) {
            currentPlush = index * 2 - 1;
            if (currentPlush == hoverPlush && sum > 0 && value[(currentPlush + 1) / 2 - 1] > 0) {
                value[(currentPlush + 1) / 2 - 1] --;
                sum--;
            }
        }
        else hoverPlush = 0;
    }
    isPress = false;
    update();
}

void Num::mouseMoveEvent(QMouseEvent* e) {
    int h = height() * 1.5 / 4.5;
    QRect rec(0, 0, width(), h);
    if (rec.contains(e->pos())) {
        isHoverBar = true;
        hoverPlush = 0;
    }
    else {
        isHoverBar = false;
        int index = (e->pos().y() - h) / (h / 1.5) + 1;
        if (index > number) {
            hoverPlush = 0;
        }
        if (index < 1) {
            hoverPlush = 0;
        }
        if (QRect(width() - 30, 0, 30, height()).contains(e->pos())) {
            hoverPlush = index * 2;
        }
        else if (QRect(0, 0, 30, height()).contains(e->pos())) {
            hoverPlush = index * 2 - 1;
        }
        else hoverPlush = 0;
    }
    update();
}

void Num::setNumber(int number) {
    this->number = number;
}

void Num::setName(QString* list) {
    for (int i = 0; i < number; i++) this->list[i] = list[i];
}

QString Num::operator[] (int i) {
    int s = 0;
    for (int j = 0; j < number; j++) {
        if (i < value[j] + s) return list[j];
        s += value[j];
    }
    return "";
}

void Num::setColor(QColor line, QColor bac, QColor text) {
    colorLine = line;
    colorBacground = bac;
    colorText = text;
}

void Num::clear() {
    this->sum = 0;
    for (int i = 0; i < number; i++) value[i] = 0;
}

int Num::getSum() {
    return this->sum;
}
