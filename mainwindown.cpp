#include "mainwindown.h"
#include <QFile>
#include <QTextStream>
#include "passenger.h"
#include "book.h"

void addPassenger(MyLinkedList<Passenger>& list) {
    QFile f("C:/projectpbl/PBl2/Passenger.txt");
    Passenger current;
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&f);
        do {
            current = Passenger();
            in >> current;
            list.push_back(current);
        } while (!(current.isEmpty()));
    }
    else qDebug() << "Fail!";
    list.pop_back();
    f.close();
}

void updatePassenger(MyLinkedList<Passenger>& list) {
    QFile f("C:/projectpbl/PBl2/Passenger.txt");
    Passenger current;
    if (f.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&f);

        while (list.size()) {
            current = list.pop_front();
            out << current;
        }
    }
    else qDebug() << "Fail!";
    f.close();
}

void addTickets(MyLinkedList<F_ticket>& list) {
    QFile f("C:/projectpbl/PBl2/AllTicket.txt");
    F_ticket current;
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&f);
        do {
            current = F_ticket();
            in >> current;
            list.push_back(current);
        } while (!(current.getIdBooking() == ""));
    }
    else qDebug() << "Fail!";
    list.pop_back();
    f.close();
}

void updateTickets(MyLinkedList<F_ticket>& list) {
    QFile f("C:/projectpbl/PBl2/AllTicket.txt");
    F_ticket current;
    if (f.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&f);

        while (list.size()) {
            current = list.pop_front();
            out << current;
        }
    }
    else qDebug() << "Fail!";
    f.close();
}

void addAdmins(MyLinkedList<Admin>& list) {
    QFile f("C:/projectpbl/PBl2/accountAdmin.txt");
    Admin current;
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&f);
        do {
            current = Admin();
            in >> current;
            list.push_back(current);
        } while (!(current.getName() == ""));
    }
    else qDebug() << "Fail!";
    list.pop_back();
    f.close();
}

void updateAdmins(MyLinkedList<Admin>& list) {
    QFile f("C:/projectpbl/PBl2/accountAdmin.txt");
    Admin current;
    if (f.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&f);

        while (list.size()) {
            current = list.pop_front();
            out << current;
        }
    }
    else qDebug() << "Fail!";
    f.close();
}

void addFlight(MyLinkedList<Flight>& list) {
    QFile f("C:/projectpbl/PBl2/Flight.txt");
    Flight current;
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&f);
        do {
            current = Flight();
            in >> current;
            list.push_back(current);
        } while (!(current.current_flight_code() == ""));
    }
    else qDebug() << "Fail!";
    list.pop_back();
    f.close();
}

void updateFlight(MyLinkedList<Flight>& list) {
    QFile f("C:/projectpbl/PBl2/Flight.txt");
    Flight current;
    if (f.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&f);

        while (list.size()) {
            current = list.pop_front();
            out << current;
        }
    }
    else qDebug() << "Fail!";
    f.close();
}

void addRequest(MyLinkedList<ticketRequest>& list) {
    QFile f("C:/projectpbl/PBl2/request.txt");
    ticketRequest current;
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&f);
        do {
            current = ticketRequest();
            in >> current;
            list.push_back(current);
        } while (!(current.detail == ""));
    }
    else qDebug() << "Fail!";
    list.pop_back();
    f.close();
}

MainWindown::MainWindown(QWidget *parent)
    : QWidget{parent}
{
    this->setFixedSize(1440, 750);

    list = new MyLinkedList<Passenger>;
    addPassenger(*list);

    listTicket = new MyLinkedList<F_ticket>;
    addTickets(*listTicket);

    listAdmin = new MyLinkedList<Admin>;
    addAdmins(*listAdmin);

    listFlight = new MyLinkedList<Flight>;
    addFlight(*listFlight);

    listRequest = new MyLinkedList<ticketRequest>;
    addRequest(*listRequest);

    s = new QStackedWidget(this);
    s->setGeometry(0, 0, 1440, 750);

    start_mainWidget *s1 = new start_mainWidget(*list, *listAdmin, *listTicket, this);
    s->addWidget(s1);

    Passenger_mainWidget *s2 = new Passenger_mainWidget(this, listTicket);
    s->addWidget(s2);

    Book* B = new Book(NULL);
    B->addTickets(listTicket);
    B->addList(list);
    book_mainWidget *s3 = new book_mainWidget(this, *B);
    s->addWidget(s3);

    admin_MainWidget *s4 = new admin_MainWidget(this, *listFlight, listTicket);
    s->addWidget(s4);

    Book* B1 = new Book(NULL);
    B1->addTickets(listTicket);
    B1->addList(list);
    book_Upgrade *s5 = new book_Upgrade(this, *B1, listTicket);
    s->addWidget(s5);

    connect(s1, &start_mainWidget::change, this, [this, s2](Passenger& P){
        s2->addPassenger(&P, this->listTicket);
        s->setCurrentIndex(1);
    });

    connect(s1, &start_mainWidget::change2, this, [this, s4](Admin& A){
        s4->addAdmin(&A);
        s->setCurrentIndex(3);
    });

    connect(s1, &start_mainWidget::book, this, [this](){
        s->setCurrentIndex(2);
    });


    connect(s1, &start_mainWidget::upgrade, this, [this, B1, s2, s5](F_ticket* F){

        B1->setUpgrade(s2->getPassenger(), F, NULL);
        s5->addFlight(Flight(*F));
        s->setCurrentIndex(4);
    });

    connect(s1, &start_mainWidget::doubleUpgrade, this, [this, B1, s2, s5](F_ticket* F1, F_ticket* F2){
        B1->setUpgrade(s2->getPassenger(), F1, F2);
        s5->addFlight(Flight(*F1));
        s->setCurrentIndex(4);
    });

    connect(s1, &start_mainWidget::deleteTicket, this, [this, B](F_ticket F){
        book_Seat b(this, *B);
        b.deleteBooked(F);
    });

    connect(s2, &Passenger_mainWidget::out, this, [this, B](){
        B->addPassenger(NULL);
        s->setCurrentIndex(0);
    });

    connect(s2, &Passenger_mainWidget::book, this, [this, B](Passenger* P){
        B->addPassenger(P);
        s->setCurrentIndex(2);
    });

    connect(s2, &Passenger_mainWidget::request, this, [this](ticketRequest re){
        listRequest->push_back(re);
    });


    connect(s2, &Passenger_mainWidget::upgrade, this, [this, B1, s2, s5](F_ticket* F){
        B1->setUpgrade(s2->getPassenger(), F, NULL);
        s5->addFlight(Flight(*F));
        s->setCurrentIndex(4);
    });

    connect(s2, &Passenger_mainWidget::doubleUpgrade, this, [this, B1, s2, s5](F_ticket* F1, F_ticket* F2){
        B1->setUpgrade(s2->getPassenger(), F1, F2);
        s5->addFlight(Flight(*F1));
        s->setCurrentIndex(4);
    });

    connect(s2, &Passenger_mainWidget::del, this, [this, s2, B](){
        list->myDelete(*(s2->getPassenger()));
        B->addPassenger(NULL);
        s->setCurrentIndex(0);
    });

    connect(s2, &Passenger_mainWidget::deleteTicket, this, [this, B](F_ticket F){
        book_Seat b(this, *B);
        b.deleteBooked(F);
    });

    connect(s3, &book_mainWidget::back, this, [this, s2](Passenger* P){
        if (P == NULL) s->setCurrentIndex(0);
        else {
            s2->addPassenger(P, listTicket);
            s->setCurrentIndex(1);
        }
    });

    connect(s3, &book_mainWidget::ready, this, [this, s2](Passenger* P){
        if (P == NULL) s->setCurrentIndex(0);
        else {
            s2->addPassenger(P, listTicket);
            s->setCurrentIndex(1);
        }
    });

    connect(s4, &admin_MainWidget::out, this, [this](){
        s->setCurrentIndex(0);
    });

    connect(s5, &book_Upgrade::success, this, [this, s2, s1, s5](bool isBaby){
        s->setCurrentIndex(1);
        s1->clear();
        s2->up();

        if (s5->isPassenger()) s->setCurrentIndex(1);
        else s->setCurrentIndex(0);
    });

    connect(s5, &book_Upgrade::back, this, [this, s5](){
        if (s5->isPassenger()) s->setCurrentIndex(1);
        else s->setCurrentIndex(0);
    });
}

MainWindown::~MainWindown() {
    updatePassenger(*list);
    updateTickets(*listTicket);
    updateAdmins(*listAdmin);
    updateFlight(*listFlight);

    delete list;
    delete listTicket;
    delete listAdmin;
    delete listFlight;
}
