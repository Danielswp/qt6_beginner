#include "threaddemo.h"
#include <string>
#include <iostream>
#include <sstream>
#include <thread>
#include <mutex>
#include <syncstream>
#include <chrono>

#include <QDebug>
#include <QString>
#include <QThread>
#include <QApplication>
#include <QElapsedTimer>


std::mutex swp_g_mtx;

void SWP::DEMO_CallMethod(){
    const auto processor_count = std::thread::hardware_concurrency();
    qDebug() << "当前系统支持的并发线程数 : " << processor_count;


    std::thread t1(SWP::func1);
    t1.join();

    std::thread t2([](){
        qDebug() << "[DEBUG]lambda_func";
    });
    t2.join();


    auto handle = [](){
        qDebug() << "[DEBUG]lambda_func_handle";
    };
    std::thread t3(handle);
    t3.join();

    class GET{
        public:
        void operator()(const std::string& str){
            qDebug() << "[DEBUG]GET functor operator: " << str;
        }
        void func(const std::string& str){
            qDebug() << "[DEBUG]GET func operator: " << str;
        }
        static void static_func(const std::string& str){
            qDebug() << "[DEBUG]GET static_func operator: " << str;
        }
    };
    std::thread t4(GET(),"https://www.google.com");
    t4.join();

    GET g;
    std::thread t5(&GET::func, &g, "https://www.google.com");
    t5.join();

    std::thread t6(&GET::static_func, "https://www.google.com");
    t6.join();
}


void SWP::func1(){
    qDebug() << "[DEBUG]func1";
}


void SWP::DEMO_PrintTest()
{
    std::thread t1([]{
       for(int i = 0; i < 1000; ++i)
       {
           std::cout << "1" << "2" << "3" << "4" << std::endl;
       }
    });

    std::thread t2([]{
       for(int i = 0; i < 1000; ++i)
       {
           std::cout << "5" << "6" << "7" << "8" << std::endl;
       }
    });

    t1.join();
    t2.join();
}

void SWP::DEMO_PrintTestMutex()
{
    std::thread t1([]{

        for(int i = 0; i < 100; ++i)
        {
           std::lock_guard<std::mutex> lk(swp_g_mtx);
           std::cout << "1" << "2" << "3" << "4" << std::endl;
        }
    });

    std::thread t2([]{
        for(int i = 0; i < 100; ++i)
        {
           std::lock_guard<std::mutex> lk(swp_g_mtx);
           std::cout << "5" << "6" << "7" << "8" << std::endl;
        }
    });

    t1.join();
    t2.join();
}

void SWP::DEMO_PrintTestOSS()
{
    std::thread t1([]{
       for(int i = 0; i < 1000; ++i)
       {
           // std::ostringstream oss;
           // oss << "1" << "2" << "3" << "4" << "\n";
           // std::cout << oss.str();
           std::osyncstream(std::cout) << "1" << "2" << "3" << "4" << std::endl;
       }
    });

    std::thread t2([]{
       for(int i = 0; i < 1000; ++i)
       {
           // std::ostringstream oss;
           // oss << "5" << "6" << "7" << "8" << "\n";
           // std::cout << oss.str();
           std::osyncstream(std::cout) << "5" << "6" << "7" << "8" << std::endl;
       }
    });

    t1.join();
    t2.join();
}

void SWP::DEMO_ThisThread()
{
    std::thread t1(SWP::func2, 1);
    std::cout << "[DEBUG This Thread]"
              << t1.get_id() << std::endl;
    std::thread t2(SWP::func2, 1);
    std::cout << "[DEBUG This Thread]"
              << t2.get_id() << std::endl;
    t1.join();
    t2.join();
}

void SWP::func2(int t_ms)
{
    std::this_thread::sleep_for(std::chrono::seconds(t_ms));
}
