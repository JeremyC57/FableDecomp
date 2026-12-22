#include <cstdio>
#include <cstdlib>
#include <new>
static int g_own = 0, g_base = 0, g_after = 0, g_freed = 0;
static void* g_block = 0;
void operator delete(void* p) { if (p == g_block) ++g_freed; }                             // counts only; main frees the memory
struct CBase { virtual void Visit() { ++g_after; } virtual ~CBase() { Call(this); ++g_base; } static void Call(CBase* object) { object->Visit(); } };
struct CDerived : public CBase { virtual void Visit() { ++g_own; } };                    // implicit destructor, as the class of this row
static CBase* Build(void* block)
{
    g_own = g_base = g_after = g_freed = 0; g_block = block;
    CBase* base = new (block) CDerived;
    CBase::Call(base);
    return base;
}
typedef void* (__fastcall* DeletingDestructor)(CBase* object, int unused, unsigned int flags);   // the thiscall slot, called by hand to see its result
int main()
{
    void* first = std::malloc(sizeof(CDerived)); void* second = std::malloc(sizeof(CDerived)); void* third = std::malloc(sizeof(CDerived));
    int failed = 0;

    CBase* base = Build(first);
    base->~CBase();                    // through the vtable, flags 0: destroyed, not freed
    if (g_own != 1 || g_after != 1 || g_base != 1 || g_freed != 0) { std::printf("00c242b0 FAIL no-free path\n"); failed = 1; }

    base = Build(second);
    delete base;                       // through the vtable, flags 1: destroyed and freed
    if (g_own != 1 || g_after != 1 || g_base != 1 || g_freed != 1) { std::printf("00c242b0 FAIL free path\n"); failed = 1; }

    for (unsigned int flags = 0; flags < 2; ++flags) {          // the slot returns the object, freed or not
        base = Build(third);
        void* result = (*reinterpret_cast<DeletingDestructor**>(base))[1](base, 0, flags);
        if (result != third || g_base != 1 || g_freed != (int)flags) { std::printf("00c242b0 FAIL result, flags %u\n", flags); failed = 1; }
    }

    std::free(first); std::free(second); std::free(third);
    if (failed) return 1;
    std::printf("CLandscapeBackgroundPatch_00c242b0_TEST PASS\n");
    return 0;
}
