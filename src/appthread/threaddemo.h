#ifndef THREADDEMO_H
#define THREADDEMO_H


#include "mainwindow.h"

namespace SWP{
    void DEMO_CallMethod();
    void DEMO_PrintTest();
    void DEMO_PrintTestMutex();
    void DEMO_PrintTestOSS();
    void DEMO_ThisThread();

    void func1();
    void func2(int t_ms);

}





#endif // THREADDEMO_H
