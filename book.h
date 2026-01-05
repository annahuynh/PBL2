#ifndef BOOK_H
#define BOOK_H

#include <QWidget>
#include "f_ticket.h"
#include <QStackedWidget>
#include "mycombobox.h"
#include "mylineedit.h"
#include "mypushbutton.h"
#include "passenger.h"
#include "flight.h"
#include "start.h"
#include "mylinkedlist.h"
#include "num.h"
#include "QDateEdit"

class book_mainWidget;
class book_Widget1;
class book_Widget2;
class book_Widget3;
class book_Widget4;
class book_Widget5;
class book_Seat;
class book_chooseagain;
class book_ConfirmPrice;
class book_Transfer;
class book_Upgrade;
class book_noPassenger;

struct Seat {
    QString seatNumber;    // "A1", "B2", etc.
    QString seatType;      // "Economy", "Business"

    bool isAvailable;      // true/false
    bool isSelected;       // true/false
    double price;          // Giá vé

    QRect geometry;       // Vị trí và kích thước trên widget

    Seat() {
        seatNumber = "";
        seatType = "";
        isAvailable = false;
        isSelected = false;
        price = 0;

    }
    Seat(QString seatNumber, QString seatType, double price) {
        this->seatNumber = seatNumber;
        this->seatType = seatType;
        this->price = price;
        isAvailable = true;
        isSelected = true;
    }
};

struct priceLine {
    QString from;
    QString to;
    int price;

    priceLine() {
        from = "";
        to = "";
        price = 0;
    }
};

class Book  {

    struct person {
        QString name;
        QString dob; //date of birth
        QString ID; //CCCD
        QString title;
        QString type;
        QString code_tic;
        QString code_tic2;
        Seat seat;
        Seat seat2;

        person() {
            name = "";
            dob = "";
            ID = "";
            title = "";
            type = "";
            code_tic = "";
            code_tic2 = "";

            seat = Seat();
            seat2 = Seat();
        }
    };

    int member;
    int memberBaby;
    person p[6];
    QString  Firstplace;
    QString destination;
    QString sf_Firstplace; //stand for
    QString sf_destination;
    QString day;
    QString day2;
    int mode;
    Passenger *passenger;
    QString codePassenger;
    int usedPoint;
    QString code_book;

    Flight f_flight;
    Flight d_flight;

    MyLinkedList<Passenger>* list;
    MyLinkedList<F_ticket>* listTicket;
    MyLinkedList<priceLine>* listPrice;

    friend class book_mainWidget;
    friend class book_Widget1;
    friend class book_Widget2;
    friend class book_Widget3;
    friend class book_Widget4;
    friend class book_Widget5;
    friend class book_Seat;
    friend class book_chooseagain;
    friend class book_ConfirmPrice;
    friend class book_Transfer;
    friend class book_Upgrade;
    friend class book_noPassenger;

    bool isUpgrade;
    F_ticket* Baby;
    F_ticket* upFlight;

public:
    Book(Passenger *);
    QString Day(const QString& );
    void clear();

    void addBookCode();
    void addBookTicket(int i);
    void addList(MyLinkedList<Passenger>* list);
    void addTickets(MyLinkedList<F_ticket>* list);
    void addPassenger(Passenger* P);

    void setUpgrade(Passenger* P, F_ticket* F, F_ticket* Baby);

    bool isSignedIn();

};

class book_Widget1 : public QWidget {
    Q_OBJECT

private:
    Num *num;
    MyComboBox *c_Firstplace;
    MyComboBox *c_Destination;
    QDateEdit *c_day;
    MyPushButton *button;
    MyPushButton *roundTrip;
    MyPushButton *re;

    Book* book;

    bool isDay;
    bool isFromTo;

public:
    //one way
    book_Widget1(QWidget* , Book& );
    void clear();

protected:
    void paintEvent(QPaintEvent* );

signals:
    void find();
    void change();
    void back();
};

class book_Widget2 : public QWidget {
    Q_OBJECT

private:
    Num *num;
    MyComboBox *c_Firstplace;
    MyComboBox *c_Destination;
    QDateEdit *c_day;
    QDateEdit *c_day2;
    MyPushButton *button;
    MyPushButton *oneWay;
    MyPushButton *re;

    Book* book;

    bool isDay;
    bool isFromTo;

public:
    //return way
    book_Widget2(QWidget* , Book& );
    void clear();

protected:
    void paintEvent(QPaintEvent* );

signals:
    void find();
    void change();
    void back();
};

class book_Widget3 : public QWidget {
    Q_OBJECT

private:
    Book* book;
    MyLinkedList<Flight> l;
    Flight list[6];
    int number;
    friend class book_mainWidget;

    QPoint current_pos_clicked;
    QPoint current_pos;
    bool isPressed;
    bool isHovered;

    int current_i;

    MyPushButton *re;
    MyPushButton* again;

public:
    //danh sách chuyến bay
    book_Widget3(QWidget* , Book& );

    void setChooseAgain();

protected:
    void paintEvent(QPaintEvent* );
    void mousePressEvent(QMouseEvent* );
    void mouseReleaseEvent(QMouseEvent* );
    void mouseMoveEvent(QMouseEvent* );
    void enterEvent(QEnterEvent* );
    void leaveEvent(QEvent* );

signals:
    void clicked();
    void back();
    void chooseAgain();
};

class book_Widget4 : public QWidget {
    Q_OBJECT

private:
    MyPushButton *button1;
    MyPushButton *button2;

    MyLineEdit *line1;
    QDateEdit *line2;
    MyLineEdit *line3;
    MyComboBox *c_title;

    MyLineEdit *line4;
    QDateEdit *line5;
    MyComboBox *c_title2;

    Book *book;
    int i;

    bool isName;
    bool isDay;
    bool isCIC;
    bool isAll;
    bool isBaby;

    bool isName2;
    bool isDay2;

public:
    //Điền thông tin (nhiều người)
    book_Widget4(QWidget* , Book& );
    void clear();
    void setButton();

protected:
    void paintEvent(QPaintEvent* );

signals:
    void success();

};

class book_Seat : public QWidget {
    Q_OBJECT

private:
    Seat seats[180];  // Ma trận ghế 2D
    int number;
    int number_choice; // số ghế phải chọn
    int number_bookedSeat; // số ghế đã chọn rồi
    QString flightCode; //mã chuyến bay, mở tên file, nếu file không có thì báo ok
    QString day;
    QString timego;

    int currentSeat;
    int hoverSeat;

    bool isPressed;
    bool isHovered;

    int result[10];
    int num_result;

    Book* B;

    MyPushButton *enter;
    MyPushButton *back;

public:
    book_Seat(QWidget* parrent, Book& B);
    void addSeats(QString nameFlight, QString day, QString timego);
    int adjustPrice(int price);
    void saveToFile();
    void clear();
    void deleteBooked(F_ticket);

    bool isEnough();

protected:
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);
    void mouseMoveEvent(QMouseEvent* e);
    void keyPressEvent(QKeyEvent* e);
    void paintEvent(QPaintEvent* e);

signals:
    void out();
    void success();
    void b();
};

class book_chooseagain : public QWidget {
    Q_OBJECT

private:
    Book* B;

    QDateEdit* day;
    MyPushButton* enter;
    MyPushButton* re;

public:
    book_chooseagain(QWidget* parrent, Book& B);

    void setDay();

signals:
    void back();
    void ok();

protected:
    void paintEvent(QPaintEvent* e);

};

class book_ConfirmPrice : public QWidget {
    Q_OBJECT

private:
    Book* B;
    int sumPrice;
    int discoutPrice;

    MyLineEdit *line1;

    MyPushButton *cont; //continue
    MyPushButton *back;
    MyPushButton *signIn;

    bool isOnlyNum;
    bool isBigger;
    bool isMax;

public:
    book_ConfirmPrice(QWidget* parrent, Book& B);
    void adjustState();

signals:
    void next(int sum);
    void sign_in();
    void b();

protected:
    void paintEvent(QPaintEvent* e);

};

class book_Transfer : public QWidget {
    Q_OBJECT

private:
    MyPushButton *button1;
    Book* B;
    int sum;

public:
    book_Transfer(QWidget* parrent, Book& B);
    void addPrice(int sum);

protected:
    void paintEvent(QPaintEvent* e);

signals:
    void ok();
};

class book_noPassenger : public QWidget {
    Q_OBJECT

private:
    MyLineEdit* email;
    MyLineEdit* phone;
    MyPushButton* enter;

    Book* B;

    bool isPhone;
    bool isAll;

public:
    book_noPassenger(QWidget* , Book& );

    void clear();

signals:
    void ok();

protected:
    void paintEvent(QPaintEvent* );

};

class book_mainWidget : public QWidget {
    Q_OBJECT

private:
    QStackedWidget *s;
    Book *book;
    int sum;

public:
    book_mainWidget(QWidget* , Book& );

signals:
    void ready(Passenger* P);
    void back(Passenger* P);

};

class book_Upgrade : public QWidget {
    Q_OBJECT

private:
    QStackedWidget* s;
    book_Seat* s1;
    book_ConfirmPrice* s2;
    book_Transfer* s3;

    Book* B;

    MyLinkedList<F_ticket>* list;

public:
    book_Upgrade(QWidget* parrent, Book& B, MyLinkedList<F_ticket>*list);
    void addFlight(Flight);
    bool isPassenger();

signals:
    void back();
    void success(bool isBaby);

};

#endif // BOOK_H
