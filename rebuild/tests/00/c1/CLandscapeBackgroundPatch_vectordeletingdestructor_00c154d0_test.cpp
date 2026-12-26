// Behaviour test for 0x00C154D0: PKCTRList<CSoundAtmos>: through slot 1 the adapter's destructor runs, and the block is freed only when it is deleted. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CLandscapeBackgroundPatch_vectordeletingdestructor_00c154d0.cpp"
static int g_nVisits = 0; static void* g_seen = 0; static void* g_freed = 0; static int g_nFreed = 0;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
class CSoundAtmos { public: long w[3]; };
template <class T> void PKCTRItemAdapter<T>::Visit(void* item) { m_value->Visit(*static_cast<T**>(item)); }
typedef PKCTRItemAdapter<CSoundAtmos> TAdapter;
struct SVisitor : public PKCTRItemVisitor<CSoundAtmos> { virtual void Visit(CSoundAtmos* item) { ++g_nVisits; g_seen = item; } };
static int Check()
{
    static CSoundAtmos items[2]; static CSoundAtmos* entries[2] = { &items[0], &items[1] }; static SVisitor visitor; static void* raw[3]; raw[2] = raw;
    TAdapter* adapter = new (raw) TAdapter(static_cast<PKCTRItemVisitor<CSoundAtmos>*>(&visitor));
    void* own = raw[0]; CVtable_012b1c90* base = adapter; base->~CVtable_012b1c90(); if (raw[0] == own || g_nFreed || raw[2] != raw) return 1;
    base = new (raw) TAdapter(static_cast<PKCTRItemVisitor<CSoundAtmos>*>(&visitor)); delete base; if (g_nFreed != 1 || g_freed != raw) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c154d0 FAIL step %d\n", step); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c154d0_TEST PASS\n");
    return 0;
}
