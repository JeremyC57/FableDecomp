#include <cstdio>
// Behaviour of CAIStateGroup_MazeTutorialBattleRespondToLightning::Alloc: a new object of sizeof 0x24 whose base constructor ran and whose own vftable is in place, or null.
struct Base { int m_set; Base() : m_set(7) {} virtual ~Base() {} virtual int Kind() const { return 0; } };
struct D : Base { virtual int Kind() const { return 1; } char pad[0x1c]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1 || sizeof(D) != 0x24) { std::printf("0090279b_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("0090279b_TEST PASS\n");
    return 0;
}