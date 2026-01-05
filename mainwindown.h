#ifndef MAINWINDOWN_H
#define MAINWINDOWN_H

#include <QWidget>
#include "mypushbutton.h"
#include <QStackedWidget>
#include "passenger.h"
#include "mylineedit.h"
#include "start.h"
#include "f_ticket.h"
#include "admin.h"

class MainWindown : public QWidget
{
    Q_OBJECT
private:
    MyLinkedList<Passenger> *list;
    MyLinkedList<F_ticket> *listTicket;
    MyLinkedList<Flight> *listFlight;
    MyLinkedList<Admin> *listAdmin;
    MyLinkedList<ticketRequest> *listRequest;
    QStackedWidget* s;
    bool isSignIn;

public:
    explicit MainWindown(QWidget *parent = nullptr);
    ~MainWindown();

signals:
};

#endif // MAINWINDOWN_H
