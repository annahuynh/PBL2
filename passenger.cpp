#include "passenger.h"
#include <QGridLayout>
#include <QPainter>
#include <QPixmap>
#include <QMouseEvent>
#include <QKeyEvent>

Passenger::Passenger() {
    point = -1;
    num_acc ++;
    email = "";
    phone = "";
    name_acc = "";
    pass = "";
}

Passenger::Passenger(const QString& email, const QString& phone, const QString& name_acc, const QString& pass) {
    this->email = email;
    this->phone = phone;
    this->name_acc = name_acc;
    this->pass = pass;
    this->point = 0;
}

Passenger::Passenger(const Passenger& p) {
    this->email = p.email;
    this->phone = p.phone;
    this->name_acc = p.name_acc;
    this->pass = p.pass;
    this->point = p.point;
}

Passenger& Passenger::operator= (const Passenger& p) {
    if (this != &p) {
        this->email = p.email;
        this->phone = p.phone;
        this->name_acc = p.name_acc;
        this->pass = p.pass;
        this->point = p.point;
    }
    return *this;
}

QString Passenger::getName() {
    return name_acc;
}

int Passenger::getPoint() {
    return this->point;
}

QTextStream& operator>> (QTextStream& in, Passenger& P) {
    in >> P.name_acc;
    in >> P.email;
    in >> P.phone;
    in >> P.pass;
    in >> P.point;
    in >> P.num_acc;

    QString space;
    in >> space;
    return in;
}
QTextStream& operator<< (QTextStream& out, Passenger& P) {
    out << P.name_acc << "\n";
    out << P.email << "\n";
    out << P.phone << "\n";
    out << P.pass << "\n";
    out << P.point << "\n";

    out << "------------------------------------------------------------------------" << "\n";
    return out;
}

bool Passenger::operator== (Passenger P) {
    return this->name_acc == P.name_acc;
}

bool Passenger::Equal(const QString& name_acc, const QString& pass) {
    return ((this->name_acc == name_acc) && (this->pass == pass));
}

bool Passenger::isEmpty() {
    return name_acc.isEmpty();
}

void Passenger::adjustPoint(int extra) {
    this->point += extra;
}

Passenger_Widget1::Passenger_Widget1(QWidget* parent) : QWidget{parent} {
    this->P = NULL;

    this->setFocusPolicy(Qt::StrongFocus);
}

void Passenger_Widget1::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.fillRect(rect(), QBrush(QColor(255, 255, 255, 0)));

}

void Passenger_Widget1::addPassenger(Passenger* P) {
    this->P = P;
    this->setFocus();
}


Passenger_Widget2::Passenger_Widget2(QWidget* parent) : QWidget{parent} {
    this->P = NULL;
    this->list = new F_ticket[10];

    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    isPressed = false;
    isPressedScrollBar = false;

    currentIndex = -1;
    firstIndex = 0;
    hoverIndex = -1;
    number = 0;
    numberSearch = 0;
    y_scrollBar = 0;

    QFont font;
    font.setBold(true);

}

void Passenger_Widget2::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 1.png");
    p.drawPixmap(0, 0, image);

    QFont font;
    font.setPointSize(15);
    p.setFont(font);

    firstIndex = y_scrollBar / 2;

    if (firstIndex > number - 5) firstIndex = number - 5;
    if (firstIndex < 0) firstIndex = 0;

    for (int i = firstIndex; i - firstIndex < 5 && i < number; i ++) {
        int x = 15, y = 161 + 112 * (i - firstIndex) + 1;
        QRect rec(x, y, 1091, 111);
        if (i == hoverIndex) {
            if (isPressed) p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(150)));
            else p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(120)));
        }
        else p.fillRect(rec, QBrush(Qt::white));

        p.drawText(25, y + 60, list[i].getIdBooking());
        p.drawText(237, y + 60, list[i].getDepature());
        p.drawText(419, y + 60, list[i].getDestination());
        p.drawText(578, y + 60, list[i].getDepartureDay());
        p.drawText(757, y + 60, list[i].getSeat());
        p.drawText(877, y + 60, list[i].getIdTicket());
    }

    if (number > 5) {
        QRect rec2(1078, 161, 30, 564);
        p.fillRect(rec2, QBrush(QColor(200, 200, 200)));
        if (isPressedScrollBar) p.fillRect(QRect(1083, 162 + y_scrollBar, 20, 554 - (number - 5) * 2), QBrush(QColor(255, 255, 255).darker(150)));
        else p.fillRect(QRect(1083, 162 + y_scrollBar, 20, 554 - (number - 5) * 2), QBrush(Qt::white));
    }
}

void Passenger_Widget2::mousePressEvent(QMouseEvent* e) {
    QRect rec(16, 161, 1088, 564);

    if (rec.contains(e->pos())) {
        if (number > 5 && QRect(1083, 162 + y_scrollBar, 20, 554 - (number - 5) * 2).contains(e->pos())) {
            old_p = e->pos().y() - 166;
            isPressedScrollBar = true;
        }
        else {
            hoverIndex = (e->pos().y() - 161) / 112 + firstIndex;
            if (hoverIndex >= number) hoverIndex = -1;
            isPressed = true;

            update();
        }
    }
}

void Passenger_Widget2::mouseReleaseEvent(QMouseEvent* e) {
    QRect rec(16, 161, 1088, 564);

    if (number && rec.contains(e->pos())) {
        if (!(number > 5 && QRect(1083, 166 + y_scrollBar, 20, 554).contains(e->pos()))) {
            emit detail(list[hoverIndex]);
        }
    }

    isPressed = false;
    isPressedScrollBar = false;

    update();
}

void Passenger_Widget2::mouseMoveEvent(QMouseEvent* e) {
    QRect rec(1083, 166 + y_scrollBar, 20, 554);
    if (isPressedScrollBar && rec.contains(e->pos())) {
        new_p = e->pos().y() - 166;
        y_scrollBar += (new_p - old_p);
        if (!(y_scrollBar > 0)) {
            y_scrollBar = 0;
        }
        if (!(y_scrollBar <= 2 * (number - 5))) {
            y_scrollBar = 2 * (number - 5);
        }
        update();
        old_p = new_p;
        return;
    }
    else if (QRect(16, 161, 1058, 564).contains(e->pos())) {
        hoverIndex = (e->pos().y() - 161) / 112 + firstIndex;
        if (hoverIndex >= number) hoverIndex = -1;

        update();
    }

    isPressedScrollBar = false;

}

void Passenger_Widget2::keyPressEvent(QKeyEvent *e) {

}

void Passenger_Widget2::clear() {
    isPressed = false;
    isPressedScrollBar = false;

    currentIndex = -1;
    firstIndex = 0;
    hoverIndex = -1;
    y_scrollBar = 0;
}

void Passenger_Widget2::addPassenger(Passenger* P) {
    this->P = P;

    this->setFocus();
}

void Passenger_Widget2::addFinalBookCode(MyLinkedList<F_ticket>* L) {
    number = 0;
    if (L->isEmpty()) return;
    F_ticket current;
    do {
        current = L->pop_back();
        if (number != 0 && !(current.getIdBooking() == list[number - 1].getIdBooking())) break;
        list[number++] = current;
    } while (!L->isEmpty() && !(current == F_ticket()));

    if (!(current == F_ticket()) && current.getIdBooking() != list[0].getIdBooking()) L->push_back(current);
    for (int i = number - 1; i >= 0; i--) L->push_back(list[i]);
}


Passenger_Widget3::Passenger_Widget3(QWidget* parrent) : QWidget{parrent} {
    this->P = NULL;

    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    isPhone = true;
    isDay = true;
    isPass = true;
    isSame = true;
    isRepair = false;
    fillAll = true;
    isTruePass = true;

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(103, 293, 350, 35));
    line1->setColor(Qt::white, Qt::white, QColor(32, 160, 214).darker(120));
    line1->hide();

    line2 = new MyLineEdit(this);
    line2->setRect(QRect(103, 356, 200, 35));
    line2->setColor(Qt::white, Qt::white, QColor(32, 160, 214).darker(120));
    line2->hide();

    line3 = new MyLineEdit(this);
    line3->setRect(QRect(103, 522, 200, 35));
    line3->setColor(Qt::white, Qt::white, QColor(32, 160, 214).darker(120));
    line3->hide();

    line4 = new MyLineEdit(this);
    line4->setRect(QRect(500, 522, 200, 35));
    line4->setColor(Qt::white, Qt::white, QColor(32, 160, 214).darker(120));
    line4->hide();

    line5 = new MyLineEdit(this);
    line5->setRect(QRect(103, 426, 200, 35));
    line5->setColor(Qt::white, Qt::white, QColor(32, 160, 214).darker(120));
    line5->hide();

    enter_button = new MyPushButton(this);
    enter_button->setColor(QColor(32, 160, 214), QColor(32, 160, 214), Qt::white);
    enter_button->setGeometry(941, 569, 80, 40);
    enter_button->setText("Edit");

    delete_button = new MyPushButton(this);
    delete_button->setColor(Qt::red, Qt::red, Qt::white);
    delete_button->setGeometry(1000, 40, 80, 40);
    delete_button->setText("Delete");

    cancel_button = new MyPushButton(this);
    cancel_button->setColor(Qt::white, Qt::white,  QColor(32, 160, 214));
    cancel_button->setGeometry(851, 700, 80, 40);
    cancel_button->setText("Cancel");
    cancel_button->hide();

    connect(line1, &MyLineEdit::returnPressed, this, [this]() {
        QString email = "@gmail.com", e = line1->currentText();
        if (email.size() == 0) return;
        if (e.size() != 0) {
            for (int i = 0; i < e.size(); i ++) {
                if (i == e.size() - 1) {
                    e.insert(i + 1, email);
                    break;
                }
                else if (e[i + 1] == '@') {
                    e = e.mid(0, i); //mid ~ substr
                    e.insert(i + 1, email);
                    break;
                }
            }
            line1->setText(e);
            line2->setFocus();
        }
    });

    connect(line1, &MyLineEdit::clickedOut, this, [this]() {
        QString email = "@gmail.com", e = line1->currentText();
        if (email.size() == 0) return;
        for (int i = 0; i < e.size(); i ++) {
            if (i == e.size() - 1) {
                e.insert(i + 1, email);
                break;
            }
            if (e[i + 1] == '@') {
                e.insert(i + 1, email);
                break;
            }
        }
        line1->setText(e);
    });

    connect(line2, &MyLineEdit::returnPressed, this, [this]() {
        QString num = line2->currentText();
        isPhone =  true;
        if (num.size() != 10) isPhone =  false;
        for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
        if (num.size() == 0) isPhone = true;
        update();

        if (!isPhone) line2->setFocus();
        else line5->setFocus();
    });

    connect(line2, &MyLineEdit::clickedOut, this, [this]() {
        QString num = line2->currentText();
        isPhone =  true;
        if (num.size() != 10) isPhone =  false;
        for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
        if (num.size() == 0) isPhone = true;
        update();
    });

    connect(line3, &MyLineEdit::returnPressed, this, [this]() {
        QString pass = line3->currentText();
        bool num = false, text = false, Text = false;
        isPass = true;
        for (int i = 0; i < pass.size(); i++) {
            if (pass[i] >= 'a' && pass[i] <= 'z') text = true;
            if ((pass[i] >= '0' && pass[i] <= '9')) num = true;
            if (pass[i] >= 'A' && pass[i] <= 'Z') Text = true;
        }
        if (!text || !num || !Text) isPass = false;
        if (pass.size() < 6) isPass = false;
        if (pass.size() == 0) isPass = true;
        update();

        if (isPass) line4->setFocus();
        else line3->setFocus();
    });

    connect(line3, &MyLineEdit::clickedOut, this, [this]() {
        QString pass = line3->currentText();
        bool num = false, text = false, Text = false;
        isPass = true;
        for (int i = 0; i < pass.size(); i++) {
            if (pass[i] >= 'a' && pass[i] <= 'z') text = true;
            if ((pass[i] >= '0' && pass[i] <= '9')) num = true;
            if (pass[i] >= 'A' && pass[i] <= 'Z') Text = true;
        }
        if (!text || !num || !Text) isPass = false;
        if (pass.size() < 6) isPass = false;
        if (pass.size() == 0) isPass = true;
        update();
    });

    connect(line4, &MyLineEdit::returnPressed, this, [this](){
        if (line3->currentText() != line4->currentText()) {
            isSame = false;
            line4->setFocus();
        }
        else {
            isSame = true;
            line5->setFocus();
        }
        update();
    });

    connect(line4, &MyLineEdit::clickedOut, this, [this](){
        if (line3->currentText() != line4->currentText()) {
            isSame = false;
        }
        else {
            isSame = true;
        }
        update();
    });

    connect(line5, &MyLineEdit::returnPressed, this, [this](){
        if (line5->currentText() != P->pass) {
            isTruePass = false;
            line5->setFocus();
        }
        else {
            isTruePass = true;
            line3->setFocus();
        }

        QString pass = line5->currentText();
        if (pass.size() > 21) {
            pass = pass.mid(21, pass.size() - 21);
            line5->setText(pass);
        }

        update();

    });

    connect(line5, &MyLineEdit::clickedOut, this, [this](){
        if (line5->currentText() != P->pass) {
            isTruePass = false;
        }
        else isTruePass = true;

        QString pass = line5->currentText();
        if (pass.size() > 21) {
            pass = pass.mid(21, pass.size() - 21);
            line5->setText(pass);
        }

        update();
    });

    connect(enter_button, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (!isRepair) {
            isRepair = true;
            enter_button->setText("Save");
            enter_button->setGeometry(941, 700, 80, 40);

            update();

            line1->show();
            line2->show();
            line3->show();
            line4->show();
            line5->show();
            cancel_button->show();

        }
        else {
            QString num = line2->currentText();
            isPhone =  true;
            if (num.size() != 10) isPhone =  false;
            for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
            if (num.size() == 0) isPhone = true;

            QString pass = line3->currentText();
            bool number = false, text = false, Text = false;
            isPass = true;
            for (int i = 0; i < pass.size(); i++) {
                if (pass[i] >= 'a' && pass[i] <= 'z') text = true;
                if ((pass[i] >= '0' && pass[i] <= '9')) number = true;
                if (pass[i] >= 'A' && pass[i] <= 'Z') Text = true;
            }
            if (!text || !number || !Text) isPass = false;
            if (pass.size() < 6) isPass = false;
            if (pass.size() == 0) isPass = true;

            if (line3->currentText() != line4->currentText()) isSame = false;
            else isSame = true;

            if (line5->currentText() != P->pass) {
                isTruePass = false;
            }
            else isTruePass = true;

            if (line1->currentText().size() * line2->currentText().size() * line3->currentText().size() * line5->currentText().size()) {
                fillAll = true;
            }
            else fillAll = false;

            if (isPhone && isPass && isSame && fillAll && isTruePass) {
                P->email = line1->currentText();
                P->phone = line2->currentText();
                P->pass = line3->currentText();
                this->clear();

                isRepair = false;

            }

            update();
        }
    });

    connect(cancel_button, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        isRepair = false;
        this->clear();
        update();
    });

    connect(delete_button, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        this->clear();
        update();
        emit del();
    });
}

void Passenger_Widget3::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QFont font;
    QPen pen;

    QPixmap image;

    if (isRepair) {
        image.load(":/images/Frame 2.png");
        p.drawPixmap(0, 0, image);

        pen.setColor(QColor(32, 160, 214).darker(120));
        p.setPen(pen);

        font.setItalic(true);
        font.setPointSize(15);
        p.setFont(font);

        p.drawText(103, 237, P->name_acc);
    }
    else {
        image.load(":/images/Frame 2(main).png");
        p.drawPixmap(0, 0, image);

        pen.setColor(QColor(32, 160, 214).darker(120));
        p.setPen(pen);

        font.setItalic(true);
        font.setPointSize(20);
        p.setFont(font);

        p.drawText(154, 253, P->name_acc);
        p.drawText(122, 426, P->email);
        p.drawText(122, 497, P->phone);
        p.drawText(622, 497, QString::number(P->point));
    }

    font.setPointSize(10);
    p.setFont(font);

    QPen pen2(Qt::red);
    p.setPen(pen2);

    if (!isPhone) {
        p.drawText(329, 376, "*This phone number is invalid!");
    }

    if (!isPass) {
        p.drawText(109, 572, "*This password is invalid!");
    }

    if (!isSame) {
        p.drawText(500, 572, "*The confirm password must be the same as the new password!");
    }

    if (!fillAll) {
        p.drawText(857, 110, "*All of informations must be filled!");
    }

    if (!isTruePass) {
        p.drawText(109, 476, "*Error password!");
    }
}

void Passenger_Widget3::addPassenger(Passenger* P) {
    this->P = P;

}

void Passenger_Widget3::clear() {
    line1->clear();
    line2->clear();
    line3->clear();
    line4->clear();
    line5->clear();

    isPhone = true;
    isDay = true;
    isPass = true;
    isSame = true;
    isRepair = false;
    fillAll = true;
    isTruePass = true;

    line1->hide();
    line2->hide();
    line3->hide();
    line4->hide();
    line5->hide();
    cancel_button->hide();

    enter_button->setText("EDIT");
    enter_button->setGeometry(941, 569, 80, 40);

    update();

}


Passenger_Widget4::Passenger_Widget4(QWidget* parent, MyLinkedList<F_ticket>* L) : QWidget{parent} {
    this->P = NULL;

    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    delFlight = new F_ticket;
    delChildren = new F_ticket;

    isPressed = false;
    isPressedScrollBar = false;
    isSearch = false;

    firstIndex = 0;
    hoverIndex = -1;
    numberSearch = 0;
    y_scrollBar = 0;

    QFont font;
    font.setBold(true);

    button1 = new MyPushButton(this);
    button1->setGeometry(877, 179, 120, 30);
    button1->setColor(Qt::blue, Qt::blue, Qt::white);
    button1->setText("Request Upgrate");
    button1->setFont(font);

    button2 = new MyPushButton(this);
    button2->setGeometry(877, 226, 120, 30);
    button2->setColor(Qt::red, Qt::white, Qt::red);
    button2->setText("Cancel Ticket");
    button2->setFont(font);

    button3 = new MyPushButton(this);
    button3->setGeometry(877, 290, 120, 30);
    button3->setColor(Qt::blue, Qt::blue, Qt::white);
    button3->setText("Request Upgrate");
    button3->setFont(font);

    button4 = new MyPushButton(this);
    button4->setGeometry(877, 337, 120, 30);
    button4->setColor(Qt::red, Qt::white, Qt::red);
    button4->setText("Cancel Ticket");
    button4->setFont(font);

    button5 = new MyPushButton(this);
    button5->setGeometry(877, 402, 120, 30);
    button5->setColor(Qt::blue, Qt::blue, Qt::white);
    button5->setText("Request Upgrate");
    button5->setFont(font);

    button6 = new MyPushButton(this);
    button6->setGeometry(877, 449, 120, 30);
    button6->setColor(Qt::red, Qt::white, Qt::red);
    button6->setText("Cancel Ticket");
    button6->setFont(font);

    button7 = new MyPushButton(this);
    button7->setGeometry(877, 514, 120, 30);
    button7->setColor(Qt::blue, Qt::blue, Qt::white);
    button7->setText("Request Upgrate");
    button7->setFont(font);

    button8 = new MyPushButton(this);
    button8->setGeometry(877, 561, 120, 30);
    button8->setColor(Qt::red, Qt::white, Qt::red);
    button8->setText("Cancel Ticket");
    button8->setFont(font);

    button9 = new MyPushButton(this);
    button9->setGeometry(877, 626, 120, 30);
    button9->setColor(Qt::blue, Qt::blue, Qt::white);
    button9->setText("Request Upgrate");
    button9->setFont(font);

    button10 = new MyPushButton(this);
    button10->setGeometry(877, 673, 120, 30);
    button10->setColor(Qt::red, Qt::white, Qt::red);
    button10->setText("Cancel Ticket");
    button10->setFont(font);

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(892, 40, 200, 30));
    line1->setColor(Qt::white, Qt::white, Qt::blue);

    connect(line1, &MyLineEdit::returnPressed, this, [this](){
        if (list.size() == 0 && line1->currentText().size() == 0) return;
        this->clear();
        isSearch = true;
        numberSearch = 0;
        Node<F_ticket>* current;
        for (int i = 0; i < list.size(); i ++) {
            if (line1->currentText() == current->data.getIdBooking()) {
                searchList[numberSearch++] = current->data;
            }
            current = current->next;
        }

        setButton();
        update();
    });

    connect(line1, &MyLineEdit::textChanged, this, [this](const QString& text){
        if (text.size() == 0) {
            isSearch = false;
            this->clear();
        }

        setButton();
        update();
    });

    connect(button1, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (isSearch) {

            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

            }
            else {
                emit upgrade(&this->searchList[hoverIndex]);
            }
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;


            if (current->next != NULL && current->next->data.getTypePerson() == "Baby") {
                emit doubleUpgrade(&(current->data), &(current->next->data));
                current = current->next;

            }
            else emit upgrade(&(current->data));
        }

        this->setButton();
    });

    connect(button2, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (isSearch) {
            *delFlight = searchList[hoverIndex];
            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                *delChildren = this->searchList[hoverIndex + 1];
            }
            else *delChildren = F_ticket();

            emit del();
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;

            *delFlight = current->data;
            if (current->next != NULL && current->next->data.getTypePerson() == "Baby")  {
                *delChildren = current->next->data;
            }
            else *delChildren = F_ticket();

            emit del();
        }

        update();
        this->setButton();
    });

    connect(button3, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (isSearch) {

            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

            }
            else {
                emit upgrade(&this->searchList[hoverIndex]);
            }
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;


            if (current->next != NULL && current->next->data.getTypePerson() == "Baby") {
                emit doubleUpgrade(&(current->data), &(current->next->data));
                current = current->next;

            }
            else emit upgrade(&(current->data));
        }

        this->setButton();
    });

    connect(button4, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        if (isSearch) {
            *delFlight = searchList[hoverIndex];
            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                *delChildren = this->searchList[hoverIndex + 1];
            }
            else *delChildren = F_ticket();

            emit del();
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;

            *delFlight = current->data;
            if (current->next != NULL && current->next->data.getTypePerson() == "Baby")  {
                *delChildren = current->next->data;
            }
            else *delChildren = F_ticket();

            emit del();
        }

        update();
        this->setButton();
    });

    connect(button5, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (isSearch) {

            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

            }
            else {
                emit upgrade(&this->searchList[hoverIndex]);
            }
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;


            if (current->next != NULL && current->next->data.getTypePerson() == "Baby") {
                emit doubleUpgrade(&(current->data), &(current->next->data));
                current = current->next;

            }
            else emit upgrade(&(current->data));
        }

        this->setButton();
    });

    connect(button6, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        if (isSearch) {
            *delFlight = searchList[hoverIndex];
            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                *delChildren = this->searchList[hoverIndex + 1];
            }
            else *delChildren = F_ticket();

            emit del();
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;

            *delFlight = current->data;
            if (current->next != NULL && current->next->data.getTypePerson() == "Baby")  {
                *delChildren = current->next->data;
            }
            else *delChildren = F_ticket();

            emit del();
        }

        update();
        this->setButton();
    });

    connect(button7, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (isSearch) {

            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

            }
            else {
                emit upgrade(&this->searchList[hoverIndex]);
            }
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;


            if (current->next != NULL && current->next->data.getTypePerson() == "Baby") {
                emit doubleUpgrade(&(current->data), &(current->next->data));
                current = current->next;

            }
            else emit upgrade(&(current->data));
        }

        this->setButton();
    });

    connect(button8, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        if (isSearch) {
            *delFlight = searchList[hoverIndex];
            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                *delChildren = this->searchList[hoverIndex + 1];
            }
            else *delChildren = F_ticket();

            emit del();
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;

            *delFlight = current->data;
            if (current->next != NULL && current->next->data.getTypePerson() == "Baby")  {
                *delChildren = current->next->data;
            }
            else *delChildren = F_ticket();

            emit del();
        }

        update();
        this->setButton();
    });

    connect(button9, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (isSearch) {

            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

            }
            else {
                emit upgrade(&this->searchList[hoverIndex]);
            }
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;


            if (current->next != NULL && current->next->data.getTypePerson() == "Baby") {
                emit doubleUpgrade(&(current->data), &(current->next->data));
                current = current->next;

            }
            else emit upgrade(&(current->data));
        }

        this->setButton();
    });

    connect(button10, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        if (isSearch) {
            *delFlight = searchList[hoverIndex];
            if (hoverIndex <= numberSearch - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
                *delChildren = this->searchList[hoverIndex + 1];
            }
            else *delChildren = F_ticket();

            emit del();
        }
        else {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;

            *delFlight = current->data;
            if (current->next != NULL && current->next->data.getTypePerson() == "Baby")  {
                *delChildren = current->next->data;
            }
            else *delChildren = F_ticket();

            emit del();
        }

        update();
        this->setButton();
    });
}

void Passenger_Widget4::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 4.png");
    p.drawPixmap(0, 0, image);

    QFont font;
    font.setPointSize(15);
    p.setFont(font);

    firstIndex = y_scrollBar / 2;

    if (isSearch) {
        if (firstIndex > numberSearch - 5) firstIndex = numberSearch - 5;
        if (firstIndex < 0) firstIndex = 0;

        for (int i = firstIndex; i - firstIndex < 5 && i < numberSearch; i ++) {
            int x = 15, y = 161 + 112 * (i - firstIndex) + 1;
            QRect rec(x, y, 1091, 111);
            if (hoverIndex < 0 || i == hoverIndex) {
                if (isPressed) p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(150)));
                else p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(120)));
            }
            else p.fillRect(rec, QBrush(Qt::white));

            p.drawText(25, y + 60, searchList[i].getIdBooking());
            p.drawText(237, y + 60, searchList[i].getDepature());
            p.drawText(419, y + 60, searchList[i].getDestination());
            p.drawText(578, y + 60, searchList[i].getDepartureDay());
            p.drawText(742, y + 60, searchList[i].getSeat());

        }

        if (numberSearch > 5) {
            QRect rec2(1078, 161, 30, 564);
            p.fillRect(rec2, QBrush(QColor(200, 200, 200)));
            if (isPressedScrollBar) p.fillRect(QRect(1083, 162 + y_scrollBar, 20, 554 - (numberSearch - 5) * 2), QBrush(QColor(255, 255, 255).darker(150)));
            else p.fillRect(QRect(1083, 162 + y_scrollBar, 20, 554 - (numberSearch - 5) * 2), QBrush(Qt::white));
        }
    }
    else {
        if (firstIndex > list.size() - 5) firstIndex = list.size() - 5;
        if (firstIndex < 0) firstIndex = 0;

        Node<F_ticket>* current = list.head;
        for (int i = 0; i < firstIndex; i++)  current = current->next;

        for (int i = firstIndex; i - firstIndex < 5 && i < list.size(); i ++) {
            int x = 15, y = 161 + 112 * (i - firstIndex) + 1;
            QRect rec(x, y, 1091, 111);
            if (i == hoverIndex) {
                if (isPressed) p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(150)));
                else p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(120)));
            }
            else p.fillRect(rec, QBrush(Qt::white));

            p.drawText(25, y + 60, current->data.getIdBooking());
            p.drawText(237, y + 60, current->data.getDepature());
            p.drawText(419, y + 60, current->data.getDestination());
            p.drawText(578, y + 60, current->data.getDepartureDay());
            p.drawText(757, y + 60, current->data.getSeat());

            current = current->next;
        }

        if (list.size() > 5) {
            QRect rec2(1078, 161, 30, 564);
            p.fillRect(rec2, QBrush(QColor(200, 200, 200)));
            if (isPressedScrollBar) p.fillRect(QRect(1083, 162 + y_scrollBar, 20, 554 - (list.size() - 5) * 2), QBrush(QColor(255, 255, 255).darker(150)));
            else p.fillRect(QRect(1083, 166 + y_scrollBar, 20, 554 - (list.size() - 5) * 2), QBrush(Qt::white));
        }
    }
}

void Passenger_Widget4::mousePressEvent(QMouseEvent* e) {
    QRect rec(16, 161, 1088, 564);

    if (isSearch) {
        if (rec.contains(e->pos())) {
            if (numberSearch > 5 && QRect(1083, 166 + y_scrollBar, 20, 554 - (numberSearch - 5) * 2).contains(e->pos())) {
                old_p = e->pos().y() - 166;
                isPressedScrollBar = true;
            }
            else {
                hoverIndex = (e->pos().y() - 161) / 112 + firstIndex;
                if (hoverIndex >= numberSearch) hoverIndex = -1;
                isPressed = true;

                update();
            }
        }
    }
    else {
        if (rec.contains(e->pos())) {
            if (list.size() > 5 && QRect(1083, 162 + y_scrollBar, 20, 554 - (list.size() - 5) * 2).contains(e->pos())) {
                old_p = e->pos().y() - 166;
                isPressedScrollBar = true;
            }
            else {
                hoverIndex = (e->pos().y() - 161) / 112 + firstIndex;
                if (hoverIndex >= list.size()) hoverIndex = -1;
                isPressed = true;

                update();
            }
        }
    }
}

void Passenger_Widget4::mouseReleaseEvent(QMouseEvent* e) {
    QRect rec(16, 161, 1088, 564);

    if (isSearch) {
        if (isPressed && QRect(15, 161 + 112 * (hoverIndex - firstIndex) + 1, 1091, 111).contains((e->pos()))) emit detail(searchList[hoverIndex]);
    }
    else {
        if (isPressed && QRect(15, 161 + 112 * (hoverIndex - firstIndex) + 1, 1091, 111).contains((e->pos()))) {
            Node<F_ticket>* current = list.head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;
            emit detail(current->data);
        }
    }

    isPressed = false;
    isPressedScrollBar = false;

    update();
}

void Passenger_Widget4::mouseMoveEvent(QMouseEvent* e) {
    QRect rec(1083, 166 + y_scrollBar, 20, 554);
    if (isSearch) {
        if (isPressedScrollBar && rec.contains(e->pos())) {
            new_p = e->pos().y() - 166;
            y_scrollBar += (new_p - old_p);
            if (!(y_scrollBar > 0)) {
                y_scrollBar = 0;
            }
            if (!(y_scrollBar <= 2 * (numberSearch - 5))) {
                y_scrollBar = 2 * (numberSearch - 5);
            }
            update();
            setButton();
            old_p = new_p;
            return;
        }
        else if (QRect(16, 161, 1058, 564).contains(e->pos())) {
            hoverIndex = (e->pos().y() - 161) / 112 + firstIndex;
            if (hoverIndex >= numberSearch) hoverIndex = -1;

            update();
        }
    }
    else {
        if (isPressedScrollBar && rec.contains(e->pos())) {
            new_p = e->pos().y() - 166;
            y_scrollBar += (new_p - old_p);
            if (!(y_scrollBar > 0)) {
                y_scrollBar = 0;
            }
            if (!(y_scrollBar <= 2 * (list.size() - 5))) {
                y_scrollBar = 2 * (list.size() - 5);
            }
            update();
            setButton();
            old_p = new_p;
            return;
        }
        else if (QRect(16, 161, 1058, 564).contains(e->pos())) {
            hoverIndex = (e->pos().y() - 161) / 112 + firstIndex;
            if (hoverIndex >= list.size()) hoverIndex = -1;

            update();
        }
    }

    isPressedScrollBar = false;

}

void Passenger_Widget4::keyPressEvent(QKeyEvent *e) {

}

void Passenger_Widget4::setButton() {
    if (firstIndex > list.size() - 5) firstIndex = list.size() - 5;
    if (firstIndex < 0) firstIndex = 0;

    if (isSearch) {
        if (firstIndex < 0) firstIndex = 0;
        if (firstIndex >= numberSearch) firstIndex = numberSearch - 1;

        button1->hide(); button2->hide();
        button3->hide(); button4->hide();
        button5->hide(); button6->hide();
        button7->hide(); button8->hide();
        button9->hide(); button10->hide();

        if (list.size() > 0) {
            if (searchList[firstIndex + 0].getTypePerson() == "Baby") {
                button1->hide();
                button2->hide();
            }
            else if (searchList[firstIndex + 0].getType() == "Economy") {
                button1->show();
                button2->show();
            }
            else if (searchList[firstIndex + 0].getType() == "Bussiness") {
                button1->hide();
                button2->show();
            }
            else {
                button1->hide();
                button2->hide();
            }
        }
        if (list.size() > 1) {
            if (searchList[firstIndex + 1].getTypePerson() == "Baby") {
                button3->hide();
                button4->hide();
            }
            else if (searchList[firstIndex + 1].getType() == "Economy") {
                button3->show();
                button4->show();
            }
            else if (searchList[firstIndex + 1].getType() == "Bussiness") {
                button3->hide();
                button4->show();
            }
            else {
                button3->hide();
                button4->hide();
            }
        }
        if (list.size() > 2) {
            if (searchList[firstIndex + 2].getTypePerson() == "Baby") {
                button5->hide();
                button6->hide();
            }
            else if (searchList[firstIndex + 2].getType() == "Economy") {
                button5->show();
                button6->show();
            }
            else if (searchList[firstIndex + 2].getType() == "Bussiness") {
                button5->hide();
                button6->show();
            }
            else {
                button5->hide();
                button6->hide();
            }
        }
        if (list.size() > 3) {
            if (searchList[firstIndex + 3].getTypePerson() == "Baby") {
                button7->hide();
                button8->hide();
            }
            else if (searchList[firstIndex + 3].getType() == "Economy") {
                button7->show();
                button8->show();
            }
            else if (searchList[firstIndex + 3].getType() == "Bussiness") {
                button7->hide();
                button8->show();
            }
            else {
                button7->hide();
                button8->hide();
            }
        }
        if (list.size() > 4) {
            if (searchList[firstIndex + 4].getTypePerson() == "Baby") {
                button9->hide();
                button10->hide();
            }
            else if (searchList[firstIndex + 4].getType() == "Economy") {
                button9->show();
                button10->show();
            }
            else if (searchList[firstIndex + 4].getType() == "Bussiness") {
                button9->hide();
                button10->show();
            }
            else {
                button9->hide();
                button10->hide();
            }
        }

    }
    else {
        button1->hide(); button2->hide();
        button3->hide(); button4->hide();
        button5->hide(); button6->hide();
        button7->hide(); button8->hide();
        button9->hide(); button10->hide();

        Node<F_ticket>* current = list.head;
        for (int i = 0; i < firstIndex; i++) current = current->next;

        if (list.size() > 0) {
            if (current->data.getTypePerson() == "Baby") {
                button1->hide();
                button2->hide();
            }
            else if (current->data.getType() == "Economy") {
                button1->show();
                button2->show();
            }
            else if (current->data.getType() == "Bussiness") {
                button1->hide();
                button2->show();
            }
            else {
                button1->hide();
                button2->hide();
            }
            current = current->next;
        }
        if (list.size() > 1) {
            if (current->data.getTypePerson() == "Baby") {
                button3->hide();
                button4->hide();
            }
            else if (current->data.getType() == "Economy") {
                button3->show();
                button4->show();
            }
            else if (current->data.getType() == "Bussiness") {
                button3->hide();
                button4->show();
            }
            else {
                button3->hide();
                button4->hide();
            }
            current = current->next;
        }
        if (list.size() > 2) {
            if (current->data.getTypePerson() == "Baby") {
                button5->hide();
                button6->hide();
            }
            else if (current->data.getType() == "Economy") {
                button5->show();
                button6->show();
            }
            else if (current->data.getType() == "Bussiness") {
                button5->hide();
                button6->show();
            }
            else {
                button5->hide();
                button6->hide();
            }
            current = current->next;
        }
        if (list.size() > 3) {
            if (current->data.getTypePerson() == "Baby") {
                button7->hide();
                button8->hide();
            }
            else if (current->data.getType() == "Economy") {
                button7->show();
                button8->show();
            }
            else if (current->data.getType() == "Bussiness") {
                button7->hide();
                button8->show();
            }
            else {
                button7->hide();
                button8->hide();
            }
            current = current->next;
        }
        if (list.size() > 4) {
            if (current->data.getTypePerson() == "Baby") {
                button9->hide();
                button10->hide();
            }
            else if (current->data.getType() == "Economy") {
                button9->show();
                button10->show();
            }
            else if (current->data.getType() == "Bussiness") {
                button9->hide();
                button10->show();
            }
            else {
                button9->hide();
                button10->hide();
            }
            current = current->next;
        }

    }
}

void Passenger_Widget4::clear() {
    isPressed = false;
    isPressedScrollBar = false;
    isSearch = false;

    firstIndex = 0;
    hoverIndex = -1;
    y_scrollBar = 0;
}

void Passenger_Widget4::addPassenger(Passenger* P) {
    this->P = P;

    setButton();
}

void Passenger_Widget4::addFlight(MyLinkedList<F_ticket>* L) {
    list = *L;
}

void Passenger_Widget4::deleteFlight() {
    list.myDelete(*delFlight);
    if (!(*delChildren == F_ticket())) list.myDelete(*delChildren);
}

F_ticket Passenger_Widget4::getDeleteFlight() {
    return *delFlight;
}

F_ticket Passenger_Widget4::getDeleteFlightChildren() {
    return *delChildren;
}


Passenger_menu::Passenger_menu(QWidget* parrent) : QWidget{parrent} {

    this->setFocusPolicy(Qt::StrongFocus);

    QFont font;
    font.setPointSize(10);

    button1 = new MyPushButton(this);
    button1->setGeometry(0, 110, 320, 105); //45
    button1->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button1->setFont(font);
    button1->setText("Account");

    button2 = new MyPushButton(this);
    button2->setGeometry(0, 214, 320, 105); //45
    button2->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button2->setFont(font);
    button2->setText("Last Ticket");

    button3 = new MyPushButton(this);
    button3->setGeometry(0, 318, 320, 105); //45
    button3->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button3->setFont(font);
    button3->setText("Manage Ticket");

    button4 = new MyPushButton(this);
    button4->setGeometry(0, 422, 320, 105); //45
    button4->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button4->setFont(font);
    button4->setText("Book Ticket");

    button5 = new MyPushButton(this);
    button5->setGeometry(0, 635, 320, 105); //45
    button5->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button5->setFont(font);
    button5->setText("Sign out");

    connect(button4, &MyPushButton::clicked, this, [this](){
        emit book();
    });

    connect(button2, &MyPushButton::clicked, this, [this](){
        emit lastTicket();
        this->setFocus();
    });

    connect(button5, &MyPushButton::clicked, this, [this](){
        emit out();
        this->setFocus();
    });

    connect(button1, &MyPushButton::clicked, this, [this](){
        emit infor();
        this->setFocus();
    });

    connect(button3, &MyPushButton::clicked, this, [this](){
        emit flight();
        this->setFocus();
    });

}

void Passenger_menu::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 3.png");
    p.drawPixmap(0, 0, 1440, 750, image);

    if (button1->getHasFocus()) p.fillRect(0, 110, 320, 105, QBrush(QColor(42, 59, 143, 50).darker(200)));
    else if (button2->getHasFocus()) p.fillRect(0, 214, 320, 105, QBrush(QColor(42, 59, 143, 50).darker(200)));
    else if (button3->getHasFocus()) p.fillRect(0, 318, 320, 105, QBrush(QColor(42, 59, 143, 50).darker(200)));
    else if (button4->getHasFocus()) p.fillRect(0, 422, 320, 105, QBrush(QColor(42, 59, 143, 50).darker(200)));

}

Passenger_mess::Passenger_mess(QWidget* parrent) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);

    button = new MyPushButton(this);
    button->setColor(Qt::red, Qt::red, Qt::white);
    button->setGeometry(880, 474, 80, 40);
    button->setText("OK");

    this->hide();

    connect(button, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        this->hide();
        emit ok();
    });
}

void Passenger_mess::paintEvent(QPaintEvent* ) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), QBrush(QColor(255, 255, 255, 50)));

    QPixmap image(":/images/Frame 35.png");
    p.drawPixmap(440, 216, image);
}

void Passenger_mess::shw() {
    this->show();
    this->raise();
}

Passenger_mainWidget::Passenger_mainWidget(QWidget* parent, MyLinkedList<F_ticket>* list) : QWidget{parent} {
    this->P = NULL;

    this->setFixedSize(1440, 750);
    this->setFocusPolicy(Qt::StrongFocus);

    this->s = new QStackedWidget(this);
    s->setGeometry(320, 0, 1120, 750);

    s1 = new Passenger_Widget1(this);
    s->addWidget(s1);

    s2 = new Passenger_Widget2(this);
    s->addWidget(s2);

    s3 = new Passenger_Widget3(this);
    s->addWidget(s3);

    s4 = new Passenger_Widget4(this, list);
    s->addWidget(s4);

    s5 = new ticketWidget(this);
    s->addWidget(s5);

    choice1 = new Choice(this);
    choice1->setGeometry(0, 0, 1440, 750);
    choice1->setText("Are you sure to delete your account?");

    choice2 = new Choice(this);
    choice2->setGeometry(0, 0, 1440, 750);
    choice2->setText("Are you sure to cancel your ticket?");

    mess = new Passenger_mess(this);

    bar = new Passenger_menu(this);
    bar->setGeometry(0, 0, 1440, 750);

    s->raise();

    connect(bar, &Passenger_menu::out, this, [this](){
        s->setCurrentIndex(0);
        emit out();
    });

    connect(bar, &Passenger_menu::infor, this, [this](){
        s->setCurrentIndex(2);
    });

    connect(bar, &Passenger_menu::flight, this, [this](){
        s->setCurrentIndex(3);
        s4->setButton();
    });

    connect(bar, &Passenger_menu::lastTicket, this, [this](){
        s->setCurrentIndex(1);
    });

    connect(bar, &Passenger_menu::book, this, [this](){
        s->setCurrentIndex(0);
        emit book(this->P);
    });

    connect(s2, &Passenger_Widget2::detail, this, [this](F_ticket& f){
        s->setCurrentIndex(4);
        s5->addFlight(f);
    });

    connect(s3, SIGNAL(del()), choice1, SLOT(chosen()));

    connect(s4, &Passenger_Widget4::detail, this, [this](F_ticket& F){
        s->setCurrentIndex(4);
        s5->addFlight(F);
    });

    connect(s4, &Passenger_Widget4::upgrade, this, [this](F_ticket* F){
        emit upgrade(F);
    });

    connect(s4, &Passenger_Widget4::doubleUpgrade, this, [this](F_ticket* F1, F_ticket* F2){
        emit doubleUpgrade(F1, F2);
    });

    connect(s4, SIGNAL(del()), choice2, SLOT(chosen()));

    connect(choice1, &Choice::yes, this, [this](){
        s->setCurrentIndex(0);
        emit del();
    });

    connect(choice2, SIGNAL(yes()), mess, SLOT(shw()));

    connect(mess, &Passenger_mess::ok, this, [this, list](){
        s4->deleteFlight();
        F_ticket dF = s4->getDeleteFlight(), dc = s4->getDeleteFlightChildren();
        list->myDelete(dF);
        if (!(dc == F_ticket())) list->myDelete(dc);

        emit deleteTicket(dF);

        this->up();
    });
}

void Passenger_mainWidget::addPassenger(Passenger* P, MyLinkedList<F_ticket>* L) {
    this->P = P;
    s1->addPassenger(P);
    s2->addPassenger(P);
    s3->addPassenger(P);
    s4->addPassenger(P);

    MyLinkedList<F_ticket> list;

    Node<F_ticket>* current = L->head;
    while (current != NULL) {
        if (current->data.getNameAcc() == P->name_acc) {
            list.push_back(current->data);
        }
        current = current->next;
    }

    this->P->num_acc = list.size();

    s2->addFinalBookCode(&list);
    s4->addFlight(&list);
}

Passenger* Passenger_mainWidget::getPassenger() {
    return this->P;
}

void Passenger_mainWidget::up() {
    s1->update();
    s2->update();
    s3->update();
    s4->update();
    s4->setButton();
}
