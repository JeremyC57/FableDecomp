// Behaviour test for 0x00C2ABB0: the scalar deleting destructor runs the destructor once and frees the object once
#include <cstdio>
#include <cstdlib>
#include <new>
static int g_visits = 0, g_base = 0, g_freed = 0;
void operator delete(void* p) { ++g_freed; std::free(p); }
struct CVisitorBase { virtual void Visit() { } virtual ~CVisitorBase() { Visit(); ++g_base; } };   // after the derived part is gone the base's own Visit runs (the base vtable is stored)
struct CSoundResourceUpdateVisitor : public CVisitorBase { virtual void Visit() { ++g_visits; } };
int main()
{
    void* block = std::malloc(sizeof(CSoundResourceUpdateVisitor));
    CSoundResourceUpdateVisitor* visitor = new (block) CSoundResourceUpdateVisitor;
    CVisitorBase* base = visitor; base->Visit();
    bool ok = g_visits == 1;
    delete base;                       // through slot 1, flag 1
    ok = ok && g_visits == 1 && g_base == 1 && g_freed == 1;
    if (!ok) { std::printf("00c2abb0_TEST FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c2abb0_TEST PASS\n");
    return 0;
}
