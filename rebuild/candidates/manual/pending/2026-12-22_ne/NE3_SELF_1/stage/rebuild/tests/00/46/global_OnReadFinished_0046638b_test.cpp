// Behaviour of std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_clear 0x0046638B: every element of [start, finish) is destroyed once, in order, through its class table; then the block is freed when there is one.
#include <stdio.h>
#include <new>
static int g_destroy_hits = 0, g_free_hits = 0, g_free_hook = 0, g_destroyed_before_free = -1;   // the CRT frees its own blocks before main: count only the frees under test
static void* g_destroyed[8]; static void* g_freed = 0;
namespace NSpeechGainManager {
class CDialogueLayerDef { public:                           // the retail size (0x40), class table at +0
    virtual ~CDialogueLayerDef() { g_destroyed[g_destroy_hits++ & 7] = this; }
    long Data[15];
};
}
typedef NSpeechGainManager::CDialogueLayerDef CLayer;
struct Access;
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    T* Start; T* Finish; T* End;
protected:
    void _M_clear();                    // only declared: the row's object defines it
    friend struct ::Access;
};
}
struct Access { static void Clear(std::vector<CLayer>& v) { v._M_clear(); } };
extern "C" void __cdecl free(void* p)
{
    if (!g_free_hook) return;
    g_free_hits++; g_freed = p; g_destroyed_before_free = g_destroy_hits;
}

int main(void)
{
    static double storage[3 * 0x40 / sizeof(double)]; CLayer* defs = (CLayer*)storage;
    if (sizeof(CLayer) != 0x40) { printf("FAIL_0046638b size\n"); return 1; }
    for (int i = 0; i < 3; ++i) new (&defs[i]) CLayer;
    g_free_hook = 1;   // from here on free() is the hooked MSVCR71 free (0x00BFEA14)

    // three elements: all destroyed in order, then the block is freed once
    std::vector<CLayer> a;
    a.Start = defs; a.Finish = defs + 3; a.End = defs + 3;
    Access::Clear(a);
    if (g_destroy_hits != 3 || g_destroyed[0] != &defs[0] || g_destroyed[1] != &defs[1] || g_destroyed[2] != &defs[2]) { printf("FAIL_0046638b destroy\n"); return 1; }
    if (g_free_hits != 1 || g_freed != defs || g_destroyed_before_free != 3) { printf("FAIL_0046638b free\n"); return 1; }

    // a block without elements: nothing is destroyed, the block is freed
    std::vector<CLayer> b;
    b.Start = defs; b.Finish = defs; b.End = defs + 3;
    Access::Clear(b);
    if (g_destroy_hits != 3 || g_free_hits != 2) { printf("FAIL_0046638b empty\n"); return 1; }

    // no block: nothing is destroyed, nothing is freed
    std::vector<CLayer> c;
    c.Start = 0; c.Finish = 0; c.End = 0;
    Access::Clear(c);
    if (g_destroy_hits != 3 || g_free_hits != 2) { printf("FAIL_0046638b none\n"); return 1; }

    printf("OK_0046638b\n");
    return 0;
}
