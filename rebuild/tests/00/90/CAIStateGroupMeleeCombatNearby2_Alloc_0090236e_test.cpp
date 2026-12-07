#include <cstdio>
// Behaviour of CAIStateGroup_MeleeCombatNearby2::Alloc: a new object of sizeof 0x20 whose base constructor ran and whose own vftable is in place, or null.
struct Base { int m_set; Base() : m_set(7) {} virtual ~Base() {} virtual int Kind() const { return 0; } };
struct D : Base { virtual int Kind() const { return 1; } char pad[0x18]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1 || sizeof(D) != 0x20) { std::printf("0090236e_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("0090236e_TEST PASS\n");
    return 0;
}