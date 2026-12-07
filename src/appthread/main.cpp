#include "mainwindow.h"
#include "threaddemo.h"

#include <iostream>

#include <QDebug>
#include <QApplication>


int main(int argc, char** argv)
{
    QApplication a(argc, argv);

    // MainWindow w;
    // w.show();

    //SWP::DEMO_CallMethod();
    //SWP::DEMO_PrintTest();
    //SWP::DEMO_PrintTestMutex();
    //SWP::DEMO_PrintTestOSS();
    //SWP::DEMO_ThisThread();
    SWP::DEMO_ThreadParam();


    return a.exec();
}



