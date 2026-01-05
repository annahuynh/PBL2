#include "admin.h"
#include <QPainter>
#include <QPixmap>
#include <QMouseEvent>

void addCode(MyLinkedList<codeFlight>* list) {
    QFile f("C:/projectpbl/PBl2/flightCode.txt");
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        codeFlight code;
        QTextStream in(&f);
        do {
            code = codeFlight();
            in >> code;
            list->push_back(code);
        } while (code.from != "");
    }
}

QTextStream& operator>> (QTextStream& in, codeFlight& code) {
    in >> code.from;
    for (int i = 0; i < code.from.size(); i++) {
        if (code.from[i] == '_') code.from[i] = ' ';
    }

    in >> code.to;
    for (int i = 0; i < code.to.size(); i++) {
        if (code.to[i] == '_') code.to[i] = ' ';
    }

    in >> code.code;
    return in;
}


admin_InsertFlight::admin_InsertFlight(QWidget *parrent, MyLinkedList<Flight>* listFlight) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);

    list = new MyLinkedList<codeFlight>;
    addCode(list);

    this->listFlight = listFlight;

    day = new QDateEdit(this);
    day->setGeometry(QRect(553, 174, 120, 35));
    day->setCalendarPopup(true);
    day->setDisplayFormat("dd/MM/yyyy");
    day->setDate(QDate::currentDate());
    day->setMinimumDate(QDate::currentDate());

    MyLinkedList<QString> locate;
    QString current;

    QFile file("C:/projectpbl/PBl2/City.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);

        // Sử dụng while loop để xử lý các dòng trống và dòng cuối tốt hơn
        while (!in.atEnd()) {
            current = in.readLine();
            if (!current.isEmpty()) { // Chỉ thêm các dòng không trống
                locate.push_back(current);
            }
        }
        file.close();
    }

    from = new MyComboBox(this);
    from->setRect(QRect(346, 300, 140, 120));
    from->setColor(
        QColor(42, 59, 143).lighter(150), // Màu viền: Xanh Đậm
        QColor(42, 59, 143), // Màu nền: Xanh Đậm
        Qt::white            // Màu chữ: Trắng
        );
    from->addItems(locate);
    from->setLower(true);

    to = new MyComboBox(this);
    to->setRect(QRect(730, 300, 140, 120));
    to->setColor(
        QColor(42, 59, 143).lighter(150), // Màu viền: Xanh Đậm
        QColor(42, 59, 143), // Màu nền: Xanh Đậm
        Qt::white            // Màu chữ: Trắng
        );
    to->addItems(locate);
    to->setLower(true);


    QString timeEditStyle =
        //1. Style cho toàn bộ QTimeEdit (Nền xanh đậm #2A3B8F, Chữ trắng)
        "QTimeEdit {"
        "border: 1px solid #2A3B8F;"
        "background-color: #2A3B8F;"
        "color: white;"
        "}"

        // 2. Style cho Nút Mũi Tên ĐI LÊN và ĐI XUỐNG (Nền trắng, Viền xanh đậm)
        "QTimeEdit::up-button,"
        "QTimeEdit::down-button {"
        "background-color: white;"
        "border: 1px solid #2A3B8F;"
        "width: 15px;"
        "}"

        "QTimeEdit::up-arrow {"
        "background-color: transparent;"
        "border: none;"
        "}"

        "QTimeEdit::down-arrow {"
        "background-color: transparent;"
        "border: none;"
        "}";

    time_dep = new QTimeEdit(this);
    time_dep->setGeometry(346, 450, 130, 30);
    time_dep->setDisplayFormat("hh:mm");

    time_dep->setStyleSheet(timeEditStyle);

    time_ret = new QTimeEdit(this);
    time_ret->setGeometry(730, 450, 130, 30);
    time_ret->setDisplayFormat("hh:mm");
    time_ret->setTime(QTime(1, 0));

    time_ret->setStyleSheet(timeEditStyle);

    code = "";

    QFont font;
    font.setBold(true);

    save = new MyPushButton(this);
    save->setGeometry(400, 650, 120, 40);
    save->setColor(QColor(42, 59, 143), QColor(42, 59, 143).darker(150), Qt::white);
    save->setText("SAVE");
    save->setFont(font);

    isSame = true;
    isSame2 = false;

    connect(from, &MyComboBox::out, this, [this](){
        QString f = from->currentText(), t = to->currentText();

        if (f != t) {
            Node<codeFlight>* current = this->list->head;
            while (current != NULL) {
                if (current->data.from == f && current->data.to == t) {
                    code = current->data.code;
                    break;
                }
                current = current->next;
            }
            isSame = false;
        }
        else isSame = true;

        update();
    });

    connect(to, &MyComboBox::out, this, [this](){
        QString f = from->currentText(), t = to->currentText();

        if (f != t) {
            Node<codeFlight>* current = this->list->head;
            while (current != NULL) {
                if (current->data.from == f && current->data.to == t) {
                    code = current->data.code;
                    break;
                }
                current = current->next;
            }
            isSame = false;
        }
        else isSame = true;

        update();
    });

    connect(time_dep, &QTimeEdit::timeChanged, this, [this](QTime){
        isSame2 = false;
        if (time_dep->text() == time_ret->text()) isSame2 = true;
        update();
    });

    connect(time_ret, &QTimeEdit::timeChanged, this, [this](QTime){
        isSame2 = false;
        if (time_dep->text() == time_ret->text()) isSame2 = true;
        update();
    });

    connect(save, &MyPushButton::clicked, this, [this](){
        if (!isSame && !isSame2) {
            QString f = from->currentText(), t = to->currentText();
            QString timeGo = time_dep->text(), timeEnd = time_ret->text(), d = day->text();
            Flight F(code, f, t, timeGo, timeEnd, d);
            this->listFlight->push_back(F);
            this->clear();
        }

        this->setFocus();

        update();
    });
}

void admin_InsertFlight::clear() {
    from->setCurrentIndex(0);
    to->setCurrentIndex(0);

    time_dep->setTime(QTime(0 ,0));

    time_ret->setTime(QTime(1, 0));

    isSame = true;
    isSame2 = false;
    code = "";
}

void admin_InsertFlight::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 31.png");
    p.drawPixmap(0, 0, image);

    p.setPen(QPen(Qt::red));
    if (isSame) p.drawText(720, 340, "This destination is not valid!");
    if (isSame2) p.drawText(730, 490, "This time is invalid!");

    p.setPen(QPen(QColor(42, 59, 143)));
    QFont font;
    font.setPointSize(15);
    font.setItalic(true);
    p.setFont(font);

    if (!isSame) p.drawText(312, 191, code);
}


admin_EditFlight::admin_EditFlight(QWidget* parrent, MyLinkedList<Flight> &F, MyLinkedList<F_ticket>* ticket) : QWidget{parrent} {

    MyLinkedList<QString> airportList;
    QFile file("C:/projectpbl/PBl2/City.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);

        // Sử dụng while loop để xử lý các dòng trống và dòng cuối tốt hơn
        while (!in.atEnd()) {
            QString current = in.readLine().trimmed();
            if (!current.isEmpty()) { // Chỉ thêm các dòng không trống
                airportList.push_back(current);
            }
        }
        file.close();
    }

    day = new QDateEdit(this);
    day->setGeometry(QRect(553, 174, 120, 35));
    day->setCalendarPopup(true);
    day->setDisplayFormat("dd/MM/yyyy");
    day->setDate(QDate::currentDate());
    day->setMinimumDate(QDate::currentDate());

    isSame = false;


    QString timeEditStyle =
        //1. Style cho toàn bộ QTimeEdit (Nền xanh đậm #2A3B8F, Chữ trắng)
        "QTimeEdit {"
        "border: 1px solid #2A3B8F;"
        "background-color: #2A3B8F;"
        "color: white;"
        "}"

        // 2. Style cho Nút Mũi Tên ĐI LÊN và ĐI XUỐNG (Nền trắng, Viền xanh đậm)
        "QTimeEdit::up-button,"
        "QTimeEdit::down-button {"
        "background-color: white;"
        "border: 1px solid #2A3B8F;"
        "width: 15px;"
        "}"

        "QTimeEdit::up-arrow {"
        "background-color: transparent;"
        "border: none;"
        "}"

        "QTimeEdit::down-arrow {"
        "background-color: transparent;"
        "border: none;"
        "}";

    // Departure time (time_dep)
    time_dep = new QTimeEdit(this);
    time_dep->setGeometry(346, 450, 130, 30);
    time_dep->setDisplayFormat("HH:mm");

    time_dep->setStyleSheet(timeEditStyle);


    // Return time (time_ret)
    time_ret = new QTimeEdit(this);
    time_ret->setGeometry(730, 450, 130, 30);
    time_ret->setDisplayFormat("HH:mm");

    time_ret->setStyleSheet(timeEditStyle);
    time_ret->setTime(QTime(1, 0));

    QFont font;
    font.setBold(true);

    // Button SAVE (LƯU)
    button_save = new MyPushButton(this);
    button_save->setGeometry(400, 650, 120, 40);
    button_save->setColor(QColor(42, 59, 143), QColor(42, 59, 143).darker(150), Qt::white);
    button_save->setText("SAVE");
    button_save->setFont(font);

    // Button CANCEL (HỦY)
    button_cancel = new MyPushButton(this);
    button_cancel->setGeometry(580, 650, 120, 40);
    button_cancel->setColor(Qt::red, QColor(240, 5, 5), Qt::white);
    button_cancel->setText("CANCEL");
    button_cancel->setFont(font);

    connect(button_save, &MyPushButton::clicked, this, [this](){

        // Lấy dữ liệu từ QTimeEdit
        QString depTime = time_dep->time().toString("HH:mm");
        QString retTime = time_ret->time().toString("HH:mm");
        QString newDay = day->text();

        // Cập nhật dữ liệu vào Flight hiện tại
        if (currentFlight && !isSame) {

            Flight oldF = *currentFlight, newF;

            currentFlight->setDepartureTime(depTime);
            currentFlight->setReturnTime(retTime);
            currentFlight->setDay(newDay);

            newF = *currentFlight;

            emit flightEdited(oldF, newF);
            emit backToManageFlights();

            QString link = "C:/projectpbl/PBl2/Console_Pbl2/", link1 = link;
            QString nameFlight = oldF.current_flight_code(), timego = oldF.getTimeGo(), day = oldF.getDate();
            link.append(nameFlight);
            for (int i = 0; i < day.size(); i++) {
                if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
            }
            for (int i = 0; i < timego.size(); i++) {
                if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
            }
            link.append(".txt");

            QString nameFlight1 = newF.current_flight_code(), timego1 = newF.getTimeGo(), day1 = newF.getDate();
            link1.append(nameFlight1);
            for (int i = 0; i < day1.size(); i++) {
                if (day1[i] >= '0' && day1[i] <= '9') link1.insert(link1.size(), day1[i]);
            }
            for (int i = 0; i < timego1.size(); i++) {
                if (timego1[i] >= '0' && timego1[i] <= '9') link1.insert(link1.size(), timego1[i]);
            }
            link1.append(".txt");

            QFile::rename(link, link1);
        }
    });

    connect(button_cancel, &MyPushButton::clicked, this, [this](){
        this->clear();
        emit backToManageFlights();
    });

    connect(time_dep, &QTimeEdit::timeChanged, this, [this, ticket](QTime){
        Node<F_ticket>* current = ticket->head;
        bool isExisted = false;
        Flight cF = *currentFlight;

        QString depTime = time_dep->time().toString("HH:mm");
        QString retTime = time_ret->time().toString("HH:mm");
        QString newDay = day->text();

        cF.setDepartureTime(depTime);
        cF.setReturnTime(retTime);
        cF.setDay(newDay);

        while (current != NULL) {
            if (Flight(current->data) == cF) {
                isExisted = true;
                break;
            }
            current = current->next;
        }

        if (isExisted) {
            QTime currentTime = time_dep->time();
            QTime newTime = currentTime.addSecs(15 * 60);
            time_dep->setTime(newTime);
        }

        isSame = false;
        if (time_dep->text() == time_ret->text()) isSame = true;
        update();
    });

    connect(time_ret, &QTimeEdit::timeChanged, this, [this](QTime){
        isSame = false;
        if (time_dep->text() == time_ret->text()) isSame = true;
        update();
    });
}

// --- 2.2. Hàm tải dữ liệu Edit Flight ---
void admin_EditFlight::loadFlightData(Flight* F) {
    currentFlight = F;
    if (F) {
        read_id = F->current_flight_code();
        day->setDate(QDate(F->getDate().mid(6, 4).toInt(), F->getDate().mid(3, 2).toInt(), F->getDate().mid(0, 2).toInt()));

        read_from = F->getFrom();
        read_to = F->getTo();

        // Đổ dữ liệu vào QTimeEdit
        time_dep->setTime(QTime::fromString(F->getTimeGo(), "HH:mm"));
        time_ret->setTime(QTime::fromString(F->getTimeEnd(), "HH:mm"));
    }
}

void admin_EditFlight::clear() {
    read_from = "";
    read_to = "";
    read_id = "";

    isSame = false;

    time_dep->setTime(QTime(0, 0));
    time_ret->setTime((QTime(0, 1)));

    this->setFocus();

}

void admin_EditFlight::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.drawPixmap(0, 0, 1122, 750, QPixmap(":/images/Frame 14 .png"));

    p.setPen(QPen(QColor(45, 58, 105)));

    QFont font = p.font();
    font.setPointSize(12);
    p.setFont(font);

    p.drawText(QRect(311, 170, 100, 30), read_id);
    p.drawText(346, 320, read_from);

    p.drawText(730, 320, read_to);

    font.setPointSize(10);
    p.setFont(font);

    p.setPen(QPen(Qt::red));
    if (isSame) p.drawText(730, 493, "This time is invalid!");

}


Admin::Admin() {
    name = "";
    pass = "";
}

QString Admin::getName() {
    return this->name;
}

bool Admin::isEqual(QString name, QString pass) {
    return this->name == name && this->pass == pass;
}

QTextStream& operator>> (QTextStream& in, Admin& A) {
    in >> A.name;
    in >> A.pass;
    return in;
}

QTextStream& operator<< (QTextStream& out, Admin& A) {
    out << A.name << "\n";
    out << A.pass << "\n";
    return out;
}


admin_Widget1::admin_Widget1(QWidget* parrent) : QWidget{parrent}  {
    this->setFocusPolicy(Qt::StrongFocus);
}

void admin_Widget1::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.fillRect(rect(), QBrush(QColor(255, 255, 255, 0)));
}


admin_Widget2::admin_Widget2(QWidget* parrent) : QWidget{parrent}  {
    this->setFocusPolicy(Qt::StrongFocus);

    this->A = NULL;
}

void admin_Widget2::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 8.png");
    p.drawPixmap(0, 0, 1122, 750, image);

    QFont font;
    font.setPointSize(15);
    font.setItalic(true);
    p.setFont(font);

    p.setPen(QPen(QColor(45, 58, 105)));

    p.drawText(267, 450, A->name);
    p.drawText(267, 305, A->pass);
}

void admin_Widget2::addAdmin(Admin* A) {
    this->A = A;
}


admin_Widget3::admin_Widget3(QWidget* parrent, MyLinkedList<Flight>& F) : QWidget{parrent}  {

    this->A = NULL;
    this->list = &F;
    searchFlight = NULL;

    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    isPressed = false;
    isPressedScrollBar = false;
    isSearch = false;

    currentIndex = -1;
    firstIndex = 0;
    hoverIndex = -1;
    result = 0;
    y_scrollBar = 0;

    QFont font;
    font.setBold(true);

    button1 = new MyPushButton(this);
    button1->setGeometry(926, 157, 120, 30);
    button1->setColor(Qt::blue, Qt::blue, Qt::white);
    button1->setText("Edit Flight");
    button1->setFont(font);

    button2 = new MyPushButton(this);
    button2->setGeometry(926, 204, 120, 30);
    button2->setColor(Qt::red, Qt::white, Qt::red);
    button2->setText("Delete Flight");
    button2->setFont(font);

    button3 = new MyPushButton(this);
    button3->setGeometry(926, 269, 120, 30);
    button3->setColor(Qt::blue, Qt::blue, Qt::white);
    button3->setText("Edit Flight");
    button3->setFont(font);

    button4 = new MyPushButton(this);
    button4->setGeometry(926, 316, 120, 30);
    button4->setColor(Qt::red, Qt::white, Qt::red);
    button4->setText("Delete Flight");
    button4->setFont(font);

    button5 = new MyPushButton(this);
    button5->setGeometry(926, 381, 120, 30);
    button5->setColor(Qt::blue, Qt::blue, Qt::white);
    button5->setText("Edit Flight");
    button5->setFont(font);

    button6 = new MyPushButton(this);
    button6->setGeometry(926, 428, 120, 30);
    button6->setColor(Qt::red, Qt::white, Qt::red);
    button6->setText("Delete Flight");
    button6->setFont(font);

    button7 = new MyPushButton(this);
    button7->setGeometry(926, 493, 120, 30);
    button7->setColor(Qt::blue, Qt::blue, Qt::white);
    button7->setText("Edit Flight");
    button7->setFont(font);

    button8 = new MyPushButton(this);
    button8->setGeometry(926, 540, 120, 30);
    button8->setColor(Qt::red, Qt::white, Qt::red);
    button8->setText("Delete Flight");
    button8->setFont(font);

    button9 = new MyPushButton(this);
    button9->setGeometry(926, 605, 120, 30);
    button9->setColor(Qt::blue, Qt::blue, Qt::white);
    button9->setText("Edit Flight");
    button9->setFont(font);

    button10 = new MyPushButton(this);
    button10->setGeometry(926, 652, 120, 30);
    button10->setColor(Qt::red, Qt::white, Qt::red);
    button10->setText("Delete Flight");
    button10->setFont(font);

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(892, 40, 200, 30));
    line1->setColor(Qt::white, Qt::white, Qt::blue);

    setButton();

    connect(line1, &MyLineEdit::returnPressed, this, [this](){
        if (this->list->size() == 0 || line1->currentText().size() == 0) {
            isSearch = false;
            return;
        }
        this->clear();
        isSearch = true;
        Node<Flight> *current = list->head;
        while (current != NULL) {
            if (line1->currentText() == current->data.current_flight_code()) {
                this->searchFlight = &current->data;
                break;
            }
            current = current->next;
        }

        if (searchFlight == NULL) {
            line1->setFocus();
            result = 0;
        }
        else result = 1;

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



    auto findFlightNode = [this](int offset) -> Node<Flight>* {
        // 1. Kiểm tra danh sách (list là MyLinkedList<Flight>* được truyền vào)
        if (!list || !list->head) return nullptr;

        Node<Flight> *current = list->head;
        int targetIndex = firstIndex + offset;

        // 2. Duyệt đến vị trí mục tiêu
        for (int i = 0; i < targetIndex; i++) {
            if (!current) return nullptr; // Đã đi hết danh sách
            current = current->next;
        }
        return current;
    };


    connect(button1, &MyPushButton::clicked, this, [this, findFlightNode](){
        if (isSearch) emit edit(this->searchFlight);
        else {
            Node<Flight> *current = findFlightNode(0);
            if (current) {
                emit edit(&current->data);
            }
        }
    });

    connect(button2, &MyPushButton::clicked, this , [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(0);
        if (current) {
            QString nameFlight = current->data.current_flight_code();
            QString day = current->data.getDate();
            QString timego = current->data.getTimeGo();

            QString link = "C:/projectpbl/PBl2/";
            link.append(nameFlight);
            for (int i = 0; i < day.size(); i++) {
                if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
            }
            for (int i = 0; i < timego.size(); i++) {
                if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
            }
            link.append(".txt");
            QFile f(link);
            if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) this->list->myDelete(current->data);
            this->setButton();
        }

        update();
        this->setFocus();
    });


    // 2. Kết nối Nút Edit Hàng 2 (button3, offset 1)
    connect(button3, &MyPushButton::clicked, this, [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(1);
        if (current) {
            emit edit(&current->data);
        }
    });

    connect(button4, &MyPushButton::clicked, this , [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(0);
        if (current) {
            QString nameFlight = current->data.current_flight_code();
            QString day = current->data.getDate();
            QString timego = current->data.getTimeGo();

            QString link = "C:/projectpbl/PBl2/";
            link.append(nameFlight);
            for (int i = 0; i < day.size(); i++) {
                if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
            }
            for (int i = 0; i < timego.size(); i++) {
                if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
            }
            link.append(".txt");
            QFile f(link);
            if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) this->list->myDelete(current->data);
            this->setButton();
        }

        update();
        this->setFocus();
    });


    // 3. Kết nối Nút Edit Hàng 3 (button5, offset 2)
    connect(button5, &MyPushButton::clicked, this, [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(2);
        if (current) {
            emit edit(&current->data);
        }
    });

    connect(button6, &MyPushButton::clicked, this , [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(0);
        if (current) {
            QString nameFlight = current->data.current_flight_code();
            QString day = current->data.getDate();
            QString timego = current->data.getTimeGo();

            QString link = "C:/projectpbl/PBl2/";
            link.append(nameFlight);
            for (int i = 0; i < day.size(); i++) {
                if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
            }
            for (int i = 0; i < timego.size(); i++) {
                if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
            }
            link.append(".txt");
            QFile f(link);
            if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) this->list->myDelete(current->data);
            this->setButton();
        }

        update();
        this->setFocus();
    });


    // 4. Kết nối Nút Edit Hàng 4 (button7, offset 3)
    connect(button7, &MyPushButton::clicked, this, [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(3);
        if (current) {
            emit edit(&current->data);
        }
    });

    connect(button8, &MyPushButton::clicked, this , [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(0);
        if (current) {
            QString nameFlight = current->data.current_flight_code();
            QString day = current->data.getDate();
            QString timego = current->data.getTimeGo();

            QString link = "C:/projectpbl/PBl2/";
            link.append(nameFlight);
            for (int i = 0; i < day.size(); i++) {
                if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
            }
            for (int i = 0; i < timego.size(); i++) {
                if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
            }
            link.append(".txt");
            QFile f(link);
            if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) this->list->myDelete(current->data);
            this->setButton();
        }

        update();
        this->setFocus();
    });


    // 5. Kết nối Nút Edit Hàng 5 (button9, offset 4)
    connect(button9, &MyPushButton::clicked, this, [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(4);
        if (current) {
            emit edit(&current->data);
        }
    });

    connect(button10, &MyPushButton::clicked, this , [this, findFlightNode](){
        Node<Flight> *current = findFlightNode(0);
        if (current) {
            QString nameFlight = current->data.current_flight_code();
            QString day = current->data.getDate();
            QString timego = current->data.getTimeGo();

            QString link = "C:/projectpbl/PBl2/";
            link.append(nameFlight);
            for (int i = 0; i < day.size(); i++) {
                if (day[i] >= '0' && day[i] <= '9') link.insert(link.size(), day[i]);
            }
            for (int i = 0; i < timego.size(); i++) {
                if (timego[i] >= '0' && timego[i] <= '9') link.insert(link.size(), timego[i]);
            }
            link.append(".txt");
            QFile f(link);
            if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) this->list->myDelete(current->data);
            this->setButton();
        }

        update();
        this->setFocus();
    });
}

void admin_Widget3::addAdmin(Admin* A) {
    this->A = A;
}

void admin_Widget3::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 13.png");
    p.drawPixmap(0, 0, 1122, 750, image);

    QFont font;
    font.setPointSize(15);
    p.setFont(font);

    firstIndex = y_scrollBar / 2;

    if (isSearch) {
        if (result == 0) return;
        QRect rec(26, 140, 1070, 111);

        if (hoverIndex == 0) {
            if (isPressed) p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(150)));
            else p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(120)));
        }
        else p.fillRect(rec, QBrush(QColor(255, 255, 255)));

        p.drawText(44, 140 + 60, searchFlight->current_flight_code());
        p.drawText(254, 140 + 60, searchFlight->getFrom());
        p.drawText(429, 140 + 60, searchFlight->getTo());
        p.drawText(608, 140 + 60, searchFlight->getDate());
        QString s = searchFlight->getTimeGo();
        s.append(" - ");
        s.append(searchFlight->getTimeEnd());
        p.drawText(775, 140 + 60, s);
    }
    else {
        if (firstIndex > this->list->size() - 5) firstIndex = this->list->size() - 5;
        if (firstIndex < 0) firstIndex = 0;

        Node<Flight> *current = list->head;

        for (int i = 0; i < firstIndex; i++) current = current->next;

        for (int i = firstIndex; i - firstIndex < 5 && i < this->list->size(); i ++) {
            int x = 26, y = 140 + 112 * (i - firstIndex) + 1;
            QRect rec(x, y, 1070, 111);
            if (i == hoverIndex) {
                if (isPressed) p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(150)));
                else p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(120)));
            }
            else p.fillRect(rec, QBrush(Qt::white));

            p.drawText(44, y + 60, current->data.current_flight_code());
            p.drawText(254, y + 60, current->data.getFrom());
            p.drawText(429, y + 60, current->data.getTo());
            p.drawText(608, y + 60, current->data.getDate());
            QString s = current->data.getTimeGo();
            s.append(" - ");
            s.append(current->data.getTimeEnd());
            p.drawText(775, y + 60, s);

            current = current->next;
        }

        if (this->list->size() > 5) {
            QRect rec2(1066, 140, 30, 564);
            p.fillRect(rec2, QBrush(QColor(200, 200, 200)));
            if (isPressedScrollBar) p.fillRect(QRect(1071, 145 + y_scrollBar, 20, 554 - (this->list->size() - 5) * 2), QBrush(QColor(255, 255, 255).darker(150)));
            else p.fillRect(QRect(1071, 145 + y_scrollBar, 20, 554 - (this->list->size() - 5) * 2), QBrush(Qt::white));
        }
    }
}

void admin_Widget3::mousePressEvent(QMouseEvent* e) {
    QRect rec(26, 140, 1070, 564);

    if (isSearch && result != 0) {
        if (rec.contains(e->pos())) {
            QRect rec1(26, 140, 1070, 111);
            if (rec1.contains(e->pos())) hoverIndex = 0;
            else hoverIndex = -1;
            isPressed = true;

            update();
        }
    }
    else {
        if (rec.contains(e->pos())) {
            if (this->list->size() > 5 && QRect(1071, 145 + y_scrollBar, 20, 554 - (this->list->size() - 5) * 2).contains(e->pos())) {
                old_p = e->pos().y() - 145;
                isPressedScrollBar = true;
            }
            else {
                hoverIndex = (e->pos().y() - 145) / 112 + firstIndex;
                if (hoverIndex >= this->list->size()) hoverIndex = -1;
                isPressed = true;

                update();
            }
        }
    }
}

void admin_Widget3::mouseReleaseEvent(QMouseEvent* e) {

    if (isSearch && result != 0) {
        QRect rec1(26, 140, 1070, 111);
        if (isPressed && hoverIndex == 0) {
            if (rec1.contains(e->pos())) emit detail(*searchFlight);
        }
    }
    else {
        if (isPressed && hoverIndex >= 0) {
            QRect rec1(26, 140 + 112 * (hoverIndex - firstIndex) + 1, 1070, 111);

            if (rec1.contains(e->pos())) {
                Node<Flight> *current = list->head;
                for (int i = 0; i < hoverIndex; i++) current = current->next;
                emit detail(current->data);
            }
        }
    }

    isPressed = false;
    isPressedScrollBar = false;

    update();
}

void admin_Widget3::mouseMoveEvent(QMouseEvent* e) {
    QRect rec(1071, 145 + y_scrollBar, 20, 554);
    if (isSearch && result != 0) {
        QRect rec1(26, 140, 1070, 111);
        if (rec1.contains(e->pos())) hoverIndex = 0;
        else hoverIndex = -1;

        update();
    }
    else {
        hoverIndex = -1;
        if (isPressedScrollBar && rec.contains(e->pos())) {
            new_p = e->pos().y() - 145;
            y_scrollBar += (new_p - old_p);
            if (!(y_scrollBar > 0)) {
                y_scrollBar = 0;
            }
            if (!(y_scrollBar <= 2 * (this->list->size() - 5))) {
                y_scrollBar = 2 * (this->list->size() - 5);
            }
            update();
            setButton();
            old_p = new_p;
            return;
        }
        else if (QRect(26, 140, 1070, 564).contains(e->pos())) {
            hoverIndex = (e->pos().y() - 140) / 112 + firstIndex;
            if (hoverIndex >= this->list->size()) hoverIndex = -1;

            update();
        }
    }

    isPressedScrollBar = false;

}

void admin_Widget3::setButton() {
    if (isSearch) {
        button1->hide(); button2->hide();
        button3->hide(); button4->hide();
        button5->hide(); button6->hide();
        button7->hide(); button8->hide();
        button9->hide(); button10->hide();

        if (result > 0) {
            button1->show();
            button2->show();
        }

    }
    else {
        button1->hide(); button2->hide();
        button3->hide(); button4->hide();
        button5->hide(); button6->hide();
        button7->hide(); button8->hide();
        button9->hide(); button10->hide();

        if (this->list->size() > 0) {
            button1->show();
            button2->show();
        }
        if (this->list->size() > 1) {
            button3->show();
            button4->show();
        }
        if (this->list->size() > 2) {
            button5->show();
            button6->show();
        }
        if (this->list->size() > 3) {
            button7->show();
            button8->show();
        }
        if (this->list->size() > 4) {
            button9->show();
            button10->show();
        }

    }
}

void admin_Widget3::clear() {
    isPressed = false;
    isPressedScrollBar = false;
    isSearch = false;

    currentIndex = -1;
    firstIndex = 0;
    hoverIndex = -1;
    y_scrollBar = 0;
}


admin_Widget4::admin_Widget4(QWidget* parrent, MyLinkedList<ticketRequest>& R) : QWidget{parrent}  {
    this->setFocusPolicy(Qt::StrongFocus);

    this->A = NULL;
    this->list = &R;

    this->setFocusPolicy(Qt::StrongFocus);
    this->setMouseTracking(true);

    isPressed = false;
    isPressedScrollBar = false;

    firstIndex = 0;
    hoverIndex = -1;
    y_scrollBar = 0;

    QFont font;
    font.setBold(true);

    button1 = new MyPushButton(this);
    button1->setGeometry(926, 157, 120, 30);
    button1->setColor(Qt::blue, Qt::blue, Qt::white);
    button1->setText("Yes");
    button1->setFont(font);

    button2 = new MyPushButton(this);
    button2->setGeometry(926, 204, 120, 30);
    button2->setColor(Qt::red, Qt::white, Qt::red);
    button2->setText("No");
    button2->setFont(font);

    button3 = new MyPushButton(this);
    button3->setGeometry(926, 269, 120, 30);
    button3->setColor(Qt::blue, Qt::blue, Qt::white);
    button3->setText("Yes");
    button3->setFont(font);

    button4 = new MyPushButton(this);
    button4->setGeometry(926, 316, 120, 30);
    button4->setColor(Qt::red, Qt::white, Qt::red);
    button4->setText("No");
    button4->setFont(font);

    button5 = new MyPushButton(this);
    button5->setGeometry(926, 381, 120, 30);
    button5->setColor(Qt::blue, Qt::blue, Qt::white);
    button5->setText("Yes");
    button5->setFont(font);

    button6 = new MyPushButton(this);
    button6->setGeometry(926, 428, 120, 30);
    button6->setColor(Qt::red, Qt::white, Qt::red);
    button6->setText("No");
    button6->setFont(font);

    button7 = new MyPushButton(this);
    button7->setGeometry(926, 493, 120, 30);
    button7->setColor(Qt::blue, Qt::blue, Qt::white);
    button7->setText("Yes");
    button7->setFont(font);

    button8 = new MyPushButton(this);
    button8->setGeometry(926, 540, 120, 30);
    button8->setColor(Qt::red, Qt::white, Qt::red);
    button8->setText("No");
    button8->setFont(font);

    button9 = new MyPushButton(this);
    button9->setGeometry(926, 605, 120, 30);
    button9->setColor(Qt::blue, Qt::blue, Qt::white);
    button9->setText("Yes");
    button9->setFont(font);

    button10 = new MyPushButton(this);
    button10->setGeometry(926, 652, 120, 30);
    button10->setColor(Qt::red, Qt::white, Qt::red);
    button10->setText("No");
    button10->setFont(font);

    setButton();

    connect(button1, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }

        if(current->data.detail != "Cancel Ticket") {
            emit success(*current->data.ticket);
        }

        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button2, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }
        emit refuse(*current->data.ticket);
        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button3, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }

        if(current->data.detail != "Cancel Ticket") {
            emit success(*current->data.ticket);
        }

        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button4, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }
        emit refuse(*current->data.ticket);
        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button5, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }

        if(current->data.detail != "Cancel Ticket") {
            emit success(*current->data.ticket);
        }

        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button6, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }
        emit refuse(*current->data.ticket);
        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button7, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }

        if(current->data.detail != "Cancel Ticket") {
            emit success(*current->data.ticket);
        }

        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button8, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }
        emit refuse(*current->data.ticket);
        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button9, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }

        if(current->data.detail != "Cancel Ticket") {
            emit success(*current->data.ticket);
        }

        list->myDelete(current->data);

        setButton();
        update();
    });

    connect(button10, &MyPushButton::clicked, this, [this](){
        Node<ticketRequest>* current = this->list->head;
        for (int i = 0; i < hoverIndex; i++) {
            current = current->next;
        }
        emit refuse(*current->data.ticket);
        list->myDelete(current->data);

        setButton();
        update();
    });
}

void admin_Widget4::addAdmin(Admin* A) {
    this->A = A;
}

void admin_Widget4::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 16.png");
    p.drawPixmap(0, 0, 1122, 750, image);

    QFont font;
    font.setPointSize(15);
    p.setFont(font);

    firstIndex = y_scrollBar / 2;

    if (firstIndex > this->list->size() - 5) firstIndex = this->list->size() - 5;
    if (firstIndex < 0) firstIndex = 0;

    Node<ticketRequest> *current = list->head;

    for (int i = 0; i < firstIndex; i++) current = current->next;

    for (int i = firstIndex; i - firstIndex < 5 && i < this->list->size(); i ++) {
        int x = 26, y = 140 + 112 * (i - firstIndex) + 1;
        QRect rec(x, y, 1070, 111);
        if (i == hoverIndex) {
            if (isPressed) p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(150)));
            else p.fillRect(rec, QBrush(QColor(255, 255, 255).darker(120)));
        }
        else p.fillRect(rec, QBrush(Qt::white));

        p.drawText(73, y + 60, current->data.ticket->getIdTicket());
        p.drawText(465, y + 60, current->data.detail);

        current = current->next;
    }

    if (this->list->size() > 5) {
        QRect rec2(1066, 140, 30, 564);
        p.fillRect(rec2, QBrush(QColor(200, 200, 200)));
        if (isPressedScrollBar) p.fillRect(QRect(1071, 145 + y_scrollBar, 20, 554 - (this->list->size() - 5) * 2), QBrush(QColor(255, 255, 255).darker(150)));
        else p.fillRect(QRect(1071, 145 + y_scrollBar, 20, 554 - (this->list->size() - 5) * 2), QBrush(Qt::white));
    }
}

void admin_Widget4::mousePressEvent(QMouseEvent* e) {
    QRect rec(26, 140, 1070, 564);

    if (rec.contains(e->pos())) {
        if (this->list->size() > 5 && QRect(1071, 145 + y_scrollBar, 20, 554 - (this->list->size() - 5) * 2).contains(e->pos())) {
            old_p = e->pos().y() - 145;
            isPressedScrollBar = true;
        }
        else {
            hoverIndex = (e->pos().y() - 145) / 112 + firstIndex;
            if (hoverIndex >= this->list->size()) hoverIndex = -1;
            isPressed = true;

            update();
        }
    }
}

void admin_Widget4::mouseReleaseEvent(QMouseEvent* e) {

    if (isPressed && hoverIndex >= 0) {
        QRect rec1(26, 140 + 112 * (hoverIndex - firstIndex) + 1, 1070, 111);

        if (rec1.contains(e->pos())) {
            Node<ticketRequest> *current = list->head;
            for (int i = 0; i < hoverIndex; i++) current = current->next;
            emit detail(*current->data.ticket);
        }
    }
    isPressed = false;
    isPressedScrollBar = false;

    update();
}

void admin_Widget4::mouseMoveEvent(QMouseEvent* e) {
    QRect rec(1071, 145 + y_scrollBar, 20, 554);
    hoverIndex = -1;
    if (isPressedScrollBar && rec.contains(e->pos())) {
        new_p = e->pos().y() - 145;
        y_scrollBar += (new_p - old_p);
        if (!(y_scrollBar > 0)) {
            y_scrollBar = 0;
        }
        if (!(y_scrollBar <= 2 * (this->list->size() - 5))) {
            y_scrollBar = 2 * (this->list->size() - 5);
        }
        update();
        setButton();
        old_p = new_p;
        return;
    }
    else if (QRect(26, 140, 1070, 564).contains(e->pos())) {
        hoverIndex = (e->pos().y() - 140) / 112 + firstIndex;
        if (hoverIndex >= this->list->size()) hoverIndex = -1;

        update();
    }

    isPressedScrollBar = false;

}

void admin_Widget4::setButton() {
    button1->hide(); button2->hide();
    button3->hide(); button4->hide();
    button5->hide(); button6->hide();
    button7->hide(); button8->hide();
    button9->hide(); button10->hide();

    if (this->list->size() > 0) {
        button1->show();
        button2->show();
    }
    if (this->list->size() > 1) {
        button3->show();
        button4->show();
    }
    if (this->list->size() > 2) {
        button5->show();
        button6->show();
    }
    if (this->list->size() > 3) {
        button7->show();
        button8->show();
    }
    if (this->list->size() > 4) {
        button9->show();
        button10->show();
    }
}

void admin_Widget4::clear() {
    isPressed = false;
    isPressedScrollBar = false;

    firstIndex = 0;
    hoverIndex = -1;
    y_scrollBar = 0;
}

int getDay(QString time) {
    int month = time.mid(0, 2).toInt();
    int year = time.mid(3, 4).toInt();

    int day[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) day[2]++;
    return day[month];
}

admin_Widget5::admin_Widget5(QWidget* parrent, MyLinkedList<F_ticket>* list) : QWidget{parrent}  {
    this->setFocusPolicy(Qt::StrongFocus);

    this->A = NULL;
    this->list = list;

    monthCurrent = 0;
    yearCurrent = 0;
    maxDay = 0;

    for (int i = 0; i < 31; i++) {
        sumPrice[i] = 0;
    }

    c1 = new MyComboBox(this);
    c1->setRect(QRect(962, 40, 120, 195));
    c1->setColor(Qt::blue, Qt::white, Qt::blue);
    for (int i = 0; i <= 12; i ++) {
        if (i < 10) {
            QString s = "0";
            s.append(QString::number(i));
            c1->addItem(s);
        }
        else c1->addItem(QString::number(i));
    }

    connect(c1, &MyComboBox::out, this, [this](){
        this->setFocus();

        QString time = c1->currentText();
        time.append("/2025");

        this->addTime(time);
        update();
    });
}

void admin_Widget5::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), QBrush(QColor(255, 255, 255)));

    QPixmap image(":/images/Frame 17.png");
    p.drawPixmap(0, 0, image);

    p.setPen(QPen(QColor(50, 44, 92)));

    // Lùi biểu đồ xuống dưới - tăng tọa độ Y
    QPoint p1(100, 200);  // Điểm trên cùng lùi xuống
    QPoint p2(100, 650);  // Điểm dưới cùng
    QPoint p3(1050, 650); // Điểm cuối trục X

    QPoint p4(90, 210);
    QPoint p5(110, 210);
    p.drawLine(p4, p1);
    p.drawLine(p5, p1);

    QPoint p6(1040, 640);
    QPoint p7(1040, 660);
    p.drawLine(p6, p3);
    p.drawLine(p7, p3);

    p.drawLine(p1, p2);
    p.drawLine(p2, p3);

    int price = 1000000;
    for (int i = 1; i <= 10; i++) {
        QPoint p11(90, 650 - 40 * i), p22(100, 650 - 40 * i);
        p.drawLine(p11, p22);
        p.drawText(30, 650 - 40 * i, QString::number(price));
        price += 1000000;
    }

    for (int i = 1; i <= maxDay; i++) {
        QPoint p11(100 + 30 * i, 645), p22(100 + 30 * i, 655);
        p.drawLine(p11, p22);

        QString text = "Day";
        p.drawText(90 + 30 * i, 675, text);
        p.drawText(95 + 30 * i, 690, QString::number(i));
    }

    p.setPen(Qt::NoPen);
    p.setBrush(QBrush(QColor(70, 130, 180)));

    int barWidth = 20;

    for(int i = 0; i < maxDay; i++) {
        int barHeight = (sumPrice[i] * 40) / 1000000;

        int x = 100 + 30 * (i + 1) - barWidth/2;
        int y = 650 - barHeight;

        p.drawRect(x, y, barWidth, barHeight);
    }
}

void admin_Widget5::addAdmin(Admin* A) {
    this->A = A;
}

void admin_Widget5::addTime(QString time)  {
    this->maxDay = getDay(time);

    for (int i = 0; i < 31; i++) {
        sumPrice[i] = 0;
    }

    Node<F_ticket>* current = list->head;
    while (current != NULL) {
        if (current->data.getDepartureDay().mid(3, 7) == time) {
            sumPrice[current->data.getDepartureDay().mid(0, 2).toInt()] += current->data.getPrice();
        }
        current = current->next;
    }
}

void admin_Widget5::clear() {
    this->c1->setCurrentIndex(0);

    monthCurrent = 0;
    yearCurrent = 0;
    maxDay = 0;

    for (int i = 0; i < 31; i++) {
        sumPrice[i] = 0;
    }
}


admin_Bar::admin_Bar(QWidget* parrent) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);

    QFont font;
    font.setPointSize(10);

    button1 = new MyPushButton(this);
    button1->setGeometry(0, 142, 320, 105); //45
    button1->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button1->setFont(font);
    button1->setText("Account");

    button2 = new MyPushButton(this);
    button2->setGeometry(0, 254, 320, 105); //45
    button2->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button2->setFont(font);
    button2->setText("Manage Flights");

    button3 = new MyPushButton(this);
    button3->setGeometry(0, 366, 320, 105); //45
    button3->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button3->setFont(font);
    button3->setText("Insert Flight");

    button4 = new MyPushButton(this);
    button4->setGeometry(0, 482, 320, 105); //45
    button4->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button4->setFont(font);
    button4->setText("Staticstic");

    button5 = new MyPushButton(this);
    button5->setGeometry(0, 655, 320, 105); //45
    button5->setColor(QColor(42, 59, 143, 75), QColor(42, 59, 143, 50), QColor(255, 255, 255));
    button5->setFont(font);
    button5->setText("Sign out");

    connect(button4, &MyPushButton::clicked, this, [this](){
        emit staticstic();
    });

    connect(button3, &MyPushButton::clicked, this, [this](){
        emit request();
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

    connect(button2, &MyPushButton::clicked, this, [this](){
        emit flight();
        this->setFocus();
    });
}

void admin_Bar::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 7(A).png");
    p.drawPixmap(0, 0, 1440, 750, image);
}


admin_MainWidget::admin_MainWidget(QWidget *parrent, MyLinkedList<Flight>& F, MyLinkedList<F_ticket>* ticket) : QWidget{parrent} {
    this->A = NULL;

    s = new QStackedWidget(this);
    s->setGeometry(318, 0, 1122, 750);

    s6 = new admin_Bar(this);
    s6->setGeometry(0, 0, 1440, 750);

    s1 = new admin_Widget1(this);
    s->addWidget(s1);

    s2 = new admin_Widget2(this);
    s->addWidget(s2);

    s3 = new admin_Widget3(this, F);
    s->addWidget(s3);

    s5 = new admin_Widget5(this, ticket);
    s->addWidget(s5);

    s_edit = new admin_EditFlight(this, F, ticket);
    s->addWidget(s_edit);

    s_insert = new admin_InsertFlight(this, &F);
    s->addWidget(s_insert);

    s->raise();

    connect(s3, &admin_Widget3::edit, this, [this](Flight* F){
        s_edit->loadFlightData(F);
        s->setCurrentIndex(4);
    });

    connect(s_edit, &admin_EditFlight::backToManageFlights, this, [this](){
        s->setCurrentIndex(2);
        s3->setButton();
    });

    connect(s_edit, &admin_EditFlight::flightEdited, this, [this, ticket](Flight oldF, Flight newF){
        Node<F_ticket>* current = ticket->head;
        while (current != NULL) {
            current->data.editFlight(oldF, newF);
            current = current->next;
        }
    });

    connect(s6, &admin_Bar::infor, this, [this](){
        s->setCurrentIndex(1);
    });

    connect(s6, &admin_Bar::flight, this, [this](){
        s->setCurrentIndex(2);
        s3->setButton();
    });

    connect(s6, &admin_Bar::request, this, [this](){
        s->setCurrentIndex(5);
    });

    connect(s6, &admin_Bar::staticstic, this, [this](){
        s->setCurrentIndex(3);
    });

    connect(s6, &admin_Bar::out, [this](){
        emit out();
    });
}

void admin_MainWidget::addAdmin(Admin* A) {
    this->A = A;

    s2->addAdmin(A);
    s3->addAdmin(A);
    s5->addAdmin(A);
}
