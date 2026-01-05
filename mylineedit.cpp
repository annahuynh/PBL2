#include "mylineedit.h"
#include <QMouseEvent>
#include <QPainter>
#include <QDebug>

MyLineEdit::MyLineEdit(QWidget *parent)
    : QWidget{parent}
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    hasFocus = false;
    isPassWord = false;
    isHovered = false;
    isOnlyLine = false;
    color_line = Qt::black;
    color_bacground = Qt::white;
    color_text = Qt::black;
    text = "";
    isLined = false;
    width = 2;
    cursorTimer = new QTimer(this);
    cursorVisible = false;
    connect(cursorTimer, &QTimer::timeout, this, [this]() {
        cursorVisible = !cursorVisible;
        update();
    });
}

void MyLineEdit::paintEvent(QPaintEvent* e) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QRect r = rect().adjusted(2, 2, -2, -2);

    QPen pen;
    pen.setWidth(2);
    if (isLined) {
        if (hasFocus) {
            pen.setColor(color_line.darker(170));
        }
        else if (isHovered) pen.setColor(color_line.darker(140));
        else pen.setColor(color_line);
    }
    else pen.setColor(color_line);

    p.setPen(pen);

    if (!isOnlyLine) {
        if (hasFocus) p.fillRect(r, color_bacground.darker(140));
        else if (isHovered) p.fillRect(r, color_bacground.darker(120));
        else p.fillRect(r, color_bacground);

        if (isRound) pen.setJoinStyle(Qt::RoundJoin);
        p.drawRect(r);
        p.translate(4, 0);
    }
    else {
        p.drawLine(QPoint(r.x(), r.bottom()), QPoint(r.right(), r.bottom()));
        p.translate(40, 0);
    }

    pen.setWidth(1);
    p.setPen(pen);

    int size = r.height() * 0.4;
    f.setPointSize(size);
    p.setFont(f);
    p.setPen(color_text);
    QFontMetrics fm(p.font());
    QString displaytext;
    displaytext = text;
    if (isPassWord)  {
        for (int i = 0; i < text.size(); i++) displaytext[i] = '*';
    }
    p.drawText(r, Qt::AlignVCenter | Qt::AlignLeft, displaytext);

    if (hasFocus && cursorVisible) {
        int x = r.left() + 3 + fm.horizontalAdvance(displaytext);
        int y1 = r.top() + 3;
        int y2 = r.bottom() - 3;
        p.drawLine(x, y1, x, y2);
    }
}

void MyLineEdit::mousePressEvent(QMouseEvent* e) {
    if (!hasFocus) setFocus();
}

void MyLineEdit::enterEvent(QEnterEvent *e) {
    isHovered = true;
    update();
}

void MyLineEdit::leaveEvent(QEvent *e) {
    isHovered = false;
    update();
}

void MyLineEdit::keyPressEvent(QKeyEvent *e) {
    if (!hasFocus) return;
    if (e->key() == Qt::Key_Backspace) {
        if (!(text.isEmpty())) {
            text.chop(1);
            emit textChanged(text);
        }
    }
    else if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
        clearFocus();
        emit returnPressed();
    }
    else if (e->key() == Qt::Key_Shift) {
        e->ignore();
    }
    else {
        QString s = e->text();
        if ((s.isEmpty()) && s[0].isPrint()) return;
        s.insert(0, text);
        QFontMetrics fm(f);
        int w = isPassWord ?  fm.horizontalAdvance('*') * s.size() : fm.horizontalAdvance(s);
        if (w > rect().width() - 10) {
            return;
        }
        text = s;
        emit textChanged(text);
    }
    update();
}

void MyLineEdit::focusInEvent(QFocusEvent *e) {
    hasFocus = true;
    cursorTimer->start(500);
    update();
}

void MyLineEdit::focusOutEvent(QFocusEvent *e) {
    hasFocus = false;
    update();
    cursorTimer->stop();
    if (!isHovered) emit clickedOut();
    QWidget::focusOutEvent(e);
}

void MyLineEdit::setRect(const QRect& rec) {
    if (geometry() != rec) {
        setGeometry(rec);
        update();
    }
}

void MyLineEdit::setColor(QColor line, QColor bacground, QColor text) {
    color_line = line;
    color_bacground = bacground;
    color_text = text;
    update();
}

void MyLineEdit::setText(const QString& text) {
    this->text = text;
    update();
}

QString MyLineEdit::currentText() {
    return text;
}

void MyLineEdit::setFont(const QFont& font) {
    f = font;
    update();
}

void MyLineEdit::setPassWord(bool pass) {
    isPassWord = pass;
}

bool MyLineEdit::isFocus() {
    return hasFocus;
}

void MyLineEdit::setOnlyLine(bool check) {
    isOnlyLine = check;
    update();
}

void MyLineEdit::clear() {
    text = "";
}
