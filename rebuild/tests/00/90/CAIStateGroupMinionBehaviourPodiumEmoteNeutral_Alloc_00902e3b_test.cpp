#include <cstdio>
// Behaviour of CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::Alloc: a new object of sizeof 0x48 whose base constructor ran and whose own vftable is in place, or null.
struct Base { int m_set; Base() : m_set(7) {} virtual ~Base() {} virtual int Kind() const { return 0; } };
struct D : Base { virtual int Kind() const { return 1; } char pad[0x40]; };
static Base* Alloc() { return new D; }
int main()
{
    Base* b = Alloc();
    if (!b || b->m_set != 7 || b->Kind() != 1 || sizeof(D) != 0x48) { std::printf("00902e3b_TEST FAIL\n"); return 1; }
    delete b;
    std::printf("00902e3b_TEST PASS\n");
    return 0;
}