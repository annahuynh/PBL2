#include "start.h"
#include <QMouseEvent>
#include <QPainter>
#include <QDebug>
#include <QGridLayout>
#include <QPixmap>

Start::Start(QWidget* parent , MyLinkedList<Passenger> &list)
    : QWidget{parent}
{
    this->list = &list;
    this->setFocusPolicy(Qt::StrongFocus);

    QFont font;
    font.setBold(true);

    search = new MyLineEdit(this);
    search->setRect(QRect(940, 50, 200, 35));
    search->setColor(QColor(32, 160, 214), Qt::white, QColor(32, 160, 214).darker(150));

    button1 = new MyPushButton(this);
    button1->setGeometry(1300, 50, 80, 40);
    button1->setText("Sign up");
    button1->setColor(Qt::white, Qt::white, QColor(32, 160, 214));
    button1->setFont(font);
    connect(button1, SIGNAL(clicked()), this, SLOT(sign_up()));

    button2 = new MyPushButton(this);
    button2->setGeometry(1200, 50, 80, 40);
    button2->setText("Sign in");
    button2->setColor(Qt::white, Qt::white, QColor(32, 160, 214));
    button2->setFont(font);
    connect(button2, SIGNAL(clicked()), this, SLOT(sign_in()));

    book_button = new MyPushButton(this);
    book_button->setColor(Qt::white, Qt::white,QColor(200, 200, 200));
    book_button->setFont(font);
    book_button->setText("START NEW FLIGHTS");
    book_button->setGeometry(QRect(400, 200, 660, 80));
    book_button->setOnlyText(true);

    connect(search, &MyLineEdit::returnPressed, this, [this](){
        emit find(search->currentText());
        search->clear();
    });

    connect(book_button, &MyPushButton::clicked, this, [this](){
        emit book();
        this->setFocus();
    });

    connect(button1, &MyPushButton::clicked, this, [this](){
        this->setFocus();
    });

    connect(button2, &MyPushButton::clicked, this, [this](){
        this->setFocus();
    });

    this->setFocus();
}

void Start::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image1(":/images/Framfly.png");
    p.drawPixmap(0, 0, 1440, 750, image1);


    QFont font;

}

void Start::sign_in() {
    emit in();
}

void Start::sign_up() {
    emit up();
}

void Start::clear() {}


signIn::signIn(QWidget* parent , MyLinkedList<Passenger> &list, MyLinkedList<Admin>* list2)
    : QWidget{parent}
{
    this->list = &list;
    this->list2 = list2;

    this->setFocusPolicy(Qt::StrongFocus);
    isError = true;

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(610, 328, 180, 40));
    line1->setColor(Qt::white, Qt::white, QColor(11, 66, 117));

    line2 = new MyLineEdit(this);
    line2->setRect(QRect(610, 415, 180, 40));
    line2->setColor(Qt::white, Qt::white, QColor(11, 66, 117));
    line2->setPassWord(true);

    button = new MyPushButton(this);
    button->setGeometry(QRect(780, 533, 80, 30));
    button->setText("ENTER");
    button->setColor(QColor(0, 90, 156), QColor(0, 90, 156), Qt::white);
    QFont font;
    font.setBold(true);
    button->setFont(font);

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 60, 40);
    re->setImage(":/images/return3.png");
    re->setColor(QColor(250, 250, 250, 0), QColor(250, 250, 250, 0), QColor(250, 250, 250, 0));

    this->setFocus();

    connect(line1, &MyLineEdit::returnPressed, this, [this]() {
        line2->setFocus();
    });

    connect(line2, &MyLineEdit::returnPressed, this, [this]() {
        struct Node<Passenger> *current = this->list->head;
        while (current != NULL) {
            if (current->data.Equal(line1->currentText(), line2->currentText())) {
                isError = false;
                break;
            }
            current = current->next;
        }
        if (!isError) {
            isError = true;
            emit success(current->data);
        }

        if (this->list2 != NULL) {
            Node<Admin> *current2 = this->list2->head;
            while (current2 != NULL) {
                if (current2->data.isEqual(line1->currentText(), line2->currentText())) {
                    isError = false;
                    break;
                }
                current2 = current2->next;
            }
            if (!isError) {
                isError = true;
                emit success2(current2->data);
            }
        }

        update();
        this->setFocus();
    });

    connect(button, &MyPushButton::clicked, this, [this](){
        Node<Passenger> *current = this->list->head;
        while (current != NULL) {
            qDebug() << line2->currentText();
            if (current->data.Equal(line1->currentText(), line2->currentText())) {
                isError = false;
                break;
            }
            current = current->next;
        }
        if (!isError) {
            isError = true;
            emit success(current->data);
        }

        if (this->list2 != NULL) {
            Node<Admin> *current2 = this->list2->head;
            while (current2 != NULL) {
                qDebug() << line2->currentText();
                if (current2->data.isEqual(line1->currentText(), line2->currentText())) {
                    isError = false;
                    break;
                }
                current2 = current2->next;
            }
            if (!isError) {
                isError = true;
                emit success2(current2->data);
            }
        }

        update();
        this->setFocus();
    });

    connect(re, &MyPushButton::clicked, this, [this](){
        this->clear();
        this->setFocus();

        emit back();
    });
}

void signIn::paintEvent(QPaintEvent* e) {
    QPixmap image1(":/images/Frame 24.png");

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.drawPixmap(0,0,1440,750,image1);
    QBrush brush(QColor(11, 66, 117));
    QRect rec(0, 0, 1000, 600);
    rec = rect();

    QFont font;
    font.setBold(true);
    font.setPointSize(10);
    QPen pen(QColor(173, 137, 43), 5);

    p.setPen(pen);
    p.setFont(font);


    if (line2->currentText().size() && isError) {
        p.resetTransform();
        QPen pen2(Qt::red);
        p.setPen(pen2);
        p.drawText(590, 490, "*This account did not exist or error password!");
    }
}

void signIn::clear() {
    line1->clear();
    line2->clear();
}


signUp::signUp(QWidget* parent , MyLinkedList<Passenger> &list)
    : QWidget{parent}
{
    this->list = &list;

    this->setFocusPolicy(Qt::StrongFocus);

    isAccName = true;
    isPhone = true;
    isPass = true;
    isSame = true;
    isAll = true;

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(550, 256, 350, 35));
    line1->setColor(Qt::white, Qt::white, QColor(11, 66, 117));

    line2 = new MyLineEdit(this);
    line2->setRect(QRect(550, 328, 350, 35));
    line2->setColor(Qt::white, Qt::white, QColor(11, 66, 117));

    line3 = new MyLineEdit(this);
    line3->setRect(QRect(550, 400, 350, 35));
    line3->setColor(Qt::white, Qt::white, QColor(11, 66, 117));

    line4 = new MyLineEdit(this);
    line4->setRect(QRect(550, 514, 350, 35));
    line4->setColor(Qt::white, Qt::white, QColor(11, 66, 117));

    line5 = new MyLineEdit(this);
    line5->setRect(QRect(550, 596, 350, 35));
    line5->setColor(Qt::white, Qt::white, QColor(11, 66, 117));

    button = new MyPushButton(this);
    button->setGeometry(QRect(894, 650, 80, 30));
    button->setText("ENTER");
    button->setColor(QColor(0, 90, 156), QColor(0, 90, 156), Qt::white);
    QFont font;
    font.setBold(true);
    button->setFont(font);

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 60, 40);
    re->setImage(":/images/return3.png");
    re->setColor(QColor(250, 250, 250, 0), QColor(250, 250, 250, 0), QColor(250, 250, 250, 0));

    connect(line1, &MyLineEdit::returnPressed, this, [this]() {
        Node<Passenger>* current = this->list->head;
        isAccName = true;

        while(current != NULL) {
            if (current->data.getName() == line1->currentText()) {
                isAccName = false;
                break;
            }
            current = current->next;
        }

        update();
        if (isAccName) line2->setFocus();
        else line1->setFocus();
    });

    connect(line1, &MyLineEdit::clickedOut, this, [this](){
        Node<Passenger>* current = this->list->head;
        isAccName = true;

        while(current != NULL) {
            if (current->data.getName() == line1->currentText()) {
                isAccName = false;
                break;
            }
            current = current->next;
        }

        update();
    });

    connect(line2, &MyLineEdit::returnPressed, this, [this]() {
        QString email = "@gmail.com", e = line2->currentText();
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
            line2->setText(e);
            line3->setFocus();
        }
    });

    connect(line2, &MyLineEdit::clickedOut, this, [this]() {
        QString email = "@gmail.com", e = line2->currentText();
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
        line2->setText(e);
    });

    connect(line3, &MyLineEdit::returnPressed, this, [this]() {
        QString num = line3->currentText();
        isPhone =  true;
        if (num.size() != 10) isPhone =  false;
        for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
        if (num.size() == 0) isPhone = true;
        update();

        if (!isPhone) line3->setFocus();
        else line4->setFocus();
    });

    connect(line3, &MyLineEdit::clickedOut, this, [this]() {
        QString num = line3->currentText();
        isPhone =  true;
        if (num.size() != 10) isPhone =  false;
        for (int i = 0; i < num.size(); i ++) if (num[i] < '0' || num[i] > '9') isPhone =  false;
        if (num.size() == 0) isPhone = true;
        update();
    });

    connect(line4, &MyLineEdit::returnPressed, this, [this]() {
        QString pass = line4->currentText();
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

        line4->setFocus();
    });

    connect(line4, &MyLineEdit::clickedOut, this, [this]() {
        QString pass = line4->currentText();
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

    connect(line4, &MyLineEdit::returnPressed, this, [this]() {
        QString pass = line4->currentText();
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

        if (isPass) line5->setFocus();
        else line4->setFocus();

        update();
    });

    connect(line5, &MyLineEdit::returnPressed, this, [this](){
        isSame = true;
        if (line4->currentText() != line5->currentText()) isSame = false;

        if (!isSame) line5->setFocus();

        update();
    });

    connect(line5, &MyLineEdit::clickedOut, this, [this](){
        isSame = true;
        if (line4->currentText() != line5->currentText()) isSame = false;

        update();
    });

    connect(button, &MyPushButton::clicked, this, [this]() {
        this->setFocus();

        isAll = true;
        if (line1->currentText().size() * line2->currentText().size() * line3->currentText().size() * line4->currentText().size() * line5->currentText().size() == 0) isAll = false;

        if (isAccName && isPhone && isPass && isSame && isAll) {
            emit success(Passenger(line2->currentText(), line3->currentText(), line1->currentText(), line4->currentText()));
            this->clear();
        }

        update();
    });

    connect(re, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        this->clear();

        emit back();

    });
}

void signUp::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    QPixmap image1(":/images/Frame 25.png");

    p.drawPixmap(0,0,1440,750,image1);
    QPen pen2(Qt::red);
    p.setPen(pen2);

    if (!isAccName) {
        p.drawText(600, 246, "*This name existed!");
    }

    if (!isPhone) {
        p.drawText(600, 390, "*This phone number is invalid!");
    }

    if (!isPass) {
        p.drawText(600, 504, "*This password is invalid!");
    }

    if (!isSame) {
        p.drawText(600, 586, "*This second password must be the same as the first's!");
    }

    if (!isAll) {
        p.drawText(500, 670, "*Must fill all of the information!");
    }
}

void signUp::clear() {
    line1->clear();
    line2->clear();
    line3->clear();
    line4->clear();
    line5->clear();

    isAccName = true;
    isPhone = true;
    isPass = true;
    isSame = true;
    isAll = true;
}

start_findTicket::start_findTicket(QWidget* parent, MyLinkedList<F_ticket>* L, MyLinkedList<Passenger>* list2) : QWidget{parent} {
    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    this->list = L;
    this->list2 = list2;

    delFlight = new F_ticket;
    delChildren = new F_ticket;

    isPressed = false;
    isPressedScrollBar = false;
    isSearch = false;

    firstIndex = 0;
    hoverIndex = -1;
    number = 0;
    y_scrollBar = 0;

    QFont font;
    font.setBold(true);

    button1 = new MyPushButton(this);
    button1->setGeometry(1178, 164, 120, 30);
    button1->setColor(Qt::blue, Qt::blue, Qt::white);
    button1->setText("Request Upgrate");
    button1->setFont(font);

    button2 = new MyPushButton(this);
    button2->setGeometry(1178, 211, 120, 30);
    button2->setColor(Qt::red, Qt::white, Qt::red);
    button2->setText("Cancel Ticket");
    button2->setFont(font);

    button3 = new MyPushButton(this);
    button3->setGeometry(1178, 275, 120, 30);
    button3->setColor(Qt::blue, Qt::blue, Qt::white);
    button3->setText("Request Upgrate");
    button3->setFont(font);

    button4 = new MyPushButton(this);
    button4->setGeometry(1178, 322, 120, 30);
    button4->setColor(Qt::red, Qt::white, Qt::red);
    button4->setText("Cancel Ticket");
    button4->setFont(font);

    button5 = new MyPushButton(this);
    button5->setGeometry(1178, 387, 120, 30);
    button5->setColor(Qt::blue, Qt::blue, Qt::white);
    button5->setText("Request Upgrate");
    button5->setFont(font);

    button6 = new MyPushButton(this);
    button6->setGeometry(1178, 434, 120, 30);
    button6->setColor(Qt::red, Qt::white, Qt::red);
    button6->setText("Cancel Ticket");
    button6->setFont(font);

    button7 = new MyPushButton(this);
    button7->setGeometry(1178, 499, 120, 30);
    button7->setColor(Qt::blue, Qt::blue, Qt::white);
    button7->setText("Request Upgrate");
    button7->setFont(font);

    button8 = new MyPushButton(this);
    button8->setGeometry(1178, 546, 120, 30);
    button8->setColor(Qt::red, Qt::white, Qt::red);
    button8->setText("Cancel Ticket");
    button8->setFont(font);

    button9 = new MyPushButton(this);
    button9->setGeometry(1178, 611, 120, 30);
    button9->setColor(Qt::blue, Qt::blue, Qt::white);
    button9->setText("Request Upgrate");
    button9->setFont(font);

    button10 = new MyPushButton(this);
    button10->setGeometry(1178, 658, 120, 30);
    button10->setColor(Qt::red, Qt::white, Qt::red);
    button10->setText("Cancel Ticket");
    button10->setFont(font);

    connect(button1, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

        }
        else {
            emit upgrade(&this->searchList[hoverIndex]);
        }

        this->setButton();
    });

    connect(button2, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        *delFlight = searchList[hoverIndex];
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            *delChildren = this->searchList[hoverIndex + 1];
        }
        else *delChildren = F_ticket();

        emit del();

        update();
        this->setButton();
    });

    connect(button3, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

        }
        else {
            emit upgrade(&this->searchList[hoverIndex]);
        }

        this->setButton();
    });

    connect(button4, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        *delFlight = searchList[hoverIndex];
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            *delChildren = this->searchList[hoverIndex + 1];
        }
        else *delChildren = F_ticket();

        emit del();

        update();
        this->setButton();
    });

    connect(button5, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

        }
        else {
            emit upgrade(&this->searchList[hoverIndex]);
        }

        this->setButton();
    });

    connect(button6, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        *delFlight = searchList[hoverIndex];
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            *delChildren = this->searchList[hoverIndex + 1];
        }
        else *delChildren = F_ticket();

        emit del();

        update();
        this->setButton();
    });

    connect(button7, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

        }
        else {
            emit upgrade(&this->searchList[hoverIndex]);
        }

        this->setButton();
    });

    connect(button8, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        *delFlight = searchList[hoverIndex];
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            *delChildren = this->searchList[hoverIndex + 1];
        }
        else *delChildren = F_ticket();

        emit del();

        update();
        this->setButton();
    });

    connect(button9, &MyPushButton::clicked, this, [this](){
        this->setFocus();
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            emit doubleUpgrade(&this->searchList[hoverIndex], &this->searchList[hoverIndex + 1]);

        }
        else {
            emit upgrade(&this->searchList[hoverIndex]);
        }

        this->setButton();
    });

    connect(button10, &MyPushButton::clicked, this, [this, L](){
        this->setFocus();
        *delFlight = searchList[hoverIndex];
        if (hoverIndex <= number - 2 && this->searchList[hoverIndex + 1].getTypePerson() == "Baby")  {
            *delChildren = this->searchList[hoverIndex + 1];
        }
        else *delChildren = F_ticket();

        emit del();

        update();
        this->setButton();
    });
}

void start_findTicket::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 0.png");
    p.drawPixmap(0, 0, image);

    QFont font;
    font.setPointSize(15);
    p.setFont(font);

    firstIndex = y_scrollBar / 2;

    if (firstIndex > number - 5) firstIndex = number - 5;
    if (firstIndex < 0) firstIndex = 0;

    for (int i = firstIndex; i - firstIndex < 5 && i < number; i ++) {
        int x = 56, y = 146 + 112 * (i - firstIndex) + 1;
        QRect rec(x, y, 1328, 111);
        if (hoverIndex >= 0 && i == hoverIndex) {
            if (isPressed) p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(150)));
            else p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(120)));
        }
        else p.fillRect(rec, QBrush(Qt::white));

        p.drawText(116, y + 60, searchList[i].getIdBooking());
        p.drawText(358, y + 60, searchList[i].getDepature());
        p.drawText(570, y + 60, searchList[i].getDestination());
        p.drawText(799, y + 60, searchList[i].getDepartureDay());
        p.drawText(1043, y + 60, searchList[i].getSeat());

    }

    if (!number) {
        font.setItalic(true);
        p.setPen(QPen(Qt::red));
        p.setFont(font);

        p.drawText(QRect (56, 147, 1358, 400), Qt::AlignCenter, "This booking code didn't exist!");
    }

    if (number > 5) {
        QRect rec2(1354, 147, 30, 564);
        p.fillRect(rec2, QBrush(QColor(200, 200, 200)));
        if (isPressedScrollBar) p.fillRect(QRect(1359, 152 + y_scrollBar, 20, 554 - (number - 5) * 2), QBrush(QColor(255, 255, 255).darker(150)));
        else p.fillRect(QRect(1359, 152 + y_scrollBar, 20, 554 - (number - 5) * 2), QBrush(Qt::white));
        //sửa lại cái chỗ thanh cuộn nha
    }
}

void start_findTicket::mousePressEvent(QMouseEvent* e) {
    QRect rec(56, 147, 1358, 564);

    if (rec.contains(e->pos())) {
        if (number > 5 && QRect(1359, 152 + y_scrollBar, 20, 554 - (number - 5) * 2).contains(e->pos())) {
            old_p = e->pos().y() - 152;
            isPressedScrollBar = true;
        }
        else {
            hoverIndex = (e->pos().y() - 147) / 112 + firstIndex;
            if (hoverIndex >= number) hoverIndex = -1;
            isPressed = true;

            update();
        }
    }
}

void start_findTicket::mouseReleaseEvent(QMouseEvent* e) {
    QRect rec(56, 147, 1328, 564);

    if (isPressed && QRect(56, 146 + 112 * (hoverIndex - firstIndex) + 1, 1328, 111).contains((e->pos()))) emit detail(searchList[hoverIndex]);

    isPressed = false;
    isPressedScrollBar = false;

    update();
}

void start_findTicket::mouseMoveEvent(QMouseEvent* e) {
    QRect rec(1359, 152 + y_scrollBar, 20, 554);

    if (isPressedScrollBar && rec.contains(e->pos())) {
        new_p = e->pos().y() - 152;
        y_scrollBar += (new_p - old_p);
        if (!(y_scrollBar > 0)) {
            y_scrollBar = 0;
        }
        if (!(y_scrollBar <= 2 * (number - 5))) {
            y_scrollBar = 2 * (number - 5);
        }
        update();
        setButton();
        old_p = new_p;
        return;
    }
    else if (QRect(56, 147, 1328, 564).contains(e->pos())) {
        hoverIndex = (e->pos().y() - 147) / 112 + firstIndex;
        if (hoverIndex >= number) hoverIndex = -1;

        update();
    }
    else hoverIndex = -1;

    isPressedScrollBar = false;
    update();

}

void start_findTicket::keyPressEvent(QKeyEvent *e) {

}

void start_findTicket::setButton() {
    if (firstIndex > number - 5) firstIndex = number - 5;
    if (firstIndex < 0) firstIndex = 0;

    if (firstIndex < 0) firstIndex = 0;
    if (firstIndex >= number) firstIndex = number - 1;

    button1->hide(); button2->hide();
    button3->hide(); button4->hide();
    button5->hide(); button6->hide();
    button7->hide(); button8->hide();
    button9->hide(); button10->hide();

    if (number > 0) {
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
    if (number > 1) {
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
    if (number > 2) {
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
    if (number > 3) {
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
    if (number > 4) {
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

void start_findTicket::clear() {
    isPressed = false;
    isPressedScrollBar = false;

    firstIndex = 0;
    hoverIndex = -1;
    y_scrollBar = 0;
}

void start_findTicket::deleteFlight() {
    list->myDelete(*delFlight);
    if (!(*delChildren == F_ticket())) list->myDelete(*delChildren);

    for (int i = 0; i < number; i++) {
        if (searchList[i] == *delFlight) {
            for (int j = i; j < number - 1; j++) searchList[j] = searchList[j + 1];
            number--;
            if (!(*delChildren == F_ticket())) {
                for (int j = i + 1; j < number - 1; j++) searchList[j] = searchList[j + 1];
                number--;
            }
            break;
        }
    }
}

F_ticket start_findTicket::getDeleteFlight() {
    return *delFlight;
}

F_ticket start_findTicket::getDeleteFlightChildren() {
    return *delChildren;
}

void start_findTicket::addTicket(QString s) {
    number = 0;

    Node<F_ticket>* current = this->list->head;
    while (current) {

        if (current->data.getIdBooking() == s) {
            Node<Passenger>* c = list2->head;
            while (c) {
                if (c->data.getName() == current->data.getNameAcc()) return;
                c = c->next;
            }
            searchList[number++] = current->data;
        }
        current = current->next;
    }
}


start_mainWidget::start_mainWidget(MyLinkedList<Passenger> &list, MyLinkedList<Admin>& list2, MyLinkedList<F_ticket>& list3, QWidget *parent)
    : QWidget{parent} {
    this->setFocusPolicy(Qt::StrongFocus);

    this->list = &list;
    this->list2 = &list2;

    s1 = new Start(this, list);
    s2 = new signIn(this, list, &list2);
    s3 = new signUp(this, list);
    s4 = new start_findTicket(this, &list3, &list);
    s5 = new ticketWidget(this);
    s6 = new Choice(this);
    s6->setGeometry(0, 0, 1440, 750);
    s6->setText("Are you sure to cancel your ticket?");
    s7 = new Passenger_mess(this);
    s7->setGeometry(0, 0, 1440, 750);

    s = new QStackedWidget(this);
    s->setGeometry(0, 0, 1440, 750);
    s->addWidget(s1);
    s->addWidget(s2);
    s->addWidget(s3);
    s->addWidget(s4);
    s->addWidget(s5);

    QGridLayout *layout = new QGridLayout(this);
    layout->addWidget(s);

    back = new MyPushButton(this);
    back->setGeometry(0, 20, 60, 40);
    back->setImage(":/images/return3.png");
    back->setColor(QColor(250, 250, 250, 0), QColor(250, 250, 250, 0), QColor(250, 250, 250, 0));
    back->hide();

    connect(s1, &Start::in, this, [this]() {
        s->setCurrentIndex(1);
    });

    connect(s1, &Start::up, this, [this]() {
        s->setCurrentIndex(2);
    });

    connect(s1, &Start::find, this, [this](QString code){
        s4->addTicket(code);
        s4->setButton();
        s->setCurrentIndex(3);
        back->show();
        back->raise();
    });

    connect(s2, &signIn::success, this, [this](Passenger& P){
        emit change(P);
        this->clear();
    });

    connect(s2, &signIn::back, this, [this](){
        s->setCurrentIndex(0);
    });

    connect(s2, &signIn::success2, this, [this](Admin& A){
        emit change2(A);
        this->clear();
    });

    connect(s1, &Start::book, this, [this](){
        emit book();
    });

    connect(s3, &signUp::success, this, [this](Passenger P){
        this->list->push_back(P);
        s->setCurrentIndex(0);
    });

    connect(s3, &signUp::back, this, [this](){
        s->setCurrentIndex(0);
    });

    connect(s4, &start_findTicket::upgrade, this, [this](F_ticket* F){
        emit upgrade(F);
    });

    connect(s4, &start_findTicket::doubleUpgrade, this, [this](F_ticket* F1, F_ticket* F2){
        emit doubleUpgrade(F1, F2);
    });

    connect(s4, &start_findTicket::detail, this, [this](F_ticket& f){
        s->setCurrentIndex(4);
        s5->addFlight(f);
    });

    connect(s4, SIGNAL(del()), s6, SLOT(chosen()));

    connect(s6, SIGNAL(yes()), s7, SLOT(shw()));

    connect(s7, &Passenger_mess::ok, this, [this, list](){
        s4->deleteFlight();
        s4->update();
        s4->setButton();

        emit deleteTicket(s4->getDeleteFlight());
    });

    connect(back, &MyPushButton::clicked, this, [this](){
        this->setFocus();

        if (s->currentIndex() == 3) {
            s->setCurrentIndex(0);
            back->hide();
        }
        else s->setCurrentIndex(3);
    });
}

void start_mainWidget::clear() {
    s1->clear();
    s2->clear();
    s3->clear();
    s4->setButton();
    s->setCurrentIndex(0);
}
