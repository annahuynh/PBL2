#ifndef PASSENGER_H
#define PASSENGER_H

#include <QWidget>
#include <QStackedWidget>
#include "f_ticket.h"
#include "mylinkedlist.h"
#include "mypushbutton.h"
#include "mylineedit.h"
#include "choice.h"

class Passenger_Widget1;
class Passenger_Widget2;
class Passenger_Widget3;
class Passenger_Widget4;
class Passenger_mainWidget;

class Passenger_menu;

class Passenger {
    QString email;
    QString phone;
    QString name_acc;
    QString pass;

    int point;
    int num_acc;

    friend class Passenger_Widget1;
    friend class Passenger_Widget2;
    friend class Passenger_Widget3;
    friend class Passenger_Widget4;
    friend class Passenger_mainWidget;

    class Passenger_menu;

public:
    Passenger();
    Passenger(const QString& email, const QString& phone, const QString& name_acc, const QString& pass);
    Passenger(const Passenger& );

    Passenger& operator= (const Passenger& );
    friend QTextStream& operator>> (QTextStream& , Passenger& );
    friend QTextStream& operator<< (QTextStream& , Passenger& );

    bool isEmpty();
    bool operator== (Passenger );
    bool Equal(const QString& , const QString& );
    void adjustPoint(int extra);

    QString getName();
    int getPoint();
};

class Passenger_Widget1 : public QWidget{
    Q_OBJECT
private:
    Passenger* P;

public:
    //Lớp start
    Passenger_Widget1(QWidget* );
    void addPassenger(Passenger* );

protected:
    void paintEvent(QPaintEvent* );
};

class Passenger_Widget2 :  public QWidget {
    Q_OBJECT

private:
    Passenger* P;
    F_ticket* list;

    int firstIndex;
    int hoverIndex;
    int pressIndex;
    int currentIndex;
    int number;
    int numberSearch;
    int y_scrollBar;
    int new_p;
    int old_p;

    bool isPressed;
    bool isPressedScrollBar;

public:
    //Lớp
    Passenger_Widget2(QWidget* );
    void addFinalBookCode(MyLinkedList<F_ticket>* );
    void addPassenger(Passenger* );
    void clear();

protected:
    void paintEvent(QPaintEvent* p);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e) ;
    void mouseMoveEvent(QMouseEvent* e);
    void keyPressEvent(QKeyEvent *e);

signals:
    void detail(F_ticket& F);
};

class Passenger_Widget3 : public QWidget {
    Q_OBJECT

private:
    MyPushButton *enter_button;
    MyPushButton *delete_button;
    MyPushButton *cancel_button;

    MyLineEdit *line1;
    MyLineEdit *line2;
    MyLineEdit *line3;
    MyLineEdit *line4;
    MyLineEdit *line5;

    Passenger* P;

    bool isPhone;
    bool isPass;
    bool isDay;
    bool isSame;
    bool isRepair;
    bool fillAll;
    bool isTruePass;

public:
    //Lớp thông tin
    Passenger_Widget3(QWidget* );
    void addPassenger(Passenger* );
    void clear();

protected:
    void paintEvent(QPaintEvent* );

signals:
    void back();
    void del();
};

class Passenger_Widget4 : public QWidget{
    Q_OBJECT

private:
    Passenger* P;
    F_ticket searchList[10];
    MyLinkedList<F_ticket> list;
    F_ticket *delFlight;
    F_ticket *delChildren;

    int firstIndex;
    int hoverIndex;
    int numberSearch;
    int y_scrollBar;
    int new_p;
    int old_p;

    bool isPressed;
    bool isPressedScrollBar;
    bool isSearch;

    MyPushButton *button1;
    MyPushButton *button2;
    MyPushButton *button3;
    MyPushButton *button4;
    MyPushButton *button5;
    MyPushButton *button6;
    MyPushButton *button7;
    MyPushButton *button8;
    MyPushButton *button9;
    MyPushButton *button10;

    MyLineEdit *line1;


public:
    //Lớp
    Passenger_Widget4(QWidget* parrent, MyLinkedList<F_ticket>* );
    void addPassenger(Passenger* );
    void setButton();
    void clear();

    void addFlight(MyLinkedList<F_ticket>* );
    void deleteFlight();
    F_ticket getDeleteFlight();
    F_ticket getDeleteFlightChildren();

protected:
    void paintEvent(QPaintEvent* p);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e) ;
    void mouseMoveEvent(QMouseEvent* e);
    void keyPressEvent(QKeyEvent *e);

signals:
    void detail(F_ticket& F);
    void upgrade(F_ticket* );
    void doubleUpgrade(F_ticket* f1, F_ticket* f2);
    void request(ticketRequest );
    void del();
};

class Passenger_menu : public QWidget {
    Q_OBJECT

private:
    MyPushButton *button1;
    MyPushButton *button2;
    MyPushButton *button3;
    MyPushButton *button4;
    MyPushButton *button5;

public:
    Passenger_menu(QWidget* );

signals:
    void lastTicket();
    void book();
    void infor();
    void flight();
    void out();

protected:
    void paintEvent(QPaintEvent* );
};

class Passenger_mess : public QWidget {
    Q_OBJECT

private:
    MyPushButton* button;

public:
    Passenger_mess(QWidget* parrent);

protected:
    void paintEvent(QPaintEvent* );

signals:
    void ok();

public slots:
    void shw();

};

class Passenger_mainWidget : public QWidget {
    Q_OBJECT

private:
    Passenger* P;
    QStackedWidget* s;

    Passenger_Widget1 *s1;
    Passenger_Widget2 *s2;
    Passenger_Widget3 *s3;
    Passenger_Widget4 *s4;

    Choice *choice1;
    Choice *choice2;

    Passenger_mess *mess;

    Passenger_menu* bar;

    ticketWidget *s5;

public:
    Passenger_mainWidget(QWidget* parrent, MyLinkedList<F_ticket>* list);
    void addPassenger(Passenger* , MyLinkedList<F_ticket>* list);
    void up();

    Passenger* getPassenger();

signals:
    void out();
    void book(Passenger* P);
    void request(ticketRequest );
    void upgrade(F_ticket* );
    void doubleUpgrade(F_ticket* f1, F_ticket* f2);
    void deleteTicket(F_ticket);
    void del();
};

#endif // PASSENGER_H
