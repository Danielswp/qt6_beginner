#include "mainwindow.h"
#include "threaddemo.h"

#include <iostream>

#include <QDebug>
#include <QApplication>



//#define TEST_DETACH
#ifdef  TEST_DETACH
namespace{
    int timeout = 3;
}
#endif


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
    //SWP::DEMO_ThreadParam();
    //SWP::DEMO_Return();
    //SWP::DEMO_MoveThread();
    //SWP::DEMO_Joinable();
    //SWP::DEMO_Detach();
    //SWP::DEMO_Jthread();
    //SWP::DEMO_Yield();
    //SWP::DEMO_Cancel();
    SWP::DEMO_QThreadPool();

    return a.exec();

#ifdef  TEST_DETACH
    std::thread t1([](){
        qDebug() << "t1 thread begin...";
        while(timeout-- > 0)
        {
            qDebug() << "t1 thread tick..";
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        qDebug() << "t1 thread end...";
    });
    t1.detach();
    std::this_thread::sleep_for(std::chrono::seconds(2));
    //std::this_thread::sleep_for(std::chrono::seconds(timeout+1));
    qDebug() << "Main Thread is still alive.";
#endif
}



