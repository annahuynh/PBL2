#include "flight.h"
#include <QTextStream>


Flight::Flight() {
    flight_code = "";
    lo_from = "";
    lo_to = "";
    time_go = "";
    time_end = "";
    day = "00/00";
}
Flight::Flight(const Flight& F) {
    flight_code = F.flight_code;
    lo_from = F.lo_from;
    lo_to = F.lo_to;
    time_go = F.time_go;
    time_end = F.time_end;
    day = F.day;
}
Flight::~Flight() {

}
QTextStream& operator>> (QTextStream& in, Flight& F) {
    in >> F.flight_code;
    in >> F.lo_from;
    for (int i = 0; i < F.lo_from.size(); i ++) if (F.lo_from[i] == '_') F.lo_from[i] = ' ';
    in >> F.lo_to;
    for (int i = 0; i < F.lo_to.size(); i ++) if (F.lo_to[i] == '_') F.lo_to[i] = ' ';
    in >> F.time_go;
    in >> F.time_end;
    in >> F.day;
    return in;
}
QTextStream& operator<< (QTextStream& out, Flight& F) {
    out << F.flight_code << " ";
    for (int i = 0; i < F.lo_from.size(); i ++) if (F.lo_from[i] == ' ') F.lo_from[i] = '_';
    out << F.lo_from << " ";
    for (int i = 0; i < F.lo_to.size(); i ++) if (F.lo_to[i] == ' ') F.lo_to[i] = '_';
    out << F.lo_to << " ";
    out << F.time_go << " ";
    out << F.time_end << " ";
    out << F.day << "\n";
    return out;
}

QString Flight::operator() ()  {
    return flight_code;
}

Flight& Flight::operator= (const Flight& F) {
    flight_code = F.flight_code;
    lo_from = F.lo_from;
    lo_to = F.lo_to;
    time_go = F.time_go;
    time_end = F.time_end;
    day = F.day;
    return *this;
}

bool Flight::operator== (QString& date) {
    return day == date;
}

bool Flight::operator== (const Flight& f) {
    return flight_code == f.flight_code && day == f.day && time_go == f.time_go;
}

int Flight::size() {
    return flight_code.size() + lo_from.size() + lo_to.size() + time_go.size() + time_end.size() + day.size();
}
void Flight::adjust_day(QString& day) {
    this->day = day;
}

bool Flight::Equal(const QString& lo_from, const QString& lo_to, const QString& day) {
    return this->lo_from == lo_from && this->lo_to == lo_to && this->day == day;
}

QString Flight::infor() {
    QString result;
    result.append(flight_code);
    result.append(" ");
    result.append(lo_from);
    result.append(" ");
    result.append(lo_to);
    result.append(" ");
    result.append(time_go);
    result.append(" ");
    result.append(time_end);
    result.append(" ");
    result.append(day);
    return result;
}

QString Flight::current_time() {
    QString result;
    result.append(time_go);
    result.append(" --- ");
    result.append(time_end);
    return result;
}

QString Flight::current_flight_code() {
    return this->flight_code;
}

QString Flight::getFrom() {
    return this->lo_from;
}

QString Flight::getTo() {
    return this->lo_to;
}

QString Flight::getDate() {
    return this->day;
}

QString Flight::getTimeGo() {
    return this->time_go;
}

QString Flight::getTimeEnd() {
    return this->time_end;
}

Flight::Flight(const QString& flightCode, const QString& lo_from, const QString& lo_to, const QString& time_go, const QString& time_end, const QString& day) {
    this->flight_code = flightCode;
    this->lo_from = lo_from;
    this->lo_to = lo_to;
    this->time_go = time_go;
    this->time_end = time_end;
    this->day = day;
}


flight_Widget1::flight_Widget1(QWidget* parrent) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);

    this->F = NULL;

    timeGo = true;
    timeEnd = true;
    isAll = true;

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 40, 40);
    re->setImage(":/images/return.png");

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(345, 442, 200, 30));
    line1->setColor(Qt::blue, Qt::blue, Qt::white);

    line2 = new MyLineEdit(this);
    line2->setRect(QRect(730, 442, 200, 30));
    line2->setColor(Qt::blue, Qt::blue, Qt::white);

    enter = new MyPushButton(this);
    enter->setGeometry(800, 502, 60, 40);
    enter->setText("Enter");
    enter->setColor(Qt::blue, Qt::white, Qt::blue);

    connect(line1, &MyLineEdit::returnPressed, this, [this](){
        QString time = line1->currentText();
        timeGo = true;
        if ('0' > time[0] || time[0] > '9') timeGo = false;
        if ('0' > time[1] || time[1] > '9') timeGo = false;
        if (time[2] != ':') timeGo = false;
        if ('0' > time[3] || time[3] > '9') timeGo = false;
        if ('0' > time[4] || time[4] > '9') timeGo = false;

        if(timeGo) {
            int hour = time[0].digitValue() * 10 + time[1].digitValue();
            int minute = time[3].digitValue() * 10 + time[4].digitValue();
            if (hour > 23) timeGo = false;
            if (minute > 59) timeGo = false;
        }

        if (timeGo) line2->setFocus();
        else line1->setFocus();

        update();
    });

    connect(line1, &MyLineEdit::clickedOut, this, [this](){
        QString time = line1->currentText();
        timeGo = true;
        if ('0' > time[0] || time[0] > '9') timeGo = false;
        if ('0' > time[1] || time[1] > '9') timeGo = false;
        if (time[2] != ':') timeGo = false;
        if ('0' > time[3] || time[3] > '9') timeGo = false;
        if ('0' > time[4] || time[4] > '9') timeGo = false;

        if(timeGo) {
            int hour = time[0].digitValue() * 10 + time[1].digitValue();
            int minute = time[3].digitValue() * 10 + time[4].digitValue();
            if (hour > 23) timeGo = false;
            if (minute > 59) timeGo = false;
        }

        update();
    });

    connect(line1, &MyLineEdit::textChanged, this, [this](const QString& text){
        if (text.size() > 5) {
            line2->setText(text.mid(0, 5));
        }

        update();
    });

    connect(line2, &MyLineEdit::returnPressed, this, [this](){
        QString time2 = line2->currentText();
        timeEnd = true;
        if ('0' > time2[0] || time2[0] > '9') timeEnd = false;
        if ('0' > time2[1] || time2[1] > '9') timeEnd = false;
        if (time2[2] != ':') timeGo = false;
        if ('0' > time2[3] || time2[3] > '9') timeEnd = false;
        if ('0' > time2[4] || time2[4] > '9') timeEnd = false;

        if(timeEnd) {
            int hour = time2[0].digitValue() * 10 + time2[1].digitValue();
            int minute = time2[3].digitValue() * 10 + time2[4].digitValue();
            if (hour > 23) timeEnd = false;
            if (minute > 59) timeEnd = false;
        }

        if (!timeEnd) line2->setFocus();

        update();
    });

    connect(line2, &MyLineEdit::clickedOut, this, [this](){
        QString time2 = line1->currentText();
        timeEnd = true;
        if ('0' > time2[0] || time2[0] > '9') timeEnd = false;
        if ('0' > time2[1] || time2[1] > '9') timeEnd = false;
        if (time2[2] != ':') timeGo = false;
        if ('0' > time2[3] || time2[3] > '9') timeEnd = false;
        if ('0' > time2[4] || time2[4] > '9') timeEnd = false;

        if(timeEnd) {
            int hour = time2[0].digitValue() * 10 + time2[1].digitValue();
            int minute = time2[3].digitValue() * 10 + time2[4].digitValue();
            if (hour > 23) timeEnd = false;
            if (minute > 59) timeEnd = false;
        }

        update();
    });

    connect(line2, &MyLineEdit::textChanged, this, [this](const QString& text){
        if (text.size() > 5) {
            line2->setText(text.mid(0, 5));
        }

        update();
    });

    connect(re, &MyPushButton::clicked, this, [this](){
        this->clear();
        emit back();

        update();
    });

    connect(enter, &MyPushButton::clicked, this, [this](){
        if (F != NULL) {
            if (line1->currentText().size() && line2->currentText().size()) {
                QString time = line1->currentText();
                timeGo = true;
                if ('0' > time[0] && time[0] > '9') timeGo = false;
                if ('0' > time[1] && time[1] > '9') timeGo = false;
                if (time[2] != ':') timeGo = false;
                if ('0' > time[3] && time[3] > '9') timeGo = false;
                if ('0' > time[4] && time[4] > '9') timeGo = false;

                if(timeGo) {
                    int hour = time[0].digitValue() * 10 + time[1].digitValue();
                    int minute = time[3].digitValue() * 10 + time[4].digitValue();
                    if (hour > 23) timeGo = false;
                    if (minute > 59) timeGo = false;
                }

                QString time2 = line2->currentText();
                timeEnd = true;
                if ('0' > time2[0] || time2[0] > '9') timeEnd = false;
                if ('0' > time2[1] || time2[1] > '9') timeEnd = false;
                if (time2[2] != ':') timeGo = false;
                if ('0' > time2[3] || time2[3] > '9') timeEnd = false;
                if ('0' > time2[4] || time2[4] > '9') timeEnd = false;

                if(timeEnd) {
                    int hour = time2[0].digitValue() * 10 + time2[1].digitValue();
                    int minute = time2[3].digitValue() * 10 + time2[4].digitValue();
                    if (hour > 23) timeEnd = false;
                    if (minute > 59) timeEnd = false;
                }

                if (timeGo && timeEnd) {
                    this->F->time_go = time;
                    this->F->time_end = time2;
                    emit success();
                }

                isAll = true;
            }
            else isAll = false;

            update();
        }
    });
}

void flight_Widget1::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 14 .png");
    p.drawPixmap(0, 0, image);

    QFont font;
    font.setPointSize(15);
    p.setFont(font);

    if (F != NULL) {
        p.setPen(QPen(Qt::blue));

        p.drawText(176, 310, F->day);
        p.drawText(550, 310, F->current_flight_code());
        p.drawText(345, 300, F->lo_from);
        p.drawText(730, 300, F->lo_to);
    }

    p.setPen(QPen(Qt::red));
    if (!timeGo) p.drawText(345, 432, "*The time format is 00:00!");
    if (!timeEnd) p.drawText(730, 432, "*The time format is 00:00!");
    if (!isAll) p.drawText(620, 575, "*Must fill in all information!");

}

void flight_Widget1::clear() {
    this->setFocus();

    line1->setText("");
    line2->setText("");

    timeGo = true;
    timeEnd = true;
    isAll = true;
}

void flight_Widget1::addFlight(Flight* F) {
    this->F = F;

    line1->setText(F->time_go);
    line2->setText(F->time_end);
}

flight_Widget2::flight_Widget2(QWidget* parrent) : QWidget{parrent} {
    this->setFocusPolicy(Qt::StrongFocus);

    timeGo = true;
    timeEnd = true;
    isAll = true;

    re = new MyPushButton(this);
    re->setGeometry(20, 20, 40, 40);
    re->setImage(":/images/return.png");

    line1 = new MyLineEdit(this);
    line1->setRect(QRect(345, 442, 200, 30));
    line1->setColor(Qt::blue, Qt::blue, Qt::white);

    line2 = new MyLineEdit(this);
    line2->setRect(QRect(730, 442, 200, 30));
    line2->setColor(Qt::blue, Qt::blue, Qt::white);

    enter = new MyPushButton(this);
    enter->setGeometry(800, 502, 60, 40);
    enter->setText("Enter");
    enter->setColor(Qt::blue, Qt::white, Qt::blue);

    connect(line1, &MyLineEdit::returnPressed, this, [this](){
        QString time = line1->currentText();
        timeGo = true;
        if ('0' > time[0] || time[0] > '9') timeGo = false;
        if ('0' > time[1] || time[1] > '9') timeGo = false;
        if (time[2] != ':') timeGo = false;
        if ('0' > time[3] || time[3] > '9') timeGo = false;
        if ('0' > time[4] || time[4] > '9') timeGo = false;

        if(timeGo) {
            int hour = time[0].digitValue() * 10 + time[1].digitValue();
            int minute = time[3].digitValue() * 10 + time[4].digitValue();
            if (hour > 23) timeGo = false;
            if (minute > 59) timeGo = false;
        }

        if (timeGo) line2->setFocus();
        else line1->setFocus();

        update();
    });

    connect(line1, &MyLineEdit::clickedOut, this, [this](){
        QString time = line1->currentText();
        timeGo = true;
        if ('0' > time[0] || time[0] > '9') timeGo = false;
        if ('0' > time[1] || time[1] > '9') timeGo = false;
        if (time[2] != ':') timeGo = false;
        if ('0' > time[3] || time[3] > '9') timeGo = false;
        if ('0' > time[4] || time[4] > '9') timeGo = false;

        if(timeGo) {
            int hour = time[0].digitValue() * 10 + time[1].digitValue();
            int minute = time[3].digitValue() * 10 + time[4].digitValue();
            if (hour > 23) timeGo = false;
            if (minute > 59) timeGo = false;
        }

        update();
    });

    connect(line1, &MyLineEdit::textChanged, this, [this](const QString& text){
        if (text.size() > 5) {
            line2->setText(text.mid(0, 5));
        }

        update();
    });

    connect(line2, &MyLineEdit::returnPressed, this, [this](){
        QString time2 = line2->currentText();
        timeEnd = true;
        if ('0' > time2[0] || time2[0] > '9') timeEnd = false;
        if ('0' > time2[1] || time2[1] > '9') timeEnd = false;
        if (time2[2] != ':') timeGo = false;
        if ('0' > time2[3] || time2[3] > '9') timeEnd = false;
        if ('0' > time2[4] || time2[4] > '9') timeEnd = false;

        if(timeEnd) {
            int hour = time2[0].digitValue() * 10 + time2[1].digitValue();
            int minute = time2[3].digitValue() * 10 + time2[4].digitValue();
            if (hour > 23) timeEnd = false;
            if (minute > 59) timeEnd = false;
        }

        if (!timeEnd) line2->setFocus();

        update();
    });

    connect(line2, &MyLineEdit::clickedOut, this, [this](){
        QString time2 = line1->currentText();
        timeEnd = true;
        if ('0' > time2[0] || time2[0] > '9') timeEnd = false;
        if ('0' > time2[1] || time2[1] > '9') timeEnd = false;
        if (time2[2] != ':') timeGo = false;
        if ('0' > time2[3] || time2[3] > '9') timeEnd = false;
        if ('0' > time2[4] || time2[4] > '9') timeEnd = false;

        if(timeEnd) {
            int hour = time2[0].digitValue() * 10 + time2[1].digitValue();
            int minute = time2[3].digitValue() * 10 + time2[4].digitValue();
            if (hour > 23) timeEnd = false;
            if (minute > 59) timeEnd = false;
        }

        update();
    });

    connect(line2, &MyLineEdit::textChanged, this, [this](const QString& text){
        if (text.size() > 5) {
            line2->setText(text.mid(0, 5));
        }

        update();
    });

    connect(re, &MyPushButton::clicked, this, [this](){
        this->clear();
        emit back();

        update();
    });

    connect(enter, &MyPushButton::clicked, this, [this](){
        if (line1->currentText().size() && line2->currentText().size()) {
            QString time = line1->currentText();
            timeGo = true;
            if ('0' > time[0] && time[0] > '9') timeGo = false;
            if ('0' > time[1] && time[1] > '9') timeGo = false;
            if (time[2] != ':') timeGo = false;
            if ('0' > time[3] && time[3] > '9') timeGo = false;
            if ('0' > time[4] && time[4] > '9') timeGo = false;

            if(timeGo) {
                int hour = time[0].digitValue() * 10 + time[1].digitValue();
                int minute = time[3].digitValue() * 10 + time[4].digitValue();
                if (hour > 23) timeGo = false;
                if (minute > 59) timeGo = false;
            }

            QString time2 = line2->currentText();
            timeEnd = true;
            if ('0' > time2[0] || time2[0] > '9') timeEnd = false;
            if ('0' > time2[1] || time2[1] > '9') timeEnd = false;
            if (time2[2] != ':') timeGo = false;
            if ('0' > time2[3] || time2[3] > '9') timeEnd = false;
            if ('0' > time2[4] || time2[4] > '9') timeEnd = false;

            if(timeEnd) {
                int hour = time2[0].digitValue() * 10 + time2[1].digitValue();
                int minute = time2[3].digitValue() * 10 + time2[4].digitValue();
                if (hour > 23) timeEnd = false;
                if (minute > 59) timeEnd = false;
            }

            if (timeGo && timeEnd) {
                //this->F->time_go = time;
                //this->F->time_end = time2;
                //emit success();
            }

            isAll = true;
        }
        else isAll = false;

        update();
    });
}

void flight_Widget2::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QPixmap image(":/images/Frame 14 .png");
    p.drawPixmap(0, 0, image);

    QFont font;
    font.setPointSize(15);
    p.setFont(font);

    p.setPen(QPen(Qt::red));
    if (!timeGo) p.drawText(345, 432, "*The time format is 00:00!");
    if (!timeEnd) p.drawText(730, 432, "*The time format is 00:00!");
    if (!isAll) p.drawText(620, 575, "*Must fill in all information!");

}

void flight_Widget2::clear() {
    this->setFocus();

    line1->setText("");
    line2->setText("");

    timeGo = true;
    timeEnd = true;
    isAll = true;
}

