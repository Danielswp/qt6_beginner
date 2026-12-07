#ifndef THREADDEMO_H
#define THREADDEMO_H


#include "mainwindow.h"

namespace SWP{
    void DEMO_CallMethod();
    void DEMO_PrintTest();
    void DEMO_PrintTestMutex();
    void DEMO_PrintTestOSS();
    void DEMO_ThisThread();
    void DEMO_ThreadParam();
    void DEMO_Return();
    void DEMO_MoveThread();
    void DEMO_Joinable();
    void DEMO_Detach();
    void DEMO_Jthread();
    void DEMO_Yield();
    void DEMO_Cancel();

    void DEMO_QThreadPool();


    void func1();
    void func2(int t_ms);

    void funcByValue(const std::string& str, int val);
    void modifyValues(std::string &str, int &val);
    void printVector(const std::vector<int>& v);

}





#endif // THREADDEMO_H
