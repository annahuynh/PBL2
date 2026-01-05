#include "mycombobox.h"
#include <QMouseEvent>
#include <QPainter>
#include <QDebug>

void MyComboBox::setCurrentText(const QString& text) {
    for (int i = 0; i < num; i++) {
        if (list[i] == text) {
            setCurrentIndex(i);
            return;
        }
    }
}

MyComboBox::MyComboBox(QWidget *parent)
    : QWidget(parent), indexCurrent(-1), dropdownVisible(false), hoverIndex(-1), itemHeight(30)
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    setGeometry(0, 0, 150, 200);

    color_line = Qt::black;
    color_bacground = Qt::white;
    color_text = Qt::black;
    num = 0;

    isHovered = false;
    dropdownVisible = false;
    hasFocus = false;
    isClicked = false;
    isLower = false;

}

void MyComboBox::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    if (num) numVisible = (5 < num) ? 5 : num;
    else num = 5;

    painter.setBrush(QBrush(color_bacground));
    painter.setPen(QPen(color_line, 1));

    itemHeight = height() / 6.5;
    f.setPointSize(itemHeight * 1.5 * 0.3);
    painter.setFont(f);

    drawComboBox(painter);

    if (dropdownVisible) {
        drawDropdown(painter);
    }
}

void MyComboBox::drawComboBox(QPainter &painter) {
    QRect rec(0, 0, width() - 1, itemHeight * 1.5);

    painter.fillRect(0, 0, rec.width(), rec.height() - 1, QBrush(color_bacground));
    painter.drawRect(0, 0, rec.width(), rec.height() - 1);

    if (indexCurrent >= 0 && indexCurrent < num) {
        painter.setPen(color_text);
        painter.drawText(10, rec.height() * 2 / 3, list[indexCurrent]);
    } else {
        painter.setPen(color_text.lighter(110));
        painter.drawText(10, rec.height() * 2 / 3, "Select an item");
    }

    painter.setPen(color_line);
    QPointF points[3] = {
        QPointF(width() - 20, rec.height() / 2 - 3),
        QPointF(width() - 10, rec.height() / 2 - 3),
        QPointF(width() - 15, rec.height() / 2 + 3)
    };
    painter.drawPolygon(points, 3);

}

void MyComboBox::drawDropdown(QPainter &painter) {
    int mainHeight = itemHeight * 1.5;
    int dropdownY = mainHeight, dropDownHeight = numVisible * itemHeight;

    painter.setPen(QPen(color_line, 1));
    painter.fillRect(QRect(0, dropdownY, width() - 1, dropDownHeight - 1), QBrush(color_bacground));
    painter.drawRect(0, dropdownY, width() - 1, dropDownHeight - 1);

    y_scrollBar = firstIndex * 5;

    if (firstIndex < 0) firstIndex = 0;
    if (firstIndex > num - numVisible) firstIndex = num - numVisible;

    if (isClicked) {
        setCurrentIndex(firstIndex);
        hoverIndex = firstIndex;
    }


    for (int i = firstIndex; i < num && i - firstIndex < 5; i++) {
        int itemY = dropdownY + (i - firstIndex) * itemHeight;

        if (i == hoverIndex) {
            painter.fillRect(1, itemY + 1, width() - 2, itemHeight - 2, color_line);
        }

        painter.setPen(color_text);
        painter.drawText(10, itemY + itemHeight * 2 / 3, list[i]);
    }

    // Vẽ scroll indicator nếu có nhiều item
    //Quy định: mỗi lần dịch (trong vùng 5px) thì trừ đi mainHeight để ra được vùng ( từ 1 đến )
    if (num > 5) {
        painter.setPen(QPen(color_line, 1));
        painter.fillRect(width() - 30, dropdownY + 1, 30, dropDownHeight - 1, QBrush(color_bacground));
        painter.drawRect(width() - 30, dropdownY + 1, 30, dropDownHeight - 1);

        painter.fillRect(width() - 25, dropdownY + 5 + y_scrollBar, 20, dropDownHeight - 5 * (num - 5) - 10, QBrush(color_text));
    }
}

void MyComboBox::mousePressEvent(QMouseEvent *event)
{
    //Lưu ý, khác với keyPressEvent, event này chỉ bắt được khi chuột nằm trong widget
    if (event->button() == Qt::LeftButton) {
        hasFocus = true;
        if (dropdownVisible) {
            if (num > 5) {
                QRect rec(width() - 25, itemHeight * 1.5 + 5 + y_scrollBar, 20, numVisible * itemHeight - 5 * (num - 5) - 10);
                if (rec.contains(event->pos())) {
                    old_ptr = event->pos().y() - rec.height();
                    isClicked = true;
                    return;
                }
            }

            // Kiểm tra click vào item nào
            int clickY = event->pos().y() - itemHeight * 1.5;
            int clickedIndex = clickY / itemHeight + firstIndex;

            if (clickedIndex >= 0 && clickedIndex < num) {
                selectItem(clickedIndex);
            }
            hideDropdown();
            emit out();
        }
        else if (num && QRect(0, 0, width() - 1, itemHeight * 1.5 - 1).contains(event->pos())) {
            old_ptr = 0;
            showDropdown();
        }
    }
}

void MyComboBox::focusOutEvent(QFocusEvent *event)
{
    hasFocus = false;
    hideDropdown();
    QWidget::focusOutEvent(event);
}

void MyComboBox::keyPressEvent(QKeyEvent *event)
{
    //check cái này
    if (dropdownVisible) {
        if (event->key() == Qt::Key_Escape) {
            hideDropdown();
        }
        else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            if (hoverIndex >= 0) {
                selectItem(hoverIndex);
                emit out();
                hideDropdown();
            }
        }
        else if (event->key() == Qt::Key_Up) {
            hoverIndex--;
            if (hoverIndex < firstIndex) {
                if (hoverIndex < 0) {
                    hoverIndex++;
                    return;
                }
                else {
                    firstIndex--;
                    y_scrollBar -= 5;
                }
            }
            selectItem(hoverIndex);
            update();
        }
        else if (event->key() == Qt::Key_Down) {
            hoverIndex ++;
            if (hoverIndex > firstIndex + numVisible - 1) {
                if (hoverIndex == num) {
                    hoverIndex--;
                    return;
                }
                else {
                    firstIndex++;
                    y_scrollBar +=5;
                }
            }
            selectItem(hoverIndex);
            update();
        }
    }
    else {
        if (event->key() == Qt::Key_Space || event->key() == Qt::Key_Return) {
            showDropdown();
        }
    }

}

void MyComboBox::addItem(const QString &text)
{
    list[num++] = text;
    if (indexCurrent == -1) {
        setCurrentIndex(0);
    }
    update();
}

void MyComboBox::addItems(MyLinkedList<QString> &texts)
{
    Node<QString>* text = texts.head;
    while (text != NULL) {
        list[num++] = text->data;
        text = text->next;
    }
    if (indexCurrent == -1) {
        setCurrentIndex(0);
    }
    update();
}

int MyComboBox::currentIndex() const
{
    return indexCurrent;
}

QString MyComboBox::currentText() const
{
    if (indexCurrent >= 0 && indexCurrent < num) {
        return list[indexCurrent];
    }
    return QString();
}

void MyComboBox::setCurrentIndex(int index)
{
    if (index >= 0 && index < num && index != indexCurrent) {
        indexCurrent = index;
        update();
        emit currentIndexChanged(index);
        emit currentTextChanged(list[indexCurrent]);
    }
}

void MyComboBox::showDropdown()
{
    if (num != 0) {
        dropdownVisible = true;
        raise();
        if (num > 5) {
            if (indexCurrent < 5) {
                firstIndex = 0;
            }
            else firstIndex = indexCurrent - 4;
            y_scrollBar = itemHeight * 1.5;
        }
        else firstIndex = 0;
        y_scrollBar = 0;
        hoverIndex = indexCurrent;
        update();
    }
}

void MyComboBox::hideDropdown()
{
    if (dropdownVisible) {
        dropdownVisible = false;
        if (isLower) lower();
        hasFocus = false;
        isClicked = false;
        clearFocus();
        hoverIndex = -1;
        update();
    }

}

void MyComboBox::selectItem(int index)
{
    setCurrentIndex(index);
}

void MyComboBox::enterEvent(QEnterEvent* e) {
    isHovered = true;
    update();
}

void MyComboBox::leaveEvent(QEvent* e) {
    isHovered = false;
    update();
}

void MyComboBox::setRect(const QRect& rec) {
    if (geometry() != rec) {
        setGeometry(rec);
        update();
    }
}

void MyComboBox::mouseReleaseEvent(QMouseEvent* e) {
    isClicked = false;
}

void MyComboBox::mouseMoveEvent(QMouseEvent* e) {
    QRect rec(width() - 25, itemHeight * 1.5 + 5 + y_scrollBar, 20, itemHeight * numVisible - 6);
    if (isClicked && rec.contains(e->pos())) {
        new_ptr = e->pos().y() - itemHeight * 1.5;
        y_scrollBar += (new_ptr - old_ptr);
        if (!(y_scrollBar > 0)) {
            y_scrollBar = 0;
        }
        if (!(y_scrollBar <= 5 * (num - 5))) {
            y_scrollBar = 5 * (num - 5);
        }
        update();
        old_ptr = new_ptr;
        return;
    }
    else {
        isClicked = false;
        if (!dropdownVisible && !(QRect(0, width(), 30, itemHeight * 1.5 - 1).contains(e->pos()))) {
            isHovered = false;
            update();
            e->ignore();
        }
    }
}

void MyComboBox::releaseIndex(const QString& s) {
    for (int i = 0; i < num; i ++) {
        if (list[i] == s) {
            for (int j = i; j < num - 1; j ++) list[j] = list[j + 1];
            num--;
            return;
        }
    }
}

void MyComboBox::setColor(const QColor& line, const QColor& background, const QColor& text) {
    color_line = line;
    color_bacground = background;
    color_text = text;
    update();
}

bool MyComboBox::isFocus() {
    return hasFocus;
}

void MyComboBox::setLower(bool check) {
    isLower = check;
}
