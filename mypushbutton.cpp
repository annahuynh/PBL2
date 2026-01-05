#include "mypushbutton.h"
#include <QMouseEvent>
#include <QPainter>
#include <QDebug>

MyPushButton::MyPushButton(QWidget* parent) : QWidget{parent} {
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    color_bacground = Qt::white;
    color_line = Qt::black;
    color_text = Qt::black;
    isPressed = false;
    rect() = QRect(1, 1, 80, 40);
    isLined = true;
    text = "Button";
    hasFocus = false;
    isHovered = false;
    isOnlyText = false;
    image.load(NULL);
}

void MyPushButton::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setFont(font);
    QRect r = rect();
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setCompositionMode(QPainter::CompositionMode_SourceOver);

    QPen linepen(color_line);
    linepen.setJoinStyle(Qt::RoundJoin);
    linepen.setWidth(4);
    p.setPen(linepen);

    QBrush brush;
    brush.setStyle(Qt::SolidPattern);

    // Logic màu theo thứ tự ưu tiên: pressed -> hover -> normal
    if (!isOnlyText) {
        if (isPressed) {
            if (color_bacground != Qt::black)
                brush.setColor(color_bacground.darker(200));
            else
                brush.setColor(color_bacground.lighter(200));
        }
        else if (isHovered || hasFocus) {
            if (color_bacground != Qt::black)
                brush.setColor(color_bacground.darker(120));
            else
                brush.setColor(color_bacground.lighter(120));
        }
        else {
            brush.setColor(color_bacground);
        }

        p.fillRect(r, brush);

        if (isLined) p.drawRect(r);

        QPen textpen(color_text);
        p.setPen(textpen);
        if (image.isNull()) p.drawText(r, Qt::AlignCenter, text);
        else p.drawPixmap(0, 0, width() , height(), image);
    }
    else {
        QPen textpen;
        if (isPressed) {
            textpen.setColor(color_text.lighter(150));
        }
        else if (isHovered || hasFocus) {
            textpen.setColor(color_text.lighter(120));
        }
        else {
            textpen.setColor(color_text);
        }
        p.setPen(textpen);
        if (image.isNull()) p.drawText(r, Qt::AlignBottom, text);
        else p.drawPixmap(0, 0, width() , height(), image);
    }
}

void MyPushButton::mousePressEvent(QMouseEvent* e) {
    if (rect().contains(e->pos())) {
        setFocus();
        isPressed = true;
        update();
        // Không emit clicked() ở đây, chỉ khi release
    }
}

void MyPushButton::mouseReleaseEvent(QMouseEvent* e) {
    if (isPressed && rect().contains(e->pos())) {
        emit clicked();  // Chỉ emit khi release trong vùng nút
    }
    isPressed = false;
    update();
}

void MyPushButton::mouseMoveEvent(QMouseEvent* e) {
    // Cập nhật trạng thái hover
    bool oldHovered = isHovered;
    isHovered = rect().contains(e->pos());

    // Chỉ update nếu trạng thái thay đổi
    if (oldHovered != isHovered) {
        update();
    }
}

void MyPushButton::enterEvent(QEnterEvent* e) {
    isHovered = true;
    update();
    QWidget::enterEvent(e);
}

void MyPushButton::leaveEvent(QEvent* e) {
    isHovered = false;
    isPressed = false;  // Reset pressed nếu rời đi khi đang nhấn
    update();
    QWidget::leaveEvent(e);
}

void MyPushButton::focusInEvent(QFocusEvent* e) {
    hasFocus = true;
    update();
    QWidget::focusInEvent(e);
}

void MyPushButton::focusOutEvent(QFocusEvent* e) {
    hasFocus = false;
    isPressed = false;  // Reset pressed nếu mất focus
    update();
    QWidget::focusOutEvent(e);
}

void MyPushButton::setRect(const QRect& rec) {
    if (rect() != rec) {
        rect() = rec;
        update();
    }
}

void MyPushButton::setColor(QColor line, QColor bacground, QColor text) {
    color_text = text;
    color_bacground = bacground;
    color_line = line;
    update();
}

void MyPushButton::setText(const QString& text) {
    this->text = text;
    update();
}

bool MyPushButton::setLined(bool line) {
    isLined = line;
    update();
}

void MyPushButton::setFont(const QFont& font) {
    if (this->font != font) {
        this->font = font;
        update();
    }
}

void MyPushButton::setOnlyText(bool check) {
    isOnlyText = check;
    font.setPointSize(height() * 0.6);
    update();
}

void MyPushButton::setImage(const QString& link) {
    image.load(link);
    isLined = false;
    update();
}

