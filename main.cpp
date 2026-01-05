#include <QApplication>
#include <QWidget>
#include "mainwindown.h"
#include <choice.h>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setStyle("Fusion");

    MainWindown w;

    w.show();

    return a.exec();
    //delete p;
}
