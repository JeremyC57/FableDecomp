#include <cstdio>
#include <cstdlib>
#include <new>
static int g_own = 0, g_base = 0, g_after = 0, g_freed = 0;
void operator delete(void* p) { ++g_freed; std::free(p); }
struct CBase { virtual void Visit() { ++g_after; } virtual ~CBase() { Call(this); ++g_base; } static void Call(CBase* object) { object->Visit(); } };
struct CDerived : public CBase { virtual void Visit() { ++g_own; } };                    // implicit destructor, as the class of this row
int main()
{
    void* block = std::malloc(sizeof(CDerived)); CDerived* object = new (block) CDerived; CBase* base = object;
    CBase::Call(base);
    bool ok = g_own == 1 && g_after == 0;
    object->~CDerived();
    ok = ok && g_own == 1 && g_after == 1 && g_base == 1 && g_freed == 0;
    std::free(block);
    if (!ok) { std::printf("00c22df0_TEST FAIL\n"); return 1; }
    std::printf("PASS_00c22df0\n");
    return 0;
}
