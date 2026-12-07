#include <cstdio>
// Behaviour of CAIStateGroup_GameMaster::Alloc: a new object of sizeof 0xb0 whose base constructor ran and whose own vftable is in place, or null.
struct Base { int m_set; Base() : m_set(7) {} virtual ~Base() {} virtual int Kind() const { return 0; } };
struct D : Base { virtual int Kind() const { return 1; } char pad[0xa8]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1 || sizeof(D) != 0xb0) { std::printf("009025c7_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("009025c7_TEST PASS\n");
    return 0;
}