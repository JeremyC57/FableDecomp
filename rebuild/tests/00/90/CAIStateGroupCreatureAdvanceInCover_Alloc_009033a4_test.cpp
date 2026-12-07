#include <cstdio>
// Behaviour of CAIStateGroup_CreatureAdvanceInCover::Alloc: a new object of sizeof 0x4c whose base constructor ran and whose own vftable is in place, or null.
struct Base { int m_set; Base() : m_set(7) {} virtual ~Base() {} virtual int Kind() const { return 0; } };
struct D : Base { virtual int Kind() const { return 1; } char pad[0x44]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1 || sizeof(D) != 0x4c) { std::printf("009033a4_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("009033a4_TEST PASS\n");
    return 0;
}