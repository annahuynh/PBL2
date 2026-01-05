#ifndef FLIGHT_H
#define FLIGHT_H

#include <QWidget>
#include <QPainter>
#include <QPixmap>
#include <mypushbutton.h>
#include <mylineedit.h>
#include <mycombobox.h>

class flight_Widget1;
class flight_Widget2;

class Flight {

private:
    friend class flight_Widget1;
    friend class flight_Widget2;


protected:
    QString lo_from;
    QString lo_to;
    QString time_go;
    QString time_end;
    QString day;
    QString flight_code;

public:
    Flight();
    Flight(const Flight& );
    Flight(const QString& flightCode, const QString& lo_from, const QString& lo_to, const QString& time_go, const QString& time_end, const QString& day);
    virtual ~Flight();
    friend QTextStream& operator>> (QTextStream& , Flight& );
    friend QTextStream& operator<< (QTextStream& , Flight& );
    QString operator() ();
    QString infor();
    Flight& operator= (const Flight& );
    bool operator== (QString& );
    bool operator== (const Flight& );
    bool Equal(const QString& , const QString& , const QString& );
    int size();
    void adjust_day(QString& );

    QString current_flight_code();
    QString current_time();
    QString getFrom();
    QString getTo();
    QString getDate();
    QString getTimeGo();
    QString getTimeEnd();

    void setFrom(const QString& newFrom) { lo_from = newFrom; }
    void setTo(const QString& newTo) { lo_to = newTo; }
    void setDepartureTime(const QString& newTime) { time_go = newTime; }
    void setReturnTime(const QString& newTime) { time_end = newTime; }
    void setDay(const QString& newDay) {day = newDay;}

};

class flight_Widget1 : public QWidget {
    Q_OBJECT

private:
    MyPushButton* re;
    MyPushButton* enter;

    MyLineEdit* line1;
    MyLineEdit* line2;

    Flight* F;

    bool timeGo;
    bool timeEnd;
    bool isAll;

public:
    flight_Widget1(QWidget* parrent);

    void addFlight(Flight* F);
    void clear();

protected:
    void paintEvent(QPaintEvent* e);

signals:
    void back();
    void success();

};

class flight_Widget2 : public QWidget {
    Q_OBJECT

private:
    MyPushButton* re;
    MyPushButton* enter;

    MyLineEdit* line1;
    MyLineEdit* line2;

    MyComboBox* cbox1;
    MyComboBox* cbox2;

    bool timeGo;
    bool timeEnd;
    bool isAll;
    bool isSame;

public:
    flight_Widget2(QWidget* parrent);

    void addFlight(Flight* F);
    void clear();

protected:
    void paintEvent(QPaintEvent* e);

signals:
    void back();
    void success(Flight );
};

#endif // FLIGHT_H
