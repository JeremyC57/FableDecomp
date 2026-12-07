#include <cstdio>
// Behaviour of CAIStateGroup_PerformAction::Alloc: a new object of sizeof 0x18 whose template base constructor ran (NextFrameFireable = 0 at +0x14)
// and whose own vftable is in place, or null.
struct Base { int m_set; Base() : m_set(7) {} virtual ~Base() {} virtual int Kind() const { return 0; } char pad[0xc]; };
template<class T> struct ScriptingBase : T { long NextFrameFireable; ScriptingBase() : NextFrameFireable(0) {} };
struct D : ScriptingBase<Base> { virtual int Kind() const { return 1; } };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1 || static_cast<D*>(b)->NextFrameFireable != 0 || sizeof(D) != 0x18) { std::printf("00902021_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00902021_TEST PASS\n");
    return 0;
}