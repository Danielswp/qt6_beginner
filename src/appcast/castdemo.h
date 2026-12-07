#ifndef __CAST_DEMO__
#define __CAST_DEMO__

#include <QDebug>

namespace SWP_DEMO_CAST
{
    class Base {
    public:
        virtual ~Base() = default;
        virtual void hello() { qDebug() << "I am Base"; }
    };
    class Derived : public Base {
    public:
        void hello() override { qDebug() << "I am Derived"; }
        void onlyDerived() { qDebug() << "Derived only"; }
    };

    // C++中几种cast
    // static_cast<T>(expr)
    // 编译期根据“静态类型”做转换；只做“相关类型”之间的转换，不做动态类型检查。
    // dynamic_cast<T>(expr)
    // 运行期借助 RTTI（运行时类型信息，通常在 vtable 里）​ 查对象真实类型，再决定能不能转。
    // const_cast<T>(expr)
    // 只管 const / volatile 限定符的增删，不改变比特位。
    // reinterpret_cast<T>(expr)
    // 重新解释比特模式，最底层、最不安全，基本就是把同一段内存当另一种类型看。
    // *四者中前两个最常用，后两个要慎用
    void demo_cpp_cast();
    void demoStatic();
    void demoDynamic();
    void old_c_print(char* s);
    void demoConst();
    void demoReinterpret();


    // Qt 的 cast 都是“在各自类型系统里的安全向下转型”：
    // 最核心、天天用的是 qobject_cast（QObject 家族，替代 dynamic_cast）；
    // 其余 qvariant_cast、qgraphicsitem_cast、qstyleoption_cast
    // 是各子系统的配套工具。它们的共同点是——不依赖 C++ RTTI、更快、失败可判空，
    // 所以在 Qt 代码里应优先用它们而不是裸的标准 cast。



}






#endif // __CAST_DEMO__