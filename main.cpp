#include "rgz.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    rgz w;
    w.show();
    return a.exec();
}
