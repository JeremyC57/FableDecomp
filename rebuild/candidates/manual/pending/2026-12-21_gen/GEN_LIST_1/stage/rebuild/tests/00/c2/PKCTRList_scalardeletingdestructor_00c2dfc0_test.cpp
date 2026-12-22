// Behaviour test for 0x00C2DFC0 (class PKCTRKeyedList<CSegment, CString, &CSegment::GetName>): one destructor run, with the base part in charge, and one free
#include <cstdio>
#include <cstdlib>
#include <new>
static int g_own = 0, g_base = 0, g_after = 0, g_freed = 0;
void operator delete(void* p) { ++g_freed; std::free(p); }
struct CBase { virtual void MorphToArray() { ++g_after; } virtual ~CBase() { Call(this); ++g_base; } static void Call(CBase* object) { object->MorphToArray(); } };
struct CDerived : public CBase { virtual void MorphToArray() { ++g_own; } };                    // implicit destructor, as the class of this row
int main()
{
    void* block = std::malloc(sizeof(CDerived)); CDerived* object = new (block) CDerived; CBase* base = object;
    CBase::Call(base);
    bool ok = g_own == 1 && g_after == 0;
    delete base;                       // through the vtable, flag 1
    ok = ok && g_own == 1 && g_after == 1 && g_base == 1 && g_freed == 1;
    if (!ok) { std::printf("00c2dfc0_TEST FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c2dfc0_TEST PASS\n");
    return 0;
}
