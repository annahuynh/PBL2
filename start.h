#ifndef START_H
#define START_H

#include <QWidget>
#include "mypushbutton.h"
#include <QStackedWidget>
#include "passenger.h"
#include "mylineedit.h"
#include "admin.h"
#include "choice.h"

class signIn : public QWidget {
    Q_OBJECT
private:
    MyLinkedList<Passenger> *list;
    MyLinkedList<Admin> *list2;
    MyLineEdit *line1;
    MyLineEdit *line2;
    MyPushButton *button;
    MyPushButton* re;

    bool isError;

public:
    signIn(QWidget* , MyLinkedList<Passenger> &list , MyLinkedList<Admin>* list2 = NULL);
    void clear();

protected:
    void paintEvent(QPaintEvent* );

signals:
    void success(Passenger& );
    void success2(Admin& );
    void back();

};

class signUp : public QWidget {
    Q_OBJECT

private:
    MyLinkedList<Passenger> *list;
    MyLinkedList<Admin> *list2;

    MyLineEdit *line1;
    MyLineEdit *line2;
    MyLineEdit *line3;
    MyLineEdit *line4;
    MyLineEdit *line5;
    MyPushButton *button;
    MyPushButton* re;

    bool isAccName;
    bool isPhone;
    bool isPass;
    bool isSame;
    bool isAll;

public:
    signUp(QWidget* , MyLinkedList<Passenger>& );
    void clear();

protected:
    void paintEvent(QPaintEvent* );

signals:
    void success(Passenger );
    void back();
};

class Start : public QWidget
{
    Q_OBJECT

private:
    MyLinkedList<Passenger> *list;
    MyPushButton *button1;
    MyPushButton *button2;
    MyPushButton *book_button;
    MyLineEdit* search;

public:
    explicit Start(QWidget* parent , MyLinkedList<Passenger> &list);
    void clear();

protected:
    void paintEvent(QPaintEvent* );

signals:
    void in();
    void up();
    void book();
    void find(QString bookCode);

public slots:
    void sign_in();
    void sign_up();
};

class start_findTicket : public QWidget {
    Q_OBJECT

private:
    F_ticket searchList[10];
    MyLinkedList<F_ticket>* list;
    MyLinkedList<Passenger>* list2;
    F_ticket *delFlight;
    F_ticket *delChildren;

    int firstIndex;
    int hoverIndex;
    int number;
    int y_scrollBar;
    int new_p;
    int old_p;

    bool isPressed;
    bool isPressedScrollBar;
    bool isSearch;

    MyPushButton* button1;
    MyPushButton* button2;
    MyPushButton* button3;
    MyPushButton* button4;
    MyPushButton* button5;
    MyPushButton* button6;
    MyPushButton* button7;
    MyPushButton* button8;
    MyPushButton* button9;
    MyPushButton* button10;

public:
    //Lớp
    start_findTicket(QWidget* parrent, MyLinkedList<F_ticket>* , MyLinkedList<Passenger>* );
    void setButton();
    void clear();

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

public slots:
    void addTicket(QString );

};

class start_mainWidget : public QWidget {
    Q_OBJECT

private:
    MyLinkedList<Passenger> *list;
    MyLinkedList<Admin> *list2;
    QStackedWidget *s;
    Start *s1;
    signIn *s2;
    signUp *s3;
    start_findTicket *s4;
    ticketWidget* s5;
    Choice* s6;
    Passenger_mess *s7;

    MyPushButton* back;

public:
    start_mainWidget(MyLinkedList<Passenger>& , MyLinkedList<Admin>&, MyLinkedList<F_ticket>& , QWidget *parent = nullptr);
    void clear();

signals:
    void change(Passenger& P);
    void change2(Admin& A);
    void upgrade(F_ticket* );
    void doubleUpgrade(F_ticket* f1, F_ticket* f2);
    void deleteTicket(F_ticket);
    void book();
};

#endif // START_H
