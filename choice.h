#ifndef CHOICE_H
#define CHOICE_H

#include <QWidget>
#include "mypushbutton.h"
#include <QPainter>
#include <QPixmap>

class Choice : public QWidget
{
    Q_OBJECT

private:
    MyPushButton* Y;
    MyPushButton* N;

    QString text;

public:
    explicit Choice(QWidget *parent = nullptr);

    void setText(QString );

protected:
    void paintEvent(QPaintEvent* );

signals:
    void yes();
    void no();

public slots:
    void chosen();

};

#endif // CHOICE_H
