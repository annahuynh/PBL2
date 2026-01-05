#include "choice.h"


Choice::Choice(QWidget *parent)
    : QWidget{parent}
{
    this->setFocusPolicy(Qt::StrongFocus);
    //setAttribute(Qt::WA_TranslucentBackground);
    //setWindowFlags(Qt::FramelessWindowHint);

    text = "Choose one option!";

    QFont font;

    Y = new MyPushButton(this);
    Y->setGeometry((1440 - 400) / 2 + 40, (750 - 100) / 2 + 140, 60, 40);
    Y->setColor(QColor(32, 160, 214), QColor(32, 160, 214), Qt::white);
    Y->setText("Yes");
    Y->setFont(font);

    N = new MyPushButton(this);
    N->setGeometry((1440 - 400) / 2 + 300, (750 - 100) / 2 + 140, 60, 40);
    N->setColor(QColor(32, 160, 214), QColor(32, 160, 214), Qt::white);
    N->setText("No");
    N->setFont(font);

    this->setFocus();
    this->hide();

    connect(Y, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        emit yes();
        this->hide();
    });

    connect(N, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        emit no();
        this->hide();
    });
}

void Choice::paintEvent(QPaintEvent* ) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.fillRect(rect(), QBrush(QColor(250, 250, 250, 50)));

    QRect rec((1440 - 400) / 2, (750 - 100) / 2, 400, 200);
    p.fillRect(rec, QBrush(Qt::red));

    rec.adjust(10, 10, -10, -10);
    p.fillRect(rec, QBrush(QColor(255, 255, 255)));

    QRect rec1(rec.x() + 50, rec.y() + 40, 40, 40);

    p.setPen(QPen(Qt::red));
    p.setBrush(Qt::red);
    p.drawEllipse(rec1);

    QPen pen(Qt::white, 2);
    pen.setJoinStyle(Qt::RoundJoin);
    p.setPen(pen);

    QFont font;
    font.setPointSize(30);
    font.setBold(true);
    p.setFont(font);

    p.drawText(rec1, Qt::AlignCenter, "!");

    QRect rec2(rec1.x() + 40, rec1.y(), 300, 40);
    p.setPen(QPen(QColor(32, 160, 214).darker(150)));
    font.setPointSize(12);
    font.setBold(false);
    p.setFont(font);
    p.drawText(rec2, Qt::AlignCenter, text);

}

void Choice::chosen() {
    this->show();
    this->raise();
}

void Choice::setText(QString text) {
    this->text = text;
    update();
}
