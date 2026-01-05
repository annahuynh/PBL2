#ifndef ADMIN_H
#define ADMIN_H

#include <QWidget>
#include "mypushbutton.h"
#include "mylinkedlist.h"
#include "mylineedit.h"
#include <QFile>
#include "f_ticket.h"
#include "flight.h"
#include <QTextStream>
#include <QStackedWidget>
#include <mycombobox.h>
#include <QTimeEdit>
#include <QDateEdit>

class admin_Widget1;
class admin_Widget2;
class admin_Widget3;
class admin_Widget4;
class admin_Widget5;
class admin_MainWidget;

struct codeFlight {
    QString from;
    QString to;
    QString code;

    codeFlight() {
        from = "";
        to = "";
        code = "";
    }

    friend QTextStream& operator>> (QTextStream& in, codeFlight& code);
};

class admin_EditFlight : public QWidget {
    Q_OBJECT

private:
    // Khai báo các LineEdit
    QString read_id;   // <--- Dòng mới thay thế line_id
    QString read_from;
    QString read_to;

    bool isSame;


    QDateEdit* day;

    // THAY THẾ LineEdit bằng QTimeEdit cho Thời gian
    QTimeEdit *time_dep;      // <--- DÒNG MỚI
    QTimeEdit *time_ret;      // <--- DÒNG MỚI

    // Khai báo các Button
    MyPushButton *button_save;
    MyPushButton *button_cancel;

    Flight* currentFlight; // Con trỏ đến chuyến bay đang chỉnh sửa

public:
    admin_EditFlight(QWidget* parrent, MyLinkedList<Flight> &F, MyLinkedList<F_ticket>* );
    void loadFlightData(Flight* F); // Hàm tải dữ liệu lên giao diện
    void clear();

protected:
    void paintEvent(QPaintEvent* e);

signals:
    void backToManageFlights(); // Signal quay về màn hình quản lý
    void flightEdited(Flight oldFlight, Flight newFlight); // Signal báo đã chỉnh sửa
};

class admin_InsertFlight : public QWidget {
    Q_OBJECT

private:

    MyLinkedList<codeFlight> *list;
    MyLinkedList<Flight>* listFlight;

    QDateEdit* day;

    MyComboBox* from;
    MyComboBox* to;

    QTimeEdit *time_dep;
    QTimeEdit *time_ret;

    MyPushButton *save;

    QString code;

    bool isSame;
    bool isSame2;

public:
    admin_InsertFlight(QWidget* parrent, MyLinkedList<Flight>* listFlight);
    void clear();

protected:
    void paintEvent(QPaintEvent* e);

};

class Admin
{
private:
    friend class admin_Widget1;
    friend class admin_Widget2;
    friend class admin_Widget3;
    friend class admin_Widget4;
    friend class admin_Widget5;
    friend class admin_MainWidget;

    QString name;
    QString pass;


public:
    Admin();

    friend QTextStream& operator>> (QTextStream& in, Admin& A);
    friend QTextStream& operator<< (QTextStream& in, Admin& A);

    QString getName();
    bool isEqual(QString name, QString pass);

};

class admin_Bar : public QWidget {
    Q_OBJECT

private:
    MyPushButton *button1;
    MyPushButton *button2;
    MyPushButton *button3;
    MyPushButton *button4;
    MyPushButton *button5;

public:
    admin_Bar(QWidget* parrent);

signals:
    void infor();
    void flight();
    void request();
    void staticstic();
    void out();

protected:
    void paintEvent(QPaintEvent* e);

};

class admin_Widget1 : public QWidget {
    Q_OBJECT

private:

public:
    admin_Widget1(QWidget* parrent);

protected:
    void paintEvent(QPaintEvent* e);

};

class admin_Widget2 : public QWidget {
    Q_OBJECT

private:
    Admin* A;

public:
    admin_Widget2(QWidget* parrent);
    void addAdmin(Admin* );

protected:
    void paintEvent(QPaintEvent* e);

};

class admin_Widget3 : public QWidget {
    Q_OBJECT

private:
    Admin* A;

    MyLinkedList<Flight> *list;
    Flight* searchFlight;

    int firstIndex;
    int hoverIndex;
    int pressIndex;
    int currentIndex;
    int result;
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
    admin_Widget3(QWidget* parrent, MyLinkedList<Flight> &F);
    void addAdmin(Admin* );
    void setButton();
    void clear();

protected:
    void paintEvent(QPaintEvent* e);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e) ;
    void mouseMoveEvent(QMouseEvent* e);

signals:
    void insert();
    void edit(Flight* F);
    void detail(Flight& F);

};

class admin_Widget4 : public QWidget {
    Q_OBJECT

private:
    Admin* A;
    MyLinkedList<ticketRequest>* list;

    int firstIndex;
    int hoverIndex;
    int y_scrollBar;
    int new_p;
    int old_p;

    bool isPressed;
    bool isPressedScrollBar;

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

public:
    admin_Widget4(QWidget* parrent, MyLinkedList<ticketRequest>& R);
    void addAdmin(Admin* );
    void setButton();
    void clear();

protected:
    void paintEvent(QPaintEvent* e);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e) ;
    void mouseMoveEvent(QMouseEvent* e);

signals:
    void detail(F_ticket& );
    void refuse(F_ticket& );
    void success(F_ticket& );

};

class admin_Widget5 : public QWidget {
    Q_OBJECT

private:
    Admin* A;
    MyLinkedList<F_ticket>* list;

    int monthCurrent;
    int yearCurrent;
    int maxDay;

    MyComboBox *c1;

    long int sumPrice[31];

public:
    admin_Widget5(QWidget* parrent, MyLinkedList<F_ticket>* list);
    void addAdmin(Admin* );

    void addTime(QString time); //chỉ bao gồm tháng năm
    void clear();

protected:
    void paintEvent(QPaintEvent* e);

};

class admin_MainWidget : public QWidget {
    Q_OBJECT

private:
    Admin* A;

    admin_Widget1* s1;
    admin_Widget2* s2;
    admin_Widget3* s3;
    admin_Widget4* s4;
    admin_Widget5* s5;
    admin_Bar* s6;
    admin_EditFlight *s_edit;
    admin_InsertFlight *s_insert;
    flight_Widget1 *s7;

    QStackedWidget* s;

public:
    admin_MainWidget(QWidget* parrent, MyLinkedList<Flight>& F, MyLinkedList<F_ticket>* ticket);
    void addAdmin(Admin* );

signals:
    void out();
    void changeFlight(Flight& );
};

#endif // ADMIN_H
