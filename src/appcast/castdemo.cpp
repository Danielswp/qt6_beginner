#include "castdemo.h"

void SWP_DEMO_CAST::demo_cpp_cast()
{
    demoStatic();
    qDebug() << QString(30,'*');
    demoDynamic();
    qDebug() << QString(30,'*');
    demoConst();
    qDebug() << QString(30,'*');
    demoReinterpret();
}

void SWP_DEMO_CAST::demoStatic()
{
    // (1) 数值转换：窄化/精度变化
    double pi = 3.14159;
    int i = static_cast<int>(pi);          // 截断，i == 3
    qDebug() << "int i =" << i;

    // (2) 枚举 <-> 整型
    enum Color { Red = 1, Green = 2 };
    Color c = static_cast<Color>(2);       // c == Green

    // (3) 向上转型（派生* -> 基类*）：天然安全
    Derived d;
    Base* pb = static_cast<Base*>(&d);
    pb->hello();                           // 输出 I am Derived（虚函数）

    // (4) 向下转型（基类* -> 派生*）：编译期不管对不对
    Base* pbd = new Derived;
    Derived* pd = static_cast<Derived*>(pbd); // 程序员自己保证 pbd 真的指向 Derived
    pd->onlyDerived();                     // OK

    // ⚠️ 下面这种 static_cast 编译能过，但运行是 UB：
    // Base* realBase = new Base;
    // Derived* bad = static_cast<Derived*>(realBase); // 千万别这么干
    delete pbd;
}

void SWP_DEMO_CAST::demoDynamic()
{
    Base* pb = new Derived;   // 实际指向 Derived

    // 指针转换：成功返回地址，失败返回 nullptr
    Derived* pd = dynamic_cast<Derived*>(pb);
    if (pd) {
        pd->onlyDerived();    // 安全
    } else {
        qDebug() << "不是 Derived";
    }

    Base* realBase = new Base;
    Derived* bad = dynamic_cast<Derived*>(realBase);
    if (!bad) {
        qDebug() << "转换失败，bad 是 nullptr";   // 会走这里
    }

    // 引用转换：失败抛 std::bad_cast
    try {
        Base& ref = *realBase;
        Derived& dref = dynamic_cast<Derived&>(ref); // 失败
    } catch (const std::bad_cast& e) {
        qDebug() << "捕获异常:" << e.what();
    }

    delete pb;
    delete realBase;
}

void SWP_DEMO_CAST::demoConst()
{
    const char* str = "hello";
    // old_c_print(str);              // 编译错误：不能把 const char* 给 char*
    old_c_print(const_cast<char*>(str));   // 编译通过

    // 但注意：如果原对象真的是 const，通过 const_cast 去写它是未定义行为！
    const int x = 10;
    int* px = const_cast<int*>(&x);
    // *px = 20;                // ❌ UB！x 本来就是只读的
}

void SWP_DEMO_CAST::old_c_print(char *s)
{
    qDebug() << s;
}

void SWP_DEMO_CAST::demoReinterpret()
{
    // (1) 指针 <-> 整数（要存指针到整数时用 uintptr_t）
    int x = 42;
    auto addr = reinterpret_cast<std::uintptr_t>(&x);
    qDebug() << "x 的地址是 0x" << QString::number(addr, 16);

    int* p = reinterpret_cast<int*>(addr);   // 再转回来（保证可逆）

    // (2) 不同类型指针互转（很危险，仅演示）
    // (01111000  01010110  00110100  00010010)2
    // (120 86 52 18)10
    // (78 56 34 12)16
    int i = 0x12345678;
    char* pc = reinterpret_cast<char*>(&i);  // 按字节看 int 的内存
    qDebug() << "第一个字节:" << static_cast<int>(*pc);

    // (3) 函数指针转换（极特殊场景，比如 dlsym 拿函数地址）
    // auto func = reinterpret_cast<void(*)()>(dlsym(handle, "foo"));


    // // x86/ARM 小端存储，低位字节放低地址
    // // x = 5     :  00000101 00000000 00000000 00000000
    // // pc[1] = 1 :  00000101 00000001 00000000 00000000

    // int x = 5;
    // qDebug() << x;
    // char* pc = reinterpret_cast<char*>(&x);
    // pc[1] =1;
    // qDebug() << x;

}
