#include "castdemo.h"

#include <QApplication>



int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    SWP_DEMO_CAST::demo_cpp_cast();

    return a.exec();
}
