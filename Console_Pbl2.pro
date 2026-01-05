QT = core \
    widgets

CONFIG += c++17 cmdline

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        admin.cpp \
        book.cpp \
        choice.cpp \
        f_ticket.cpp \
        flight.cpp \
        main.cpp \
        mainwindown.cpp \
        mycombobox.cpp \
        mylineedit.cpp \
        mypushbutton.cpp \
        num.cpp \
        passenger.cpp \
        start.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    admin.h \
    book.h \
    choice.h \
    f_ticket.h \
    flight.h \
    mainwindown.h \
    mycombobox.h \
    mylineedit.h \
    mylinkedlist.h \
    mypushbutton.h \
    num.h \
    passenger.h \
    start.h

RESOURCES += \
    MyResourceFile.qrc
