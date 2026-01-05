#ifndef F_TICKET_H
#define F_TICKET_H

#include <QWidget>
#include "flight.h"

class ticketWidget;
// mã vé ticket: 157 + 4 số cho ngày tháng + 2 số cho hạng vé + 4 số cho stt
//mã đặt chỗ là random 6 chữ số
//ticket sẽ không hiển thị mã đặt chỗ

class F_ticket : public Flight {
    QString name_acc;
    QString name;
    QString typePerson;
    QString title;
    QString ID; //cccd

    QString code; //code ticket
    QString seat;
    QString bookedCode; // mã đặt chỗ
    QString type; //EC: phổ thông, BC: thương gia
    int price;

    friend class ticketWidget;

public:
    F_ticket();
    ~F_ticket();
    F_ticket(const F_ticket& );
    F_ticket (Flight& f, const QString& name_acc, const QString& name, const QString& title, const QString& typePerson, const QString& id,  const QString& code, const QString& type,  const QString& seat, const int& price, const QString& bookId);
    F_ticket& operator= (const F_ticket& );
    F_ticket& operator= (const QString& );
    F_ticket& operator= (const Flight& );
    bool operator== (const F_ticket& );
    friend QTextStream& operator>> (QTextStream& , F_ticket& );
    friend QTextStream& operator<< (QTextStream& , F_ticket& );

    QString getIdBooking();
    QString getIdTicket();
    QString getDepature();
    QString getDestination();
    QString getDepartureDay();
    QString getSeat();
    QString getType();
    QString getTypePerson();
    QString getNameAcc();
    double getPrice();

    operator Flight();

    //void upgrade();
    void setSeat(QString name, QString type, double price);
    void editFlight(Flight pre, Flight newF);
};

class ticketWidget : public QWidget{
    Q_OBJECT

private:
    F_ticket ticket;

public:
    ticketWidget(QWidget* );
    void addFlight(F_ticket& );

protected:
    void paintEvent(QPaintEvent* );
};

struct ticketRequest {
    QString namePassenger;
    F_ticket* ticket;
    QString detail;

    ticketRequest() {
        namePassenger = "";
        ticket = NULL;
        detail = "";
    }

    bool operator== (const ticketRequest& );

    friend QTextStream& operator>> (QTextStream& in, ticketRequest& re);
    friend QTextStream& operator>> (QTextStream& in, const ticketRequest& re);
};

#endif // F_TICKET_H
