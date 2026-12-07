#include "threaddemo.h"
#include <string>
#include <iostream>
#include <sstream>
#include <thread>
#include <mutex>
#include <syncstream>
#include <chrono>
#include <atomic>

#include <QDebug>
#include <QString>
#include <QThread>
#include <QThreadPool>
#include <QRunnable>
#include <QApplication>
#include <QElapsedTimer>

namespace{
    std::mutex swp_g_mtx;
    std::atomic<bool> b_flag_A_Channel{true};
    std::atomic<bool> b_flag_B_Channel{true};

    void runAChannel(){
        while(b_flag_A_Channel.load() == true){
            std::ostringstream os;
            os << std::this_thread::get_id() << ": runAChannel";
            qDebug() << os.str();
            std::this_thread::yield();
        }
    }
    void runBChannel(){
        while(b_flag_B_Channel.load() == true){
            std::ostringstream os;
            os << std::this_thread::get_id() << ": runBChannel";
            qDebug() << os.str();
            std::this_thread::yield();
        }
    }


    int result = 0;
    std::mutex mtx_return;

    int timeout = 3;

    void funcWithMutex(){
        std::this_thread::sleep_for(std::chrono::seconds(1));
        int localVar = 1 + (rand() % 10);
        std::lock_guard<std::mutex> lock(mtx_return);
        result = localVar;
    }

    void taskCall(const std::string& task){
        while(true){
            bool can_work = rand()%2;
            if(can_work){
                std::ostringstream os ;
                os << std::this_thread::get_id() << " handle : " << task;
                qDebug() << os.str();
            }else{
                std::ostringstream os ;
                os << std::this_thread::get_id() << " can't handle : " << task;
                std::this_thread::yield();
            }
        }
    }
}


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

void SWP::DEMO_ThreadParam()
{
    // 数据被复制
    std::string str{"Passing by value"};
    std::thread t(funcByValue, str, 1);
    t.join();

    // 引用传递
    std::string str2{"Passing by reference"};
    int val = 2;
    std::thread t2(modifyValues, std::ref(str2), std::ref(val));
    t2.join();

    std::vector<int> v{1, 2, 3, 4, 5};
    std::thread t3(printVector, std::cref(v));
    for(auto i:v)
        qDebug() << i;
    t3.join();

    // std::vector<int> v{1, 2, 3, 4, 5};
    // std::thread t3(printVector, std::move(v));
    // for(auto i:v)
    //     qDebug() << i;       // UB行为
    // t3.join();


    // lambda函数
    std::string str4{"lambda"};
    std::thread t4([&]{
        std::ostringstream os;
        os << "t4 : " << str4;
        qDebug() << os.str();
    });
    t4.join();
}

void SWP::funcByValue(const std::string &str, int val)
{

    std::ostringstream os;
    os << "str:" << str << ",val:" << val << "\n";
    qDebug() << os.str();
}

void SWP::modifyValues(std::string &str, int &val)
{
    str += " (Thread)";
    val++;
    std::ostringstream os;
    os << "str:" << str << ",val:" << val << "\n";
    qDebug() << os.str();
}


void SWP::printVector(const std::vector<int> &v)
{
    std::ostringstream os;
    os << "Vector:";
    for(int num : v){
        os << num << " ";
    }
    qDebug() << os.str();
}


void SWP::DEMO_Return()
{
    std::thread t1(funcWithMutex);
    t1.join();
    std::ostringstream os;
    os << "Result : " << result;
    qDebug() << os.str();
}

void SWP::DEMO_MoveThread()
{
    std::thread t1([](){
       qDebug() << "t1 thread is running!!";
    });
    qDebug() << t1.joinable();
    std::thread t2 = std::move(t1);
    qDebug() << t1.joinable();
    t2.join();

}

void SWP::DEMO_Joinable()
{
    std::thread t1;
    qDebug() << "t1 joinable : " << t1.joinable();
    qDebug() << std::string(30,'*');

    std::thread t2([](){
        auto now = std::chrono::system_clock::now();
        auto until_time = now + std::chrono::seconds(10);
        std::this_thread::sleep_until(until_time);
         qDebug() << "test over";
    });
    qDebug() << "t1 joinable : " << t1.joinable();
    qDebug() << "t2 joinable : " << t2.joinable();
    qDebug() << std::string(30,'*');

    t2.swap(t1);
    qDebug() << "t1 joinable : " << t1.joinable();
    qDebug() << "t2 joinable : " << t2.joinable();
    qDebug() << std::string(30,'*');

    t1.join();
    qDebug() << "t1 joinable : " << t1.joinable();
    qDebug() << "t2 joinable : " << t2.joinable();
    qDebug() << std::string(30,'*');
}

void SWP::DEMO_Detach()
{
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
}

void SWP::DEMO_Jthread()
{
    // std::jthread jt1([](){
    //     qDebug() << <<"jt1 thread begin...";
    //     int times = 3;
    //     while(times-- > 0)
    //     {
    //         qDebug() << "jt1 thread tick..";
    //         std::this_thread::sleep_for(std::chrono::seconds(1));
    //     }
    //     qDebug() << "jt1 thread end...";
    // });
    // jt1.detach();
}

void SWP::DEMO_Yield()
{
    std::jthread t1(taskCall, "logTask");
    std::jthread t2(taskCall, "scanTask");


    // std::this_thread::sleep_for(std::chrono::seconds(10));
}

void SWP::DEMO_Cancel()
{
    std::jthread t1(runAChannel);
    std::jthread t2(runBChannel);

    std::this_thread::sleep_for(std::chrono::seconds(2));
    b_flag_A_Channel.store(false);
    qDebug() << std::string(30,'*');

    std::this_thread::sleep_for(std::chrono::seconds(2));
    b_flag_B_Channel.store(false);
    qDebug() << std::string(30,'*');

}

namespace{
class Task : public QRunnable{
    int id_;
public:
    explicit Task(int id) : id_(id){
        setAutoDelete(true);
    }
    void run() override{
         qDebug() << "Task" << id_ << "running in" << QThread::currentThreadId();

         // 耗时计算
         int sum = 0;
         for (int i = 0; i < 100000; ++i) {
             sum += i;
         }
    }


};
}


void SWP::DEMO_QThreadPool()
{
    QThreadPool::globalInstance()->start(new Task(1));
    QThreadPool::globalInstance()->start(new Task(2));


}
