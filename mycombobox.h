 #ifndef MYCOMBOBOX_H
#define MYCOMBOBOX_H

#include <QWidget>
#include <mylinkedlist.h>

class MyComboBox : public QWidget
{
    Q_OBJECT

private:
    int old_ptr;
    int new_ptr;
    int y_scrollBar;
    int indexCurrent;
    bool dropdownVisible;
    bool isHovered;
    bool hasFocus;
    bool isClicked;
    bool isLower;
    int hoverIndex;
    int itemHeight;
    int firstIndex;
    int numVisible;
    QColor color_line;
    QColor color_bacground;
    QColor color_text;
    QFont f;
    QString list[50];
    int num;

    void drawComboBox(QPainter &painter);
    void drawDropdown(QPainter &painter);
    void showDropdown();
    void hideDropdown();
    void selectItem(int index);

public:
    explicit MyComboBox(QWidget *parent = nullptr);

    void addItem(const QString &text);
    void addItems(MyLinkedList<QString> &);
    int count() const;
    int currentIndex() const;
    QString currentText() const;
    QString itemText(int index) const;
    void setCurrentIndex(int index);
    void setRect(const QRect& );
    void setMaxVisibleItems(int max);
    void setFont(const QFont& );
    void setColor(const QColor& , const QColor& , const QColor& );
    void setLower(bool );
    int maxVisibleItems() const;
    bool isFocus();

    void setCurrentText(const QString& text);

signals:
    void currentTextChanged(const QString &text);
    void currentIndexChanged(int index);
    void out();

protected:
    void paintEvent(QPaintEvent* p);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e) ;
    void mouseMoveEvent(QMouseEvent* e);
    void keyPressEvent(QKeyEvent *e);
    //void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void enterEvent(QEnterEvent* e);
    void leaveEvent(QEvent* e);
    void releaseIndex(const QString& );

signals:
};

#endif // MYCOMBOBOX_H
