
#include "f_ticket.h"
#include <QPainter>
#include <QPixmap>

F_ticket::F_ticket() : Flight(){
    name_acc = "";
    name = "";
    ID = "";
    code = "";
    seat = "";
    bookedCode = "";
    price = 0;
    type = "";
    typePerson = "";
    title = "";
}

F_ticket::F_ticket(const F_ticket& f) : Flight(f){
    name_acc = f.name_acc;
    name = f.name;
    ID = f.ID;
    code = f.code;
    seat = f.seat;
    price = f.price;
    bookedCode = f.bookedCode;
    type = f.type;
    typePerson = f.typePerson;
    title = f.title;
}

F_ticket::~F_ticket() {
}

F_ticket& F_ticket::operator= (const F_ticket& f) {
    Flight::operator=(f);
    name_acc = f.name_acc;
    name = f.name;
    ID = f.ID;
    code = f.code;
    seat = f.seat;
    price = f.price;
    bookedCode = f.bookedCode;
    type = f.type;
    typePerson = f.typePerson;
    title = f.title;
    return *this;
}

F_ticket& F_ticket::operator=(const QString& seat) {
    this->seat = seat;
    return *this;
}

F_ticket& F_ticket::operator= (const Flight& F) {
    Flight::operator=(F);
    return *this;
}

QTextStream& operator>> (QTextStream& in, F_ticket& f) {
    in >> f.name_acc;
    in >> f.bookedCode;
    in >> f.flight_code;
    in >> f.type;
    for (int i = 0; i < f.type.size(); i++) {
        if (f.type[i] == "_") f.type[i] = ' ';
    }
    in >> f.typePerson;
    in >> f.title;
    in >> f.lo_from;
    for (int i = 0; i < f.lo_from.size(); i ++) if (f.lo_from[i] == '_') f.lo_from[i] = ' ';
    in >> f.lo_to;
    for (int i = 0; i < f.lo_to.size(); i ++) if (f.lo_to[i] == '_') f.lo_to[i] = ' ';
    in >> f.time_go;
    in >> f.time_end;
    in >> f.day;
    in >> f.seat;
    in >> f.ID;
    in >> f.price;
    in >> f.code;
    f.name = in.readLine();
    f.name = f.name.mid(1, f.name.size() - 1);
    return in;
}

QTextStream& operator<< (QTextStream& out, F_ticket& f) {
    out << f.name_acc << " ";
    out << f.bookedCode << " ";
    out << f.flight_code << " ";
    for (int i = 0; i < f.type.size(); i++) {
        if (f.type[i] == ' ') f.type[i] = '_';
    }
    out << f.type << " ";
    out << f.typePerson << " ";
    out << f.title << " ";
    for (int i = 0; i < f.lo_from.size(); i ++) if (f.lo_from[i] == ' ') f.lo_from[i] = '_';
    out << f.lo_from << " ";
    for (int i = 0; i < f.lo_to.size(); i ++) if (f.lo_to[i] == ' ') f.lo_to[i] = '_';
    out << f.lo_to << " ";
    out << f.time_go << " ";
    out << f.time_end << " ";
    out << f.day << " ";
    out << f.seat << " ";
    out << f.ID << " ";
    out << f.price << " ";
    out << f.code << " ";
    out << f.name;
    out << "\n";
    return out;
}

F_ticket::F_ticket (Flight& f, const QString& name_acc, const QString& name, const QString& title, const QString& typePerson, const QString& id,  const QString& code, const QString& type, const QString& seat, const int& price, const QString& bookId)
    : Flight(f) {
    this->name_acc = name_acc;
    this->name = name;
    this->ID = id;
    if (id == "") this->ID = "NULL";
    this->code = code;
    this->seat = seat;
    this->price = price;
    this->type = type;
    this->typePerson = typePerson;
    this->bookedCode = bookId;
    this->title = title;
}

QString F_ticket::getIdBooking() {
    return this->bookedCode;
}

QString F_ticket::getDepature() {
    return this->lo_from;
}

QString F_ticket::getDestination() {
    return this->lo_to;
}

QString F_ticket::getDepartureDay() {
    return this->day;
}

QString F_ticket::getSeat() {
    return this->seat;
}

QString F_ticket::getType() {
    return this->type;
}

QString F_ticket::getTypePerson() {
    return this->typePerson;
}

QString F_ticket::getIdTicket() {
    return this->code;
}

QString F_ticket::getNameAcc() {
    return this->name_acc;
}

double F_ticket::getPrice() {
    return this->price;
}

bool F_ticket::operator== (const F_ticket& F) {
    return this->code == F.code && this->bookedCode == F.bookedCode;
}

void F_ticket::setSeat(QString name, QString type, double price) {
    this->seat = name;
    this->type = type;
    this->price += price;
}

F_ticket::operator Flight() {
    return Flight(this->flight_code, this->lo_from, this->lo_to, this->time_go, this->time_end, this->day);
}

void F_ticket::editFlight(Flight pre, Flight newF) {
    if (Flight(*this) == pre) {
        *this = newF;
    }
}


ticketWidget::ticketWidget(QWidget* parent) : QWidget{parent} {
    this->ticket = NULL;

    this->setFocusPolicy(Qt::StrongFocus);
}

void ticketWidget::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image;
    if (ticket.type == "Bussiness") image.load(":/images/Frame 27.png");
    if (ticket.typePerson == "Baby") image.load(":/images/Frame 33.png");
    else if (ticket.type == "Bussiness") image.load(":/images/Frame 27.png");
    else if (ticket.type == "Economy") image.load(":/images/Frame 18.png");
    else image.load(":/images/Frame 32.png");

    p.drawPixmap(0, 0, 1120, 750, image);

    QFont font;
    font.setPointSize(15);
    font.setItalic(true);
    p.setFont(font);

    p.setPen(Qt::red);

    //p.drawText(0, 0, ticket->name);
    p.drawText(120, 307, ticket.lo_from);
    p.drawText(120, 434, ticket.lo_to);
    p.drawText(527, 302, ticket.day);
    QString  time = ticket.time_go;
    time.append("  -  ");
    time.append(ticket.time_end);
    p.drawText(527, 370, time);
    QString s = ticket.seat;
    s.append("  -  ");
    s.append(ticket.type);
    p.drawText(527, 434, s);

    font.setPointSize(25);
    p.setFont(font);

    p.drawText(280, 217, ticket.name);

    p.drawText(280, 157, ticket.code);

    font.setPointSize(30);
    font.setBold(true);
    p.setFont(font);

    p.drawText(325, 589, QString::number(ticket.price));
}

void ticketWidget::addFlight(F_ticket& F) {
    this->ticket = F;
    update();
}


bool ticketRequest::operator== (const ticketRequest& R) {
    return *(this->ticket) == *(R.ticket);
}

QTextStream& operator>> (QTextStream& in, ticketRequest& re) {
    in >> re.namePassenger;
    re.ticket = new F_ticket;
    in >> *(re.ticket);
    in >> re.detail;
    return in;
}

QTextStream& operator<< (QTextStream& out,const ticketRequest& re) {
    out << re.namePassenger;
    out << *(re.ticket);
    out << re.detail;
    return out;
}

