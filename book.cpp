#include "book.h"
#include <QFile>
#include <QPainter>
#include <QGridLayout>
#include "mylinkedlist.h"
#include <QTextStream>
#include <QMouseEvent>
#include <QRandomGenerator>
#include <QPixmap>

void addPrice(MyLinkedList<priceLine> *list) {
    QFile f("C:/projectpbl/PBl2/price.txt");

    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream out(&f);
        priceLine data;

        do {
            data = priceLine();
            out >> data.from;
            for (int i = 0; i < data.from.size(); i++) {
                if (data.from[i] == '_') {
                    data.from[i] = ' ';
                }
            }
            out >> data.to;
            for (int i = 0; i < data.to.size(); i++) {
                if (data.to[i] == '_') {
                    data.to[i] = ' ';
                }
            }
            out >> data.price;

            list->push_back(data);
        } while (data.price);
    }
}

void draw(QPainter& p, QRect rec, int d, QColor bacground) {
    p.setRenderHint(QPainter::Antialiasing);

    p.fillRect(rec.adjusted(0, d / 2, 0, -d / 2), QBrush(bacground));
    p.fillRect(rec.adjusted(d / 2, 0, -d / 2, 0), QBrush(bacground));

    p.setPen(bacground);//0.75
    p.setBrush(QBrush(bacground));
    p.drawEllipse(QPointF(rec.x() + d / 2, rec.y() + d / 2), d / 2 - 0.75, d / 2 - 0.75);
    p.drawEllipse(QPointF(rec.x() + rec.width() - d / 2, rec.y() + d / 2), d / 2 - 0.75, d / 2 - 0.75);
    p.drawEllipse(QPointF(rec.x() + d / 2, rec.y() + rec.height() - d / 2), d / 2 - 0.75, d / 2 - 0.75);
    p.drawEllipse(QPointF(rec.x() + rec.width() - d / 2, rec.y() + rec.height() - d / 2), d / 2 - 0.75, d / 2 - 0.75);
}

QString Month[13] = {"111", "JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};

Book::Book(Passenger *P) {
    this->passenger = P;
    this->list = NULL;
    this->upFlight = NULL;
    this->Baby = NULL;

    this->listPrice = new MyLinkedList<priceLine>;
    addPrice(listPrice);

    this->isUpgrade = false;


    member = 0;
    memberBaby = 0;
    Firstplace = "";
    destination = "";
    sf_Firstplace = ""; //stand for
    sf_destination = "";
    day = "";
    day2 = "";
    code_book = "";
    codePassenger = "";
    usedPoint = 0;
    mode = -1;
};

QString Book::Day(const QString& time) {
    QString day = time.mid(0, 2);
    QString month = time.mid(3, 2);
    QString year = time.mid(6, 4);
    int d = day.toInt();
    int m = month.toInt();
    int y = year.toInt();
    if (m < 3) {
        m += 12;
        y -= 1;
    }
    int k = y % 100;       // năm trong thế kỷ
    int j = y / 100;       // thế kỷ
    int h = (d + (13*(m+1))/5 + k + k/4 + j/4 + 5*j) % 7;
    // Zeller: 0=Saturday, 1=Sunday, 2=Monday, ...
    QString days[] = {"Saturday", "Sunday", "Monday", "Tuesday",
                     "Wednesday", "Thursday", "Friday"};
    return days[h];
}

void Book::clear() {
    for (int i = 0; i < member; i ++) {
        p[i] = person();
    }
    member = 0;
    memberBaby = 0;
    Firstplace = "";
    destination = "";
    sf_Firstplace = ""; //stand for
    sf_destination = "";
    day = "";
    day2 = "";
    code_book = "";
    f_flight = Flight();
    d_flight = Flight();

    this->Baby = NULL;
    this->isUpgrade = false;

    this->upFlight = NULL;
}

void Book::addList(MyLinkedList<Passenger>* list) {
    this->list = list;
}

void Book::addBookCode() {
    QString code = "";
    const QString chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

    QRandomGenerator *generator = QRandomGenerator::global();

    if (this->listTicket != NULL) {
        bool isSame = true;
        while(isSame) {
            code = "";
            for (int i = 0; i < 6; ++i) {
                int index = generator->bounded(chars.length());
                code.append(chars[index]);
            }

            isSame = false;
            Node<F_ticket>* current = listTicket->head;
            while (current != NULL) {
                if (code == current->data.getIdBooking()) {
                    isSame = true;
                    break;
                }
                current = current->next;
            }
        }

        this->code_book = code;
    }
}

void Book::addBookTicket(int i) {
    if (this->listTicket != NULL) {
        if (p[i].code_tic != "") {
            QString code;
            int number = 0;
            QString day = this->day2;
            Node<F_ticket>* current = listTicket->head;
            while (current != NULL) {
                if (day == current->data.getDepartureDay()) number++;
                current = current->next;
            }
            if (number >= 1000) {
                code = QString::number(number);
            }
            else if (number >= 100) {
                code = "0";
                code.append(QString::number(number));

            }
            else if (number >= 10) {
                code = "00";
                code.append(QString::number(number));
            }
            else {
                code = "000";
                code.append(QString::number(number));
            }
            for (int i = day.size() - 1; i >= 0; i--) if (day[i] >= '0' && day[i] <= '9') code.insert(0, day[i]);
            p[i].code_tic2 = code;
        }
        else {
            QString code;
            int number = 0;
            QString day = this->day;
            Node<F_ticket>* current = listTicket->head;
            while (current != NULL) {
                if (day == current->data.getDepartureDay()) number++;
                current = current->next;
            }
            if (number >= 1000) {
                code = QString::number(number);
            }
            else if (number >= 100) {
                code = "0";
                code.append(QString::number(number));

            }
            else if (number >= 10) {
                code = "00";
                code.append(QString::number(number));
            }
            else {
                code = "000";
                code.append(QString::number(number));
            }
            for (int i = day.size() - 1; i >= 0; i--) if (day[i] >= '0' && day[i] <= '9') code.insert(0, day[i]);
            p[i].code_tic = code;
        }
    }
}

void Book::addTickets(MyLinkedList<F_ticket>* list) {
    this->listTicket = list;

}

void Book::addPassenger(Passenger* P) {
    this->passenger = P;
}

bool Book::isSignedIn() {
    if (this->passenger == NULL) return false;
    else return true;
}

void Book::setUpgrade(Passenger* P, F_ticket* F, F_ticket* Baby) {
    this->passenger = P;
    this->upFlight = F;
    this->Baby = Baby;

    this->p[0].seat = Seat(F->getSeat(), F->getType(), F->getPrice());
    this->isUpgrade = true;

    this->mode = 0;
    this->member = 1;
    this->code_book = F->getIdBooking();
    this->p[0].type = F->getTypePerson();

    if (Baby != NULL) {
        this->member = 2;
        this->memberBaby = 1;
        this->p[1].seat = Seat(Baby->getSeat(), F->getType(), F->getPrice());
        this->p[1].type = Baby->getTypePerson();
    }
}


book_Widget1::book_Widget1(QWidget* parent, Book& B) : QWidget{parent} {
    this->book = &B;

    isDay = false;
    isFromTo = false;

    this->setFocusPolicy(Qt::StrongFocus);

    num = new Num(this);
    num->setGeometry(690, 150, 140, 108);
    num->setColor(QColor(155, 209, 160), QColor(240, 164, 58), Qt::white);
    num->setNumber(3);
    QString l[3] = {"Adult", "Children", "Baby"};
    num->setName(l);

    MyLinkedList<QString> list;
    QFile file("C:/projectpbl/PBl2/Airport.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString current;
        QTextStream in(&file);
        do {
            current = "";
            current = in.readLine();
            list.push_back(current);
        } while (current != "");

        list.pop_back();
    }

    c_Firstplace = new MyComboBox(this);
    c_Firstplace->setRect(QRect(590, 350, 300, 150));
    c_Firstplace->setColor(QColor(155, 209, 160), QColor(240, 164, 58), Qt::white);
    c_Firstplace->addItems(list);
    c_Firstplace->setLower(true);

    c_Destination = new MyComboBox(this);
    c_Destination->setRect(QRect(590, 430, 300, 150));
    c_Destination->setColor(QColor(155, 209, 160), QColor(240, 164, 58), Qt::white);
    c_Destination->addItems(list);
    c_Destination->setLower(true);


    c_day = new QDateEdit(this);
    c_day->setGeometry(QRect(690, 250, 120, 35));
    c_day->setCalendarPopup(true);
    c_day->setDisplayFormat("dd/MM/yyyy");
    c_day->setMinimumDate(QDate::currentDate());

    roundTrip = new MyPushButton(this);
    roundTrip->setGeometry(QRect(690, 515, 80, 40));
    roundTrip->setColor(QColor(255, 240, 230), QColor(255, 240, 230), QColor(32, 160, 214));
    roundTrip->setText("Round trip");

    button = new MyPushButton(this);
    button->setGeometry(QRect(950, 515, 80, 40));
    button->setColor(Qt::white, Qt::white, QColor(32, 160, 214));
    button->setText("FIND");
    QFont f;
    f.setBold(true);
    button->setFont(f);

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 60, 40);
    re->setImage(":/images/return1.png");
    re->setColor(QColor(32, 160, 214), QColor(32, 160, 214), QColor(32, 160, 214));

    connect(c_Firstplace, &MyComboBox::out, this, [this]() {
        c_Destination->setFocus();
        if (c_Firstplace->currentText() == c_Destination->currentText()) {
            isFromTo = false;
        }
        else {
            isFromTo = true;
        }
        update();
    });

    connect(c_Destination, &MyComboBox::out, this, [this]() {
        if (c_Firstplace->currentText() == c_Destination->currentText()) {
            isFromTo = false;
        }
        else {
            isFromTo = true;
        }
        c_Destination->setFocus();
        update();
    });

    connect(c_Destination, &MyComboBox::currentIndexChanged, this, [this]() {
        if (c_Firstplace->currentText() == c_Destination->currentText()) {
            isFromTo = false;
        }
        else {
            isFromTo = true;
        }
        update();
    });

    connect(button, &MyPushButton::clicked, this, [this]() {
        if (isFromTo && num->getSum()) {
            book->destination = c_Destination->currentText();
            for (int j = 0; j < book->destination.size(); j ++) {
                if (book->destination[j] == '(') book->sf_destination = book->destination.mid(j + 1, 3);
                if (book->destination[j] == '-') {
                    book->destination = book->destination.mid(j + 2);
                    break;
                }
            }
            book->Firstplace = c_Firstplace->currentText();
            for (int j = 0; j < book->Firstplace.size(); j ++) {
                if (book->Firstplace[j] == '(') book->sf_Firstplace = book->Firstplace.mid(j + 1, 3);
                if (book->Firstplace[j] == '-') {
                    book->Firstplace = book->Firstplace.mid(j + 2);
                    break;
                }
            }
            book->day = c_day->text();
            book->member = num->getSum();
            book->memberBaby = 0;
            for (int i = 0; i < book->member; i++) {
                this->book->p[i].type = (*num)[i];
                if (this->book->p[i].type == "Baby") book->memberBaby++;
            }
            book->mode = 1;
            emit find();
        }
        this->setFocus();
    });

    connect(roundTrip, &MyPushButton::clicked, this, [this]{
        emit change();
        this->setFocus();
    });

    connect(re, &MyPushButton::clicked, this, [this](){
        emit back();
        this->clear();
        this->setFocus();
    });
}

void book_Widget1::paintEvent(QPaintEvent* e) {
    QPainter p(this);

    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/sky.jpg");
    p.drawPixmap(0, 0, 1440,750, image);

    QRect rec(500, 100, 400, 475);
    p.fillRect(rec, Qt::white); //QColor(255, 240, 230)

    p.fillRect(QRect(550, 515, 80, 40), QBrush(QColor(240, 164, 58)));
    p.setPen(QPen(Qt::white));
    p.drawText(565, 540, "One way");

    QFont f;
    f.setBold(true);
    f.setPointSize(12);
    p.setFont(f);
    p.setPen(QPen(QColor(32, 160, 214)));
    p.drawText(530, 170, "Numbers of people");
    p.drawText(530, 270, "Departure day");
    p.drawText(530, 340, "From");
    p.drawText(530, 420, "To");
    p.drawText(530, 505, "Type of ticket");

    QPen pen(QColor(173, 137, 43), 5);
    int size = this->width() / 5;
    f.setPointSize(size);
    p.setFont(f);
    p.setPen(pen);
    //p.drawRect(rec);

    QFont font;
    font.setFamily("Arial");
    font.setBold(true);
    int fontSize = rect().height() / 15;
    font.setPointSize(fontSize);
    p.setFont(font);
    p.translate(10, 0);
    QPen pen1(Qt::white);
    p.setPen(pen1);
    p.drawText(100, 60, " AIRLINE");

    p.setFont(QFont());
    p.setPen(QPen(Qt::red));
    if (!isFromTo) {
        p.drawText(700, 480, "*Invalid destination!");
    }
}

void book_Widget1::clear() {
    num->clear();
    c_Firstplace->setCurrentIndex(0);
    c_Destination->setCurrentIndex(0);
    c_day->clear();

    book->clear();

    isDay = true;
    isFromTo = false;
}

book_Widget2::book_Widget2(QWidget* parent, Book& B) : QWidget{parent} {
    this->book = &B;

    isDay = true;
    isFromTo = false;

    this->setFocusPolicy(Qt::StrongFocus);


    num = new Num(this);
    num->setGeometry(690, 150, 140, 108);
    num->setColor(QColor(155, 209, 160), QColor(240, 164, 58), Qt::white);
    num->setNumber(3);
    QString l[3] = {"Adult", "Children", "Baby"};
    num->setName(l);

    MyLinkedList<QString> list;
    QFile file("C:/projectpbl/PBl2/Airport.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString current;
        QTextStream in(&file);
        do {
            current = "";
            current = in.readLine();
            list.push_back(current);
        } while (current != "");

        list.pop_back();
    }

    c_Firstplace = new MyComboBox(this);
    c_Firstplace->setRect(QRect(590, 350, 300, 150));
    c_Firstplace->setColor(QColor(155, 209, 160), QColor(240, 164, 58), Qt::white);
    c_Firstplace->addItems(list);
    c_Firstplace->setLower(true);

    c_Destination = new MyComboBox(this);
    c_Destination->setRect(QRect(590, 430, 300, 150));
    c_Destination->setColor(QColor(155, 209, 160), QColor(240, 164, 58), Qt::white);
    c_Destination->addItems(list);
    c_Destination->setLower(true);

    c_day = new QDateEdit(this);
    c_day->setGeometry(QRect(530, 250, 120, 35));
    c_day->setCalendarPopup(true);
    c_day->setDisplayFormat("dd/MM/yyyy");
    c_day->setMinimumDate(QDate::currentDate());

    c_day2 = new QDateEdit(this);
    c_day2->setGeometry(QRect(760, 250, 120, 35));
    c_day2->setCalendarPopup(true);
    c_day2->setDisplayFormat("dd/MM/yyyy");
    c_day2->setDate(QDate::currentDate());
    QDate date = QDate::fromString(this->c_day->text(), "dd/MM/yyyy");
    date = date.addDays(1);
    c_day2->setMinimumDate(date);

    oneWay = new MyPushButton(this);
    oneWay->setGeometry(QRect(550, 515, 80, 40));
    oneWay->setColor(QColor(255, 240, 230), QColor(255, 240, 230), QColor(32, 160, 214));
    oneWay->setText("One way");

    button = new MyPushButton(this);
    button->setGeometry(QRect(950, 515, 80, 40));
    button->setColor(Qt::white, Qt::white, QColor(32, 160, 214));
    button->setText("FIND");
    QFont f;
    f.setBold(true);
    button->setFont(f);

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 60, 40);
    re->setImage(":/images/return1.png");
    re->setColor(QColor(32, 160, 214), QColor(32, 160, 214), QColor(32, 160, 214));

    connect(c_day, &QDateEdit::dateChanged, this, [this](const QDate &selectedDate) {
        QDate date = QDate::fromString(this->c_day->text(), "dd/MM/yyyy");
        date = date.addDays(1);
        c_day2->setMinimumDate(date);
    });

    connect(c_Firstplace, &MyComboBox::out, this, [this]() {
        c_Destination->setFocus();
        if (c_Firstplace->currentText() == c_Destination->currentText()) {
            isFromTo = false;
        }
        else {
            isFromTo = true;
        }
        update();
    });

    connect(c_Destination, &MyComboBox::out, this, [this]() {
        if (c_Firstplace->currentText() == c_Destination->currentText()) {
            isFromTo = false;
        }
        else {
            isFromTo = true;
        }
        update();
    });

    connect(c_Destination, &MyComboBox::currentIndexChanged, this, [this]() {
        if (c_Firstplace->currentText() == c_Destination->currentText()) {
            isFromTo = false;
        }
        else {
            isFromTo = true;
        }
        update();
    });

    connect(button, &MyPushButton::clicked, this, [this]() {
        if (isFromTo && num->getSum()) {
            book->destination = c_Destination->currentText();
            for (int j = 0; j < book->destination.size(); j ++) {
                if (book->destination[j] == '(') book->sf_destination = book->destination.mid(j + 1, 3);
                if (book->destination[j] == '-') {
                    book->destination = book->destination.mid(j + 2);
                    break;
                }
            }
            book->Firstplace = c_Firstplace->currentText();
            for (int j = 0; j < book->Firstplace.size(); j ++) {
                if (book->Firstplace[j] == '(') book->sf_Firstplace = book->Firstplace.mid(j + 1, 3);
                if (book->Firstplace[j] == '-') {
                    book->Firstplace = book->Firstplace.mid(j + 2);
                    break;
                }
            }
            book->day = c_day->text();
            book->day2 = c_day2->text();
            book->member = num->getSum();
            book->memberBaby = 0;
            for (int i = 0; i < book->member; i++) {
                this->book->p[i].type = (*num)[i];
                if (this->book->p[i].type == "Baby") book->memberBaby++;
            }
            book->mode = 2;
            emit find();
        }
        this->setFocus();
    });

    connect(oneWay, &MyPushButton::clicked, this, [this]{
        this->setFocus();
        emit change();
    });

    connect(re, &MyPushButton::clicked, this, [this](){
        emit back();
        this->setFocus();
        this->clear();
    });
}

void book_Widget2::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);


    QPixmap image(":/images/sky.jpg");
    p.drawPixmap(0, 0, 1440,750, image);

    QRect rec(500, 100, 400, 475);
    p.fillRect(rec, Qt::white); //QColor(255, 240, 230)

    p.fillRect(QRect(690, 515, 80, 40), QBrush(QColor(240, 164, 58)));
    p.setPen(QPen(Qt::white));
    p.drawText(700, 540, "Round trip");

    QFont f;
    f.setBold(true);
    f.setPointSize(12);
    p.setFont(f);
    p.setPen(QPen(QColor(32, 160, 214)));
    p.drawText(530, 170, "Numbers of people");
    p.drawText(530, 245, "Departure day");
    p.drawText(760, 245, "Return day");
    p.drawText(530, 340, "From");
    p.drawText(530, 420, "To");
    p.drawText(530, 505, "Type of ticket");

    QPen pen(QColor(173, 137, 43), 5);
    int size = this->width() / 5;
    f.setPointSize(size);
    p.setFont(f);
    p.setPen(pen);
    //p.drawRect(rec);

    QFont font;
    font.setFamily("Arial");
    font.setBold(true);
    int fontSize = rect().height() / 15;
    font.setPointSize(fontSize);
    p.setFont(font);
    p.translate(10, 0);
    QPen pen1(Qt::white);
    p.setPen(pen1);
    p.drawText(100, 60, " AIRLINE");

    p.setFont(QFont());
    p.setPen(QPen(Qt::red));
    if (!isFromTo) {
        p.drawText(700, 480, "*Invalid destination!");
    }
}

void book_Widget2::clear() {
    num->clear();
    c_Firstplace->setCurrentIndex(0);
    c_Destination->setCurrentIndex(0);

    c_day->clear();
    c_day2->clear();

    book->clear();

    isDay = true;
    isFromTo = false;
}

book_Widget3::book_Widget3(QWidget* parent, Book& B) : QWidget{parent} {
    this->book = &B;

    this->setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);

    current_pos = QPoint(0, 0);
    isPressed = false;
    isHovered = false;

    current_i = -1;

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 60, 40);
    re->setImage(":/images/return1.png");
    re->setColor(QColor(32, 160, 214), QColor(32, 160, 214), QColor(32, 160, 214));


    QFile f("C:/projectpbl/PBl2/Flight.txt");
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&f);
        Flight flight;
        do{
            flight = Flight();
            in >> flight;
           this->l.push_back(flight);
        } while (flight.infor()[0] != ' ');
    }

    QFont font;
    font.setUnderline(true);
    font.setItalic(true);
    font.setBold(true);

    again = new MyPushButton(this);
    again->setGeometry(QRect(500, 200, 800, 50));
    again->setColor(Qt::white, Qt::white, QColor(232, 63, 77));
    again->setText("Choose another day");
    again->setFont(font);
    again->setOnlyText(true);
    again->hide();

    connect(re, &MyPushButton::clicked, this, [this](){
        emit back();

        if (book->mode == 2 && book->d_flight.size() != 0) {
            book->d_flight = Flight();
        }
        else {
            book->f_flight = Flight();
        }

        again->hide();

        this->setFocus();
    });

    connect(again, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        emit chooseAgain();
    });

}

void book_Widget3::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);


    QPixmap image(":/images/sky.jpg");
    p.drawPixmap(0, 0, 1440,750, image);


    for (int i = 0; i < number; i++) {
        QRect rec;
        switch (i % 6) {
        case 0:
            rec = QRect(350, 40, 300, 150);
            break;
        case 1:
            rec = QRect(350, 225, 300, 150);
            break;
        case 2:
            rec = QRect(350, 410, 300, 150);
            break;
        case 3:
            rec = QRect(675, 40, 300, 150);
            break;
        case 4:
            rec = QRect(675, 225, 300, 150);
            break;
        default:
            rec = QRect(675, 410, 300, 150);
        }

        if (isPressed && rec.contains(current_pos_clicked)) {
            draw(p, rec, 60, QColor(0, 163, 217).darker(150));
            draw(p, rec.adjusted(0, 0, 0, -50), 60, QColor(Qt::white).darker(150));
            p.fillRect(QRect(rec.adjusted(0, 60, 0, -50)), QBrush(QColor(Qt::white).darker(150)));
            current_i = i;
        }
        else if (rec.contains(current_pos)) {
            draw(p, rec, 60, QColor(0, 163, 217).darker(120));
            draw(p, rec.adjusted(0, 0, 0, -50), 60, QColor(Qt::white).darker(120));
            p.fillRect(QRect(rec.adjusted(0, 60, 0, -50)), QBrush(QColor(Qt::white).darker(120)));
        }
        else {
            draw(p, rec, 60, QColor(0, 163, 217));
            draw(p, rec.adjusted(0, 0, 0, -50), 60, Qt::white);
            p.fillRect(QRect(rec.adjusted(0, 60, 0, -50)), QBrush(Qt::white));
        }

        QFont f;
        f.setPointSize(30);
        p.setFont(f);
        p.setPen(QPen(QColor(0, 163, 217)));
        p.drawText(rec.x() + 17, rec.y() + 80, list[i].current_time());

        QString address = book->sf_Firstplace;
        address.append("  -------------  ");
        address.append(book->sf_destination);

        f.setPointSize(15);
        p.setFont(f);
        p.setPen(QPen(Qt::white));
        p.drawText(rec.x() + 45, rec.y() + 130, address);
    }
}

void book_Widget3::mousePressEvent(QMouseEvent* e) {
    isPressed = true;
    current_pos_clicked = e->pos();
    update();
}

void book_Widget3::mouseReleaseEvent(QMouseEvent* e) {
    if (isPressed) {
        isPressed = false;
        if (current_i >= 0) {
            if (book->p[0].seat.price != 0) book->d_flight = list[current_i];
            else book->f_flight = list[current_i];

            current_pos = QPoint(0, 0);
            isPressed = false;
            isHovered = false;

            current_i = -1;
            emit clicked();
        }
        update();
    }
}

void book_Widget3::enterEvent(QEnterEvent* e) {
    isHovered = true;
    update();
}

void book_Widget3::leaveEvent(QEvent* e) {
    isHovered = false;
    isPressed = false;
    update();
}

void book_Widget3::mouseMoveEvent(QMouseEvent* e) {
    current_pos = e->pos();
    update();
}

void book_Widget3::setChooseAgain() {
    if (number) again->hide();
    else again->show();
}


bool checkCIC(const QString id) {
    if (id.size() != 12) return false;
    for (int i = 0; i < id.size(); i++) if (id[i] < '0' || id[i] > '9') return false;
    return true;
}

book_Widget4::book_Widget4(QWidget* parent, Book& B) : QWidget{parent} {
    this->book = &B;

    this->setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);

    isName = true;
    isDay = true;
    isCIC = true;
    isAll = true;

    isName2 = true;
    isDay2 = true;

    button2 = new MyPushButton(this);
    button2->setGeometry(1000, 390, 60, 40);
    button2->setText("NEXT");
    button2->setColor(QColor(32, 160, 214), QColor(32, 160, 214), Qt::white);

    button1 = new MyPushButton(this);
    button1->setGeometry(520, 390, 60, 40);
    button1->setText("RETURN");
    button1->setColor(QColor(32, 160, 214), QColor(32, 160, 214), Qt::white);

    i = 0;

    c_title = new MyComboBox(this);
    c_title->setRect(QRect(550, 170, 120, 150));
    c_title->setColor(QColor(32, 160, 214), Qt::white, QColor(26, 61, 124));
    c_title->addItem("Mr.");
    c_title->addItem("Mrs.");
    c_title->addItem("Ms.");
    c_title->setLower(true);

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(550, 240, 460, 30));
    line1->setColor(QColor(32, 160, 214), Qt::white, QColor(26, 61, 124));
    line1->isLined = true;
    line1->setOnlyLine(true);

    line2 = new QDateEdit(this);
    line2->setGeometry(QRect(550, 305, 205, 30));
    line2->setCalendarPopup(true);
    line2->setDisplayFormat("dd/MM/yyyy");
    line2->setDate(QDate::currentDate());
    line2->setMinimumDate(QDate(1, 1, 1925));
    line2->setMaximumDate(QDate::currentDate());

    line3 = new MyLineEdit(this);
    line3->setRect(QRect(815, 305, 205, 30));
    line3->setColor(QColor(32, 160, 214), Qt::white, QColor(26, 61, 124));
    line3->isLined = true;
    line3->setOnlyLine(true);

    c_title2 = new MyComboBox(this);
    c_title2->setRect(QRect(550, 520, 120, 150));
    c_title2->setColor(QColor(32, 160, 214), Qt::white, QColor(26, 61, 124));
    c_title2->addItem("Mr.");
    c_title2->addItem("Ms.");
    c_title2->setLower(true);
    c_title2->hide();

    line4 = new MyLineEdit(this);
    line4->setRect(QRect(550, 590, 460, 30));
    line4->setColor(QColor(32, 160, 214), Qt::white, QColor(26, 61, 124));
    line4->isLined = true;
    line4->setOnlyLine(true);
    line4->hide();

    line5 = new QDateEdit(this);
    line5->setGeometry(QRect(550, 655, 205, 30));
    line5->setCalendarPopup(true);
    line5->setDisplayFormat("dd/MM/yyyy");
    line5->setDate(QDate::currentDate());
    line5->setMinimumDate(QDate(1, 1, 2023));
    line5->setMaximumDate(QDate::currentDate());
    line5->hide();

    connect(c_title, &MyComboBox::out, this, [this](){
        line1->setFocus();
    });

    connect(line1, &MyLineEdit::returnPressed, this, [this](){
        QString name = line1->currentText();
        isName = true;
        for (int i = 0; i < name.size(); i++) {
            if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')) && name[i] != ' ') {
                isName = false;
                break;
            }
        }
        update();
        if (isName) line2->setFocus();
        else line1->setFocus();
    });

    connect(line1, &MyLineEdit::clickedOut, this, [this](){
        QString name = line1->currentText();
        isName = true;
        for (int i = 0; i < name.size(); i++) {
            if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')) && name[i] != ' ') {
                isName = false;
                break;
            }
        }
        update();
    });

    connect(line3, &MyLineEdit::returnPressed, this, [this](){
        isCIC = checkCIC(line3->currentText());
        if (!isCIC) line3->setFocus();
        else this->setFocus();
        update();
    });

    connect(line3, &MyLineEdit::clickedOut, this, [this](){
        isCIC = checkCIC(line3->currentText());
        update();
    });

    connect(line4, &MyLineEdit::returnPressed, this, [this](){
        QString name = line4->currentText();
        isName2 = true;
        for (int i = 0; i < name.size(); i++) {
            if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')) && name[i] != ' ') {
                isName2 = false;
                break;
            }
        }
        update();
        if (isName2) line5->setFocus();
        else line4->setFocus();
    });

    connect(line4, &MyLineEdit::clickedOut, this, [this](){
        QString name = line4->currentText();
        isName2 = true;
        for (int i = 0; i < name.size(); i++) {
            if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')) && name[i] != ' ') {
                isName2 = false;
                break;
            }
        }
        update();
    });


    connect(button1, &MyPushButton::clicked, this, [this](){
        isName = true;
        isDay = true;
        isAll = true;
        QString name = line1->currentText(), date = line2->text(), id = line3->currentText();
        if ((name.size() && date.size() && id.size()) ||  (isBaby && name.size() && date.size() && id.size() && line4->currentText().size() && line5->text().size())) {
            for (int i = 0; i < name.size(); i++) {
                if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')) && name[i] != ' ') {
                    isName = false;
                    break;
                }
            }
            isCIC = checkCIC(line3->currentText());
            if (isName && isDay && isCIC && isDay2 && isName2 && isDay2 && isName2) {
                book->p[i].name = name;
                book->p[i].ID = id;
                book->p[i].dob = date;
                book->p[i].title = c_title->currentText();

                if (isBaby) {
                    book->p[book->member - book->memberBaby + i].name = line4->currentText();
                    book->p[book->member - book->memberBaby + i].dob = line5->text();
                    book->p[book->member - book->memberBaby + i].title = c_title->currentText();
                }

                i--;

                setButton();
                return;
            }
        }
        else isAll = false;
        this->setFocus();
        update();
    });

    connect(button2, &MyPushButton::clicked, this, [this](){
        isName = true;
        isDay = true;
        isAll = true;
        QString name = line1->currentText(), date = line2->text(), id = line3->currentText();
        if ((!isBaby && name.size() && date.size() && id.size()) ||  (isBaby && name.size() && date.size() && id.size() && line4->currentText().size() && line5->text().size())) {
            for (int i = 0; i < name.size(); i++) {
                if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z')) && name[i] != ' ') {
                    isName = false;
                    break;
                }
            }
            isCIC = checkCIC(line3->currentText());

            if (isBaby) {
                isName2 = true;
                for (int i = 0; i < line4->currentText().size(); i++) {
                    if (!((line4->currentText()[i] >= 'a' && line4->currentText()[i] <= 'z') || (line4->currentText()[i] >= 'A' && line4->currentText()[i] <= 'Z')) && line4->currentText()[i] != ' ') {
                        isName2 = false;
                        break;
                    }
                }
            }
            else isName2 = true;

            if (isName && isDay && isCIC && isDay2 && isName2) {
                book->p[i].name = name;
                book->p[i].ID = id;
                book->p[i].dob = date;
                book->p[i].title = c_title->currentText();

                if (isBaby) {
                    book->p[book->member - book->memberBaby + i].name = line4->currentText();
                    book->p[book->member - book->memberBaby + i].dob = line5->text();
                    book->p[book->member - book->memberBaby + i].title = c_title->currentText();
                }

                if (button2->getText() == "NEXT") {
                    i++;
                    setButton();
                    return;
                }
                else {
                    emit success();
                }
            }
        }
        else isAll = false;
        this->setFocus();
        update();
    });
}

void book_Widget4::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    QPixmap image(":/images/sky.jpg");
    p.drawPixmap(0, 0, 1440,750, image);

    QRect rec(480, 100, 600, 350);
    p.fillRect(rec, QBrush(Qt::white));

    QFont font;
    font.setPointSize(20);
    font.setBold(true);
    p.setFont(font);

    QPen pen(QColor(32, 160, 214));
    pen.setWidth(2);
    p.setPen(pen);
    p.drawRect(rec);


    p.setPen(QPen(QColor(32, 160, 214).darker(150)));
    QString message = "Please enter the information of ";
    int j = 1;
    QString type = book->p[i].type;
    for (int k = i - 1; k >= 0; k--) {
        if (book->p[k].type == type) j++;
    }
    message.append(type);
    message.append(" ");
    message.append(QString::number(j));
    p.drawText(520, 140, message);

    p.setFont(QFont());
    p.setPen(QPen(QColor(32, 160, 214)));

    p.drawText(550, 230, "Name");
    p.drawText(550, 295, "Date of birth");
    p.drawText(815, 295, "Id of CIC");

    if (isBaby) {
        QRect rec1(480, 448, 600, 275);
        p.fillRect(rec1, QBrush(Qt::white));

        font.setPointSize(20);
        font.setBold(true);
        p.setFont(font);

        pen.setColor(QColor(32, 160, 214));
        pen.setWidth(2);
        p.setPen(pen);
        rec1.adjust(0, -348, 0, 0);
        p.drawRect(rec1);


        p.setPen(QPen(QColor(32, 160, 214).darker(150)));
        QString message = "Please enter the information of ";
        QString type = book->p[book->member - book->memberBaby + i].type;
        message.append(type);
        message.append(" ");
        message.append(QString::number(i + 1));

        p.drawText(520, 490, message);

        p.setFont(QFont());
        p.setPen(QPen(QColor(32, 160, 214)));

        p.drawText(550, 580, "Name");
        p.drawText(550, 645, "Date of birth");

        p.setPen(QPen(Qt::red));

        if (!isName2) p.drawText(650, 580, "This name is invalid!");
    }

    p.setPen(QPen(Qt::red));

    if (!isName) p.drawText(650, 230, "This name is invalid!");
    if (!isCIC) p.drawText(900, 295, "This ID is invalid!");
    if (!isAll) p.drawText(650, 90, "Please fill all!");
}

void book_Widget4::setButton() {
    if (i < this->book->memberBaby) {
        isBaby = true;
        c_title2->show();
        line4->show();
        line5->show();

        if (book->p[book->member - book->memberBaby + i].title == "Mr.") c_title2->setCurrentIndex(0);
        else c_title2->setCurrentIndex(1);
        line4->setText(book->p[book->member - book->memberBaby + i].name);
        line5->setDate(QDate::fromString(book->p[book->member - book->memberBaby + i].dob, "dd/MM/yyyy"));
    }
    else {
        isBaby = false;
        line4->hide();
        line5->hide();
    }


    if (book->p[i].title == "Mrs.") c_title->setCurrentIndex(1);
    else if (book->p[i].title == "Ms." ) c_title->setCurrentIndex(2);
    else c_title->setCurrentIndex(0);
    line1->setText(book->p[i].name);
    line2->setDate(QDate::fromString(book->p[i].dob, "dd/MM/yyyy"));
    line3->setText(book->p[i].ID);

    if (book->p[i].type == "Children") line2->setMinimumDate(QDate(1, 1, 1925));
    else line2->setMinimumDate(QDate(1, 1, 2009));

    if (i == 0) {
        button1->hide();
        if (i == book->member - 1 - book->memberBaby) {
            button2->setText("ENTER");
        }
        else button2->setText("NEXT");
    }
    else if (i == book->member - book->memberBaby - 1) {
        button1->show();
        button2->setText("ENTER");
    }
    else {
        button1->show();
        button2->setText("NEXT");
    }
    update();
}

void book_Widget4::clear() {
    line1->clear();
    line2->clear();
    line3->clear();
    c_title->setCurrentIndex(0);
    i = 0;

    isName = true;
    isDay = true;
    isCIC = true;
    isAll = true;

    isName2 = true;
    isDay2 = true;
}

book_Seat::book_Seat(QWidget* parrent, Book& B) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    this->B = &B;

    number = 0;
    number_choice = 0;
    number_bookedSeat = 0;
    flightCode = "";
    day = "";
    timego = "";

    currentSeat = -1;
    hoverSeat = -1;

    num_result = 0;

    isHovered = false;
    isPressed = false;

    for (int i = 0; i < 10; i++) result[i] = -1;

    enter = new MyPushButton(this);
    enter->setGeometry(1220, 600, 80, 40);
    enter->setText("Enter");
    enter->setColor(QColor(0, 163, 217), QColor(0, 163, 217), Qt::white);
    enter->hide();

    back = new MyPushButton(this);
    back->setGeometry(20, 20, 60, 40);
    back->setImage(":/images/return1.png");
    back->setColor(QColor(32, 160, 214), QColor(32, 160, 214), QColor(32, 160, 214));


    connect(enter, &MyPushButton::clicked, this, [this](){
        if (this->B->mode == 0) {
            this->B->p[0].seat = seats[result[0]];
            this->B->p[0].seat.price -= this->B->upFlight->getPrice();
            if (this->B->p[0].title == "Children") {
                this->B->p[0].seat.price *= 0.7;
            }
            if (this->B->Baby != NULL) {
                this->B->p[1].seat = seats[result[0]];
                this->B->p[1].seat.price = this->B->p[0].seat.price * 0.3;
            }
            emit success();
            return;
        }

        for (int i = 0; i < num_result; i++) {
            this->B->p[i].seat = seats[result[i]];
            if (this->B->p[i].title == "Children") {
                this->B->p[1].seat = seats[result[0]];
                this->B->p[i].seat.price *= 0.7;
            }
        }

        int index = 0;

        if (this->B->memberBaby > 0) {
            for (int i = this->B->member - this->B->memberBaby; i < this->B->member; i++) {
                this->B->p[i].seat = seats[result[index]];
                this->B->p[i].seat.price *= 0.3;
                index++;
            }
        }

        emit success();
    });

    connect(back, &MyPushButton::clicked, this, [this](){
        emit b();
        this->setFocus();

        num_result = 0;

        if (this->B->mode == 0) {
            this->setFocus();
            this->clear();
            return;
        }

        if (this->B->mode == 2 && this->B->d_flight.size() != 5) {
            for (int i = 0; i < this->B->member; i++) {
                if (result[i] >= 0) seats[result[i]].isSelected = false;
                this->B->p[i].seat2 = Seat();
            }
        }
        else {
            for (int i = 0; i < this->B->member; i++) {
                if (result[i] >= 0) seats[result[i]].isSelected = false;
                this->B->p[i].seat = Seat();
            }
        }

        this->setFocus();

        this->clear();
    });

}

void book_Seat::addSeats(QString nameFlight, QString day, QString timego) {
    this->flightCode = nameFlight;
    this->day = day;
    this->timego = timego;
    QString link = "C:/projectpbl/PBl2/";
    link.append(nameFlight);
    for (int i = 0; i < day.size(); i++) {
        if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
    }
    for (int i = 0; i < timego.size(); i++) {
        if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
    }
    link.append(".txt");

    QFile out(link);

    if (out.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream f(&out);
        f >> number;
        for (int i = 0; i < number; i++) {
            f >> seats[i].seatNumber;
            f >> seats[i].seatType;
            for (int i = 0; i < seats[i].seatType.size(); i++) {
                if (seats[i].seatType[i] == '_') {
                    seats[i].seatType[i] = ' ';
                    break;
                }
            }
            f >> seats[i].price;
            int x, y, width, height;
            f >> x;
            f >> y;
            f >> width;
            f >> height;
            seats[i].geometry = QRect(x, y, width, height);
            seats[i].isSelected = false;
            QString state;
            f >> state; //booked trống
            if (state == "unavailable") {
                seats[i].isAvailable = false;
                number_bookedSeat++;
            }
            else seats[i].isAvailable = true;
        }
        out.close();

        if (this->B->mode == 0) {
            for (int i = 0; i < number; i++) {
                if (this->B->upFlight->getSeat() == seats[i].seatNumber) {
                    seats[i].isAvailable = true;
                    seats[i].isSelected = false;
                }
            }
        }
    }
    else {
        link = "C:/projectpbl/PBl2/seat_map.txt";
        out.close();
        out.setFileName(link);
        out.open(QIODevice::ReadOnly | QIODevice::Text);

        QTextStream f(&out);
        f >> number;
        for (int i = 0; i < number; i++) {
            f >> seats[i].seatNumber;
            f >> seats[i].seatType;
            for (int j = 0; j < seats[i].seatType.size(); j++) {
                if (seats[i].seatType[j] == '_') {
                    seats[i].seatType[j] = ' ';
                    break;
                }
            }
            f >> seats[i].price;
            int x, y, width, height;
            f >> x;
            f >> y;
            f >> width;
            f >> height;
            seats[i].geometry = QRect(x, y, width, height);
            seats[i].isSelected = false;
            QString state;
            f >> state; //unavailable available
            if (state == "unavailable") seats[i].isAvailable = false;
            else seats[i].isAvailable = true;
        }

        Node<priceLine>* current = this->B->listPrice->head;
        while (current != NULL) {
            if (current->data.price != 0 && current->data.from == this->B->destination && current->data.to == this->B->Firstplace) {
                this->adjustPrice(current->data.price);
            }
            current = current->next;
        }

        out.close();
    }
}

void book_Seat::saveToFile() {
    QString link = "C:/projectpbl/PBl2/";
    link.append(flightCode);
    for (int i = 0; i < day.size(); i++) {
        if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
    }
    for (int i = 0; i < timego.size(); i++) {
        if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
    }
    link.append(".txt");

    QFile in(link);
    in.open(QIODevice::WriteOnly | QIODevice::Text);
    QTextStream f(&in);
    f << number << "\n";
    for (int i = 0; i < number; i ++) {
        f << seats[i].seatNumber << " ";
        for (int j = 0; j < seats[i].seatType.size(); j++) {
            if (seats[i].seatType[j] == ' ') {
                seats[i].seatType[j] = '_';
                break;
            }
        }
        f << seats[i].seatType << " ";
        f << seats[i].price << " ";
        f << seats[i].geometry.x() << " ";
        f << seats[i].geometry.y() << " ";
        f << seats[i].geometry.width() << " ";
        f << seats[i].geometry.height() << " ";
        if (!(seats[i].isAvailable) || seats[i].isSelected) f << "unavailable\n";
        else f << "available\n";
    }
}

void book_Seat::mousePressEvent(QMouseEvent* e) {
    if (this->B->mode != 0) {
        for (int i = 0; i < number; i++) {
            if (seats[i].geometry.contains(e->pos())) {
                if (seats[i].isAvailable == false) continue;
                if (number_choice == num_result && seats[i].isSelected == false) return;
                currentSeat = i;
                isPressed = true;
                update();
                return;
            }
        }
    }
    else {
        for (int i = 0; i < number; i++) {
            if (seats[i].seatType != "Bussiness") return;
            if (seats[i].geometry.contains(e->pos())) {
                if (seats[i].isAvailable == false) continue;
                if (number_choice == num_result && seats[i].isSelected == false) return;
                currentSeat = i;
                isPressed = true;
                update();
                return;
            }
        }
    }
}

void book_Seat::mouseReleaseEvent(QMouseEvent* e) {
    if (currentSeat != -1 && isPressed && seats[currentSeat].geometry.contains(e->pos())) {
        if (seats[currentSeat].isSelected) {
            for (int i = 0; i < number_choice; i++) {
                if (result[i] >= 0) {
                    if (seats[result[i]].seatNumber == seats[currentSeat].seatNumber) {
                        result[i] = -1;
                        break;
                    }
                }
            }
            num_result--;
            seats[currentSeat].isSelected = false;
        }
        else {
            for (int i = 0; i < number_choice; i++) {
                if (result[i] == -1) {
                    result[i] = currentSeat;
                    break;
                }
            }
            num_result++;
            seats[currentSeat].isSelected = true;
        }
    }
    isPressed = false;
    currentSeat = -1;
    update();
    if (number_choice == num_result) {
        enter->show();
    }
    else enter->hide();
}

void book_Seat::mouseMoveEvent(QMouseEvent* e) {
    for (int i = 0; i < number; i++) {
        if (seats[i].geometry.contains(e->pos())) {
            if (seats[i].isAvailable == false) continue;
            hoverSeat = i;
            update();
            return;
        }
    }
    hoverSeat = -1;
    currentSeat = -1;
    update();
}

void book_Seat::keyPressEvent(QKeyEvent* e) {

}

void book_Seat::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), QBrush(Qt::white));

    QPixmap image(":/images/seatMap.png");
    p.drawPixmap(0, 0, 1440, 360, image);

    QPixmap image1(":/images/Frame 28.png");
    p.drawPixmap(20, 360, 387, 354, image1);

    p.setPen(QPen(Qt::white));

    QColor color;

    for (int i = 0; i < number; i ++) {
        if (!seats[i].isAvailable) {
            color = Qt::red;
            p.fillRect(seats[i].geometry, QBrush(color));
        }
        else {
            if (seats[i].isSelected) {
                if (seats[i].seatType == "Bussiness") {
                    color = QColor(235, 174, 45);
                    if (i == currentSeat) color = QColor(235, 174, 45).lighter(150);
                    else if (i == hoverSeat) color = QColor(235, 174, 45).lighter(120);
                }
                else if (seats[i].seatType == "Economy") {
                    color = QColor(82, 139, 208);
                    if (i == currentSeat) color = QColor(82, 139, 208).lighter(150);
                    else if (i == hoverSeat) color = QColor(82, 139, 208).lighter(120);
                }
                else {
                    color = QColor(34, 139, 34);
                    if (i == currentSeat) color = QColor(34, 139, 34).lighter(150);
                    else if (i == hoverSeat) color = QColor(34, 139, 34).lighter(120);
                }
                p.fillRect(seats[i].geometry, QBrush(color));
                for (int j = 0; j < number_choice; j++) {
                    if (result[j] > 0) {
                        if (seats[result[j]].seatNumber == seats[i].seatNumber) p.drawText(seats[i].geometry, Qt::AlignCenter, QString::number(j + 1));
                    }
                }
            }
            else {
                if (seats[i].seatType == "Bussiness") {
                    color = QColor(171, 171, 72);
                    if (i == currentSeat) color = QColor(171, 171, 72).lighter(150);
                    else if (i == hoverSeat) color = QColor(171, 171, 72).lighter(120);
                }
                else if (seats[i].seatType == "Economy") {
                    color = QColor(82, 185, 208);
                    if (i == currentSeat) color = QColor(82, 185, 208).lighter(150);
                    else if (i == hoverSeat) color = QColor(82, 185, 208).lighter(120);
                }
                else {
                    color = QColor(200, 200, 200);
                    if (i == currentSeat) color = QColor(200, 200, 200).lighter(150);
                    else if (i == hoverSeat) color = QColor(200, 200, 200).lighter(120);
                }
                p.fillRect(seats[i].geometry, QBrush(color));
            }
        }
    }

    if(hoverSeat != -1){

        QPixmap image2;
        if(seats[hoverSeat].seatType == "Bussiness") image2.load(":/images/Frame 30.png");
        else if(seats[hoverSeat].seatType == "Economy") image2.load(":/images/Frame 29.png");
        else if(seats[hoverSeat].seatType == "Super Economy") image2.load(":/images/Frame 34.png");

        p.drawPixmap(510,360,416,144, image2);
    }
}

bool book_Seat::isEnough() {
    if (number_bookedSeat == number || B->member - B->memberBaby > number - number_bookedSeat) return false;
    number_choice = B->member - B->memberBaby;
    return true;
}

int book_Seat::adjustPrice(int price) {
    if (abs(price) <= 100) {
        for (int i = 0; i < number; i ++) seats[i].price = (1 - float(price) / 100) * seats[i].price;
    }
    else {
        for (int i = 0; i < number; i ++) {
            seats[i].price += price;
            if (seats[i].price < 0) seats[i].price = 0;
        }
    }
    return seats[number - 1].price;
}

void book_Seat::clear() {
    number = 0;
    number_bookedSeat = 0;
    flightCode = "";

    currentSeat = -1;
    hoverSeat = -1;

    num_result = 0;

    isHovered = false;
    isPressed = false;

    for (int i = 0; i < 10; i++) result[i] = -1;

    enter->hide();
}

void book_Seat::deleteBooked(F_ticket F) {
    this->addSeats(F.current_flight_code(), F.getDepartureDay(), F.getTimeGo());

    for (int i = 0; i < number; i++) {
        if (seats[i].seatNumber == F.getSeat() && seats[i].seatType == F.getType()) {
            seats[i].isSelected = false;
            seats[i].isAvailable = true;
            break;
        }
    }

    this->saveToFile();
}


book_chooseagain::book_chooseagain(QWidget* parrent, Book& B) : QWidget{parrent} {
    this->B = &B;

    this->setFocusPolicy(Qt::StrongFocus);

    day = new QDateEdit(this);
    day->setGeometry(QRect(760, 250, 120, 35));
    day->setCalendarPopup(true);
    day->setDisplayFormat("dd/MM/yyyy");
    day->setDate(QDate::fromString(this->B->day2));

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 60, 40);
    re->setImage(":/images/return1.png");
    re->setColor(QColor(32, 160, 214), QColor(32, 160, 214), QColor(32, 160, 214));

    enter = new MyPushButton(this);
    enter->setGeometry(QRect(950, 515, 80, 40));
    enter->setColor(Qt::white, Qt::white, QColor(32, 160, 214));
    enter->setText("FIND");
    QFont f;
    f.setBold(true);
    enter->setFont(f);

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 60, 40);
    re->setImage(":/images/return1.png");
    re->setColor(QColor(32, 160, 214), QColor(32, 160, 214), QColor(32, 160, 214));


    connect(enter, &MyPushButton::clicked, this, [this]() {
        this->B->day2 = day->text();

        emit ok();

        this->setFocus();
    });

    connect(re, &MyPushButton::clicked, this, [this](){
        emit back();
        this->setFocus();
    });

}

void book_chooseagain::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);


    QPixmap image(":/images/sky.jpg");
    p.drawPixmap(0, 0, 1440,750, image);

    QRect rec(500, 100, 400, 475);
    p.fillRect(rec, Qt::white); //QColor(255, 240, 230)

    p.fillRect(QRect(690, 515, 80, 40), QBrush(QColor(240, 164, 58)));
    p.setPen(QPen(Qt::white));
    p.drawText(700, 540, "Round trip");

    p.fillRect(QRect(550, 515, 80, 40), QBrush(QColor(240, 164, 58)));
    p.setPen(QPen(Qt::white));
    p.drawText(565, 540, "One way");

    QFont f;
    f.setBold(true);
    f.setPointSize(12);
    p.setFont(f);
    p.setPen(QPen(QColor(32, 160, 214)));

    p.drawText(530, 170, "Numbers of people");
    p.drawText(530, 245, "Departure day");
    p.drawText(760, 245, "Return day");
    p.drawText(530, 340, "From");
    p.drawText(530, 420, "To");
    p.drawText(530, 505, "Type of ticket");

    f.setBold(false);
    p.setFont(f);

    QPen line(2), text;

    QRect num(690, 150, 140, 30);
    p.fillRect(num, QBrush(QColor(240, 164, 58)));
    line.setColor(QColor(155, 209, 160));
    p.setPen(line);
    p.drawRect(num);
    text.setColor(Qt::white);
    p.setPen(text);
    p.drawText(num, Qt::AlignCenter, QString::number(this->B->member));


    QRect day(530, 250, 120, 35);
    p.fillRect(day, Qt::white);
    line.setColor(QColor(155, 209, 160));
    p.setPen(line);
    p.drawRect(day);
    text.setColor(Qt::black);
    p.setPen(text);
    p.drawText(day, Qt::AlignCenter, this->B->day);

    QRect from(590, 350, 300, 35);
    p.fillRect(from, QBrush(QColor(240, 164, 58)));
    line.setColor(QColor(155, 209, 160));
    p.setPen(line);
    p.drawRect(from);
    text.setColor(Qt::white);
    p.setPen(text);
    p.drawText(from, Qt::AlignCenter, this->B->Firstplace);

    QRect to(590, 430, 300, 35);
    p.fillRect(to, QBrush(QColor(240, 164, 58)));
    line.setColor(QColor(155, 209, 160));
    p.setPen(line);
    p.drawRect(to);
    text.setColor(Qt::white);
    p.setPen(text);
    p.drawText(to, Qt::AlignCenter, this->B->destination);


    QPen pen(QColor(173, 137, 43), 5);
    int size = this->width() / 5;
    f.setPointSize(size);
    p.setFont(f);
    p.setPen(pen);

    QFont font;
    font.setFamily("Arial");
    font.setBold(true);
    int fontSize = rect().height() / 15;
    font.setPointSize(fontSize);
    p.setFont(font);
    p.translate(10, 0);
    QPen pen1(Qt::white);
    p.setPen(pen1);
    p.drawText(100, 60, " AIRLINE");

    p.setFont(QFont());
    p.setPen(QPen(Qt::red));

}

void book_chooseagain::setDay() {
    QDate date = QDate::fromString(this->B->day, "dd/MM/yyyy");
    date = date.addDays(1);
    day->setMinimumDate(date);
}


book_ConfirmPrice::book_ConfirmPrice(QWidget* parrent, Book& B) : QWidget{parrent} {
    this->B = &B;

    this->setFocusPolicy(Qt::StrongFocus);

    sumPrice = 0;
    discoutPrice = 0;

    isOnlyNum = true;
    isBigger = false;
    isMax = false;

    signIn = new MyPushButton(this);
    signIn->setGeometry(1021, 630, 80, 40);
    signIn->setColor(QColor(0, 163, 217), QColor(0, 163, 217), Qt::white);
    signIn->setText("Sign in");

    cont = new MyPushButton(this);
    cont->setGeometry(1141, 630, 80, 40);
    cont->setColor(QColor(0, 163, 217), QColor(0, 163, 217), Qt::white);
    cont->setText("Continue");

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(345, 425, 100, 50));
    line1->isLined = true;
    line1->setColor(QColor(0, 163, 217), QColor(255, 240, 230), QColor(0, 163, 217));
    line1->setText("0");

    back = new MyPushButton(this);
    back->setGeometry(20, 20, 60, 40);
    back->setImage(":/images/return1.png");
    back->setColor(QColor(0, 163, 217), QColor(0, 163, 217), QColor(0, 163, 217));

    this->adjustState();

    connect(signIn, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        emit sign_in();
    });

    connect(cont, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (isOnlyNum && !isBigger && !isMax) {
            if (this->B->passenger != NULL) {
                this->B->passenger->adjustPoint(- 1 * discoutPrice / 100000);
                this->B->passenger->adjustPoint(sumPrice / 1000000);
            }
            sumPrice -= discoutPrice;
            emit next(sumPrice);
        }

        for (int i = 0; i < this->B->member; i++) {
            if (this->B->mode == 1) this->B->p[i].seat.price -= discoutPrice / this->B->member;
            else this->B->p[i].seat.price -= discoutPrice / (2 * this->B->member);
        }

        update();
    });

    connect(back, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        emit b();
    });

    connect(line1, &MyLineEdit::returnPressed, this, [this](){
        QString num = line1->currentText();
        isOnlyNum = true;
        for (int i = 0; i < num.size(); i++) {
            if (num[i] < '0' && num[i] > '9') {
                isOnlyNum = false;
                line1->setFocus();
                break;
            }
        }
        if (isOnlyNum) {
            if (num.toInt() > this->B->passenger->getPoint()) {
                isBigger = true;
                line1->setFocus();
            }
            else {
                discoutPrice = num.toInt() * 100000;
                isBigger = false;

                if (discoutPrice > sumPrice) {
                    int i = sumPrice / 100000;
                    discoutPrice = i * 100000;
                    line1->setText(QString::number(i));
                }
            }
        }

        update();
    });

    connect(line1, &MyLineEdit::clickedOut, this, [this](){
        QString num = line1->currentText();
        isOnlyNum = true;
        for (int i = 0; i < num.size(); i++) {
            if (num[i] < '0' && num[i] > '9') {
                isOnlyNum = false;
                break;
            }
        }
        if (isOnlyNum) {
            if (num.toInt() > this->B->passenger->getPoint()) {
                isBigger = true;
            }
            else {
                discoutPrice = num.toInt() * 100000;
                isBigger = false;
            }
        }

        update();
    });
}

void book_ConfirmPrice::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.fillRect(rect(), QBrush(QColor(255, 240, 230)));

    QPixmap image(":/images/Frame 26.png");
    p.drawPixmap(159, 0, image);

    QFont font;
    font.setPointSize(50);
    font.setBold(true);
    font.setItalic(true);
    p.setFont(font);

    p.setPen(QPen(QColor()));
    QString code = B->code_book;
    code.insert(0, "#");
    p.drawText(829, 80, code);

    p.setPen(QPen(QColor(Qt::red)));

    font.setItalic(false);
    font.setPointSize(40);
    p.setFont(font);
    if (B->passenger != NULL) {
        p.drawText(345, 305, QString::number(B->passenger->getPoint()));
        font.setItalic(true);
        font.setPointSize(15);
        p.setFont(font);
        if (!isOnlyNum || isBigger || isMax) p.drawText(465, 455, "Invalid points!");
    }
    else {
        p.drawText(345, 305, "0");
        p.fillRect(QRect(159, 380, 1122, 160), QBrush(Qt::white));
        discoutPrice = 0;
    }

    font.setItalic(false);
    font.setPointSize(15);
    p.setFont(font);
    p.drawText(485, 602, QString::number(sumPrice));
    p.drawText(485, 640, QString::number(discoutPrice));
    p.drawText(485, 683, QString::number(sumPrice - discoutPrice));
}

void book_ConfirmPrice::adjustState() {
    sumPrice = 0;
    for (int i = 0; i < B->member; i++) sumPrice += B->p[i].seat.price;
    if (this->B->mode == 2) {
        for (int i = 0; i < B->member; i++) sumPrice += B->p[i].seat.price;
    }

    if (this->B->passenger != NULL) {
        signIn->hide();
        line1->show();
        line1->setText("0");
    }
    else {
        signIn->show();
        line1->hide();
    }

    if (this->B->mode == 0) {
        signIn->hide();
    }
}


book_Transfer::book_Transfer(QWidget* parrent, Book& B) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);

    this->B = &B;

    QFont font;
    font.setBold(true);

    button1 = new MyPushButton(this);
    button1->setGeometry(836, 594, 80, 40);
    button1->setColor(Qt::white, Qt::white, Qt::blue);
    button1->setText("Enter");
    button1->setFont(font);

    connect(button1, &MyPushButton::clicked, this, [this](){
        emit ok();
        this->setFocus();
    });
}

void book_Transfer::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QFont font;
    font.setPointSize(8);
    font.setBold(true);
    p.setFont(font);

    QPixmap image(":/images/Frame 20.png");
    p.drawPixmap(159, 0, image);
    p.drawText(759, 326, QString::number(this->sum));
    p.drawText(824, 365, this->B->code_book);

}

void book_Transfer::addPrice(int sum) {
    this->sum = sum;
}


book_noPassenger::book_noPassenger(QWidget* parrent, Book& B) : QWidget{parrent} {
    this->B = &B;

    this->setFocusPolicy(Qt::StrongFocus);

    isPhone = true;
    isAll = true;

    email = new MyLineEdit(this);
    email->setRect(QRect(550, 220, 460, 30));
    email->setColor(QColor(32, 160, 214), Qt::white, QColor(26, 61, 124));
    email->isLined = true;
    email->setOnlyLine(true);

    phone = new MyLineEdit(this);
    phone->setRect(QRect(550, 305, 205, 30));
    phone->setColor(QColor(32, 160, 214), Qt::white, QColor(26, 61, 124));
    phone->isLined = true;
    phone->setOnlyLine(true);

    enter = new MyPushButton(this);
    enter->setGeometry(1000, 390, 60, 40);
    enter->setText("ENTER");
    enter->setColor(QColor(32, 160, 214), QColor(32, 160, 214), Qt::white);

    connect(email, &MyLineEdit::returnPressed, this, [this]() {
        QString em = "@gmail.com", e = email->currentText();
        if (em.size() == 0) return;
        if (e.size() != 0) {
            for (int i = 0; i < e.size(); i ++) {
                if (i == e.size() - 1) {
                    e.insert(i + 1, em);
                    break;
                }
                else if (e[i + 1] == '@') {
                    e = e.mid(0, i); //mid ~ substr
                    e.insert(i + 1, em);
                    break;
                }
            }
            email->setText(e);
            phone->setFocus();
        }
    });

    connect(email, &MyLineEdit::clickedOut, this, [this]() {
        QString em = "@gmail.com", e = email->currentText();
        if (em.size() == 0) return;
        if (e.size() != 0) {
            for (int i = 0; i < e.size(); i ++) {
                if (i == e.size() - 1) {
                    e.insert(i + 1, em);
                    break;
                }
                else if (e[i + 1] == '@') {
                    e = e.mid(0, i); //mid ~ substr
                    e.insert(i + 1, em);
                    break;
                }
            }
            email->setText(e);
        }
    });

    connect(phone, &MyLineEdit::returnPressed, this, [this]() {
        QString num = phone->currentText();
        isPhone =  true;
        if (num.size() != 10) isPhone =  false;
        for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
        if (num.size() == 0) isPhone = true;
        update();

        if (!isPhone) phone->setFocus();
        else phone->setFocus();
    });

    connect(phone, &MyLineEdit::clickedOut, this, [this]() {
        QString num = phone->currentText();
        isPhone =  true;
        if (num.size() != 10) isPhone =  false;
        for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
        if (num.size() == 0) isPhone = true;
        update();
    });

    connect(enter, &MyPushButton::clicked, this, [this](){
        this->setFocus();

        isAll = true;
        if (email->currentText().size() * phone->currentText().size() == 0) isAll = false;

        QString num = phone->currentText();
        isPhone =  true;
        if (num.size() != 10) isPhone =  false;
        for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
        if (num.size() == 0) isPhone = true;

        if (isPhone && isAll) {
            QString code = "";
            code.append(phone->currentText());
            code.append(email->currentText());
            this->B->codePassenger = code;
            emit ok();
            this->clear();
        }

        update();
    });

}

void book_noPassenger::paintEvent(QPaintEvent* ) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    QPixmap image(":/images/sky.jpg");
    p.drawPixmap(0, 0, 1440,750, image);

    QRect rec(480, 100, 600, 350);
    p.fillRect(rec, QBrush(Qt::white));

    QFont font;
    font.setPointSize(20);
    font.setBold(true);
    p.setFont(font);

    QPen pen(QColor(32, 160, 214));
    pen.setWidth(2);
    p.setPen(pen);
    p.drawRect(rec);


    if (!isAll) p.setPen(QPen(Qt::red));
    else p.setPen(QPen(QColor(32, 160, 214).darker(150)));

    QString message = "Please fill all of this information!";
    p.drawText(560, 150, message);

    p.setFont(QFont());
    p.setPen(QPen(QColor(32, 160, 214)));

    p.drawText(550, 210, "Email");
    p.drawText(550, 295, "Phone");

    p.setPen(QPen(Qt::red));

    if (!isPhone) p.drawText(550, 355, "This number phone is invalid!");

}

void book_noPassenger::clear() {
    email->clear();
    phone->clear();

    isAll = true;
    isPhone = true;
}


book_mainWidget::book_mainWidget(QWidget* parent, Book& B) : QWidget{parent} {
    this->book = &B;

    s = new QStackedWidget(this);

    book_Widget1 *s1 = new book_Widget1(this, B);
    s->addWidget(s1);

    book_Widget2 *s2 = new book_Widget2(this, B);
    s->addWidget(s2);

    book_Widget3 *s3 = new book_Widget3(this, B);
    s->addWidget(s3);

    book_Seat *s4 = new book_Seat(this, B);
    s->addWidget(s4);

    book_Seat *s5 = new book_Seat(this, B);
    s->addWidget(s5);

    book_chooseagain *s6 = new book_chooseagain(this, B);
    s->addWidget(s6);

    book_ConfirmPrice *s7 = new book_ConfirmPrice(this, B);
    s->addWidget(s7);

    signIn *s8 = new signIn(this, *(this->book->list));
    s->addWidget(s8);

    book_Widget4 *s9 = new book_Widget4(this, B);
    s->addWidget(s9);

    book_Transfer *s10 = new book_Transfer(this, B);
    s->addWidget(s10);

    QGridLayout *layout = new QGridLayout(this);
    layout->addWidget(s);

    book_noPassenger* s11 = new book_noPassenger(this, B);
    s->addWidget(s11);

    //s->setCurrentIndex(5);

    connect(s1, &book_Widget1::find, this, [this, s3, s4](){
        Node<Flight> *current = s3->l.head;
        s3->number = 0;
        while (current != NULL) {
            if (current->data.Equal( book->Firstplace, book->destination, book->day)) {
                s4->addSeats(current->data.current_flight_code(), current->data.getDate(), current->data.getTimeGo());
                if (s4->isEnough()) s3->list[s3->number++] = current->data;
            }
            current = current->next;
        }
        s->setCurrentIndex(2);
    });

    connect(s1, &book_Widget1::change, this, [this](){
        s->setCurrentIndex(1);
    });

    connect(s1, &book_Widget1::back, this, [this](){
        emit back(book->passenger);
    });

    connect(s2, &book_Widget2::change, this, [this](){
        s->setCurrentIndex(0);
    });

    connect(s2, &book_Widget2::find, this, [this, s3, s4](){
        Node<Flight> *current = s3->l.head;
        s3->number = 0;
        while (current != NULL) {
            if (current->data.Equal( book->Firstplace, book->destination, book->day)) {
                s4->addSeats(current->data.current_flight_code(), current->data.getDate(), current->data.getTimeGo());
                qDebug() << "oke";
                if (s4->isEnough()) s3->list[s3->number++] = current->data;
            }
            current = current->next;
        }
        s->setCurrentIndex(2);
    });

    connect(s2, &book_Widget2::back, this, [this](){
        emit back(book->passenger);
    });

    connect(s3, &book_Widget3::clicked, this, [this, s4, s5](){
        if (book->d_flight.size() == 5){
            //qDebug() << "1";
            s4->addSeats(this->book->f_flight.current_flight_code(), this->book->f_flight.getDate(), this->book->f_flight.getTimeGo());

            s->setCurrentIndex(3);
        }
        else {
            //qDebug() << "2";
            s5->addSeats(this->book->f_flight.current_flight_code(), this->book->f_flight.getDate(), this->book->f_flight.getTimeGo());

            s->setCurrentIndex(4);
        }
    });

    connect(s3, &book_Widget3::back, this, [this](){
        if (book->mode == 1) {
            s->setCurrentIndex(0);
            book->f_flight = Flight();
        }
        else {
            if (book->p[0].seat.isSelected) {
                s->setCurrentIndex(3);
                book->d_flight = Flight();
            }
            else {
                s->setCurrentIndex(1);
                book->f_flight = Flight();
            }
        }
    });

    connect(s3, &book_Widget3::chooseAgain, this, [this, s6](){
        s->setCurrentIndex(5);

        s6->setDay();
    });

    connect(s4, &book_Seat::success, this, [this, s3, s5, s7](){
        if (book->mode == 1) {
            this->book->addBookCode();
            s7->adjustState();
            s->setCurrentIndex(6);
        }
        else {
            Node<Flight> *current = s3->l.head;
            s3->number = 0;
            while (current != NULL) {
                if (current->data.Equal(book->destination, book->Firstplace, book->day2)) {
                    s5->addSeats(current->data.current_flight_code(), current->data.getDate(), current->data.getTimeGo());
                    if (s5->isEnough()) s3->list[s3->number++] = current->data;
                }
                current = current->next;
            }
            s3->setChooseAgain();
            s->setCurrentIndex(2);
        }
    });

    connect(s4, &book_Seat::b, this, [this, s3, s5, s4](){
        if (book->mode == 2) {
            Node<Flight> *current = s3->l.head;
            s3->number = 0;
            while (current != NULL) {
                if (current->data.Equal( book->Firstplace, book->destination, book->day)) {
                    s5->addSeats(current->data.current_flight_code(), current->data.getDate(), current->data.getTimeGo());
                    if (s5->isEnough()) s3->list[s3->number++] = current->data;
                }
                current = current->next;
            }
        }
        for (int i = 0; i < book->member; i++) book->p[i].seat = Seat();
        //qDebug() << "a:" << s4->number_choice;
        s->setCurrentIndex(2);
    });

    connect(s5, &book_Seat::success, this, [this, s7](){
        this->book->addBookCode();
        s7->adjustState();
        s->setCurrentIndex(6);
    });

    connect(s5, &book_Seat::b, this, [this](){
        for (int i = 0; i < book->member; i++) book->p[i].seat2 = Seat();
        s->setCurrentIndex(2);
    });

    connect(s6, &book_chooseagain::ok, this, [this, s3, s5](){
        Node<Flight> *current = s3->l.head;
        s3->number = 0;
        while (current != NULL) {
            if (current->data.Equal(book->destination, book->Firstplace, book->day2)) {
                s5->addSeats(current->data.current_flight_code(), current->data.getDate(), current->data.getTimeGo());
                if (s5->isEnough()) s3->list[s3->number++] = current->data;
            }
            current = current->next;
        }
        s3->setChooseAgain();
        s->setCurrentIndex(2);
    });

    connect(s6, &book_chooseagain::back, this, [this](){
        s->setCurrentIndex(2);
    });

    connect(s8, &signIn::success, this, [this, s8, s7](Passenger& P){
        s8->clear();
        s->setCurrentIndex(6);
        this->book->addPassenger(&P);
        s7->adjustState();
    });

    connect(s8, &signIn::back, this, [this](){
        s->setCurrentIndex(6);
    });

    connect(s7, &book_ConfirmPrice::next, this, [this, s9, s4, s5, s10](int sum){
        s->setCurrentIndex(8);
        s4->saveToFile();
        s5->saveToFile();
        s9->setButton();
        s10->addPrice(sum);
    });

    connect(s7, &book_ConfirmPrice::b, this, [this](){
        if (this->book->mode == 1) {
            s->setCurrentIndex(3);
        }
        else {
            s->setCurrentIndex(4);
        }
    });

    connect(s7, &book_ConfirmPrice::sign_in, this, [this](){
        s->setCurrentIndex(7);
    });

    connect(s9, &book_Widget4::success, this, [this](){
        if (this->book->passenger == NULL) {
            s->setCurrentIndex(10);
        }
        else {
            for (int i = 0; i < book->member - book->memberBaby; i++) {
                book->addBookTicket(i);
                F_ticket current = F_ticket(book->f_flight, book->passenger->getName(), book->p[i].name, book->p[i].title, book->p[i].type, book->p[i].ID, book->p[i].code_tic, book->p[i].seat.seatType, book->p[i].seat.seatNumber, book->p[i].seat.price, book->code_book);
                book->listTicket->push_back(current);

                if (book->memberBaby > i) {
                    book->addBookTicket(book->member - book->memberBaby + i);
                    F_ticket current2 = F_ticket(book->f_flight, book->passenger->getName(), book->p[book->member - book->memberBaby + i].name, book->p[book->member - book->memberBaby + i].title, book->p[book->member - book->memberBaby + i].type, book->p[book->member - book->memberBaby + i].ID, book->p[book->member - book->memberBaby + i].code_tic, book->p[book->member - book->memberBaby + i].seat.seatType, book->p[book->member - book->memberBaby + i].seat.seatNumber, book->p[book->member - book->memberBaby + i].seat.price, book->code_book);
                    book->listTicket->push_back(current2);
                }
            }
            if (book->mode == 2) {
                for (int i = 0; i < book->member - book->memberBaby; i++) {
                    book->addBookTicket(i);
                    F_ticket current = F_ticket(book->d_flight, book->passenger->getName(), book->p[i].name, book->p[i].title, book->p[i].type, book->p[i].ID, book->p[i].code_tic, book->p[i].seat2.seatType, book->p[i].seat2.seatNumber, book->p[i].seat2.price, book->code_book);
                    book->listTicket->push_back(current);

                    if (book->memberBaby > i) {
                        book->addBookTicket(book->member - book->memberBaby + i);
                        F_ticket current2 = F_ticket(book->d_flight, book->passenger->getName(), book->p[book->member - book->memberBaby + i].name, book->p[book->member - book->memberBaby + i].title, book->p[book->member - book->memberBaby + i].type, book->p[book->member - book->memberBaby + i].ID, book->p[book->member - book->memberBaby + i].code_tic, book->p[book->member - book->memberBaby + i].seat.seatType, book->p[book->member - book->memberBaby + i].seat.seatNumber, book->p[book->member - book->memberBaby + i].seat.price, book->code_book);
                        book->listTicket->push_back(current2);
                    }
                }
            }
            s->setCurrentIndex(9);

        }
    });

    connect(s10, &book_Transfer::ok, this, [this, s1, s2, s4, s8, s9](){
        s1->clear();
        s2->clear();
        s4->clear();
        s8->clear();
        s9->clear();
        s->setCurrentIndex(0);
        emit ready(book->passenger);
    });

    connect(s11, &book_noPassenger::ok, this, [this](){
        for (int i = 0; i < book->member - book->memberBaby; i++) {
            book->addBookTicket(i);
            book->listTicket->push_back(F_ticket(book->f_flight, book->codePassenger, book->p[i].name, book->p[i].title, book->p[i].type, book->p[i].ID, book->p[i].code_tic, book->p[i].seat.seatType, book->p[i].seat.seatNumber, book->p[i].seat.price, book->code_book));

            if (book->memberBaby > i) {
                book->addBookTicket(book->member - book->memberBaby + i);
                F_ticket current2 = F_ticket(book->f_flight, book->codePassenger, book->p[book->member - book->memberBaby + i].name, book->p[book->member - book->memberBaby + i].title, book->p[book->member - book->memberBaby + i].type, book->p[book->member - book->memberBaby + i].ID, book->p[book->member - book->memberBaby + i].code_tic, book->p[book->member - book->memberBaby + i].seat.seatType, book->p[book->member - book->memberBaby + i].seat.seatNumber, book->p[book->member - book->memberBaby + i].seat.price, book->code_book);
                book->listTicket->push_back(current2);
            }
        }
        if (book->mode == 2) {
            for (int i = 0; i < book->member - book->memberBaby; i++) {
                book->addBookTicket(i);
                F_ticket current = F_ticket(book->d_flight, book->codePassenger, book->p[i].name, book->p[i].title, book->p[i].type, book->p[i].ID, book->p[i].code_tic, book->p[i].seat.seatType, book->p[i].seat.seatNumber, book->p[i].seat.price, book->code_book);
                book->listTicket->push_back(current);

                if (book->memberBaby > i) {
                    book->addBookTicket(book->member - book->memberBaby + i);
                    F_ticket current2 = F_ticket(book->d_flight, book->codePassenger, book->p[book->member - book->memberBaby + i].name, book->p[book->member - book->memberBaby + i].title, book->p[book->member - book->memberBaby + i].type, book->p[book->member - book->memberBaby + i].ID, book->p[book->member - book->memberBaby + i].code_tic, book->p[book->member - book->memberBaby + i].seat.seatType, book->p[book->member - book->memberBaby + i].seat.seatNumber, book->p[book->member - book->memberBaby + i].seat.price, book->code_book);
                    book->listTicket->push_back(current2);
                }
            }
        }

        s->setCurrentIndex(9);
    });
}

book_Upgrade::book_Upgrade(QWidget* parrent, Book& B, MyLinkedList<F_ticket>* list) : QWidget{parrent} {
    this->setGeometry(0, 0, 1440, 750);

    this->s = new QStackedWidget(this);
    s->setGeometry(0, 0, 1440, 750);
    this->B = &B;
    this->list = list;

    this->s1 = new book_Seat(this, B);
    this->s->addWidget(s1);

    this->s2 = new book_ConfirmPrice(this, B);
    this->s->addWidget(s2);

    this->s3 = new book_Transfer(this, B);
    this->s->addWidget(s3);

    connect(s1, &book_Seat::b, this, [this] () {
        emit this->back();
    });

    connect(s1, &book_Seat::success, this, [this] () {
        this->s->setCurrentIndex(1);
        s2->adjustState();
    });

    connect(s2, &book_ConfirmPrice::b, this, [this](){
        this->s->setCurrentIndex(0);
    });

    connect(s2, &book_ConfirmPrice::next, this, [this](int sum){
        s->setCurrentIndex(2);
        s1->saveToFile();
        s3->addPrice(sum);
    });

    connect(s3, &book_Transfer::ok, this, [this](){
        if (this->B->upFlight != NULL) {
            this->B->upFlight->setSeat(this->B->p[0].seat.seatNumber, this->B->p[0].seat.seatType, this->B->p[0].seat.price);
            Node<F_ticket>* current = this->list->head;
            while (current != NULL) {
                if (current->data == *this->B->upFlight) {
                    current->data.setSeat(this->B->p[0].seat.seatNumber, this->B->p[0].seat.seatType, this->B->p[0].seat.price);
                }
                current = current->next;
            }

            if (this->B->Baby != NULL) {
                this->B->Baby->setSeat(this->B->p[1].seat.seatNumber, this->B->p[1].seat.seatType, this->B->p[1].seat.price);

                current = this->list->head;
                while (current != NULL) {
                    if (current->data == *this->B->Baby) {
                        current->data.setSeat(this->B->p[1].seat.seatNumber, this->B->p[1].seat.seatType, this->B->p[1].seat.price);
                    }
                    current = current->next;
                }
            }
        }
        if (this->B->Baby == NULL) emit success(false);
        else emit success(true);
    });
}

void book_Upgrade::addFlight(Flight F) {
    s1->addSeats(F.current_flight_code(), F.getDate(), F.getTimeGo());
    s1->isEnough();
}

bool book_Upgrade::isPassenger() {
    if (B->passenger != NULL) return 1;
    return 0;
}
