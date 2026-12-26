// Behaviour test for 0x00C15420: PKCTRList<CSoundAtmosChannel>: through slot 1 the adapter's destructor runs, and the block is freed only when it is deleted. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CLandscapeBackgroundPatch_vectordeletingdestructor_00c15420.cpp"
static int g_nVisits = 0; static void* g_seen = 0; static void* g_freed = 0; static int g_nFreed = 0;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
class CSoundAtmosChannel { public: long w[3]; };
template <class T> void PKCTRItemAdapter<T>::Visit(void* item) { m_value->Visit(*static_cast<T**>(item)); }
typedef PKCTRItemAdapter<CSoundAtmosChannel> TAdapter;
struct SVisitor : public PKCTRItemVisitor<CSoundAtmosChannel> { virtual void Visit(CSoundAtmosChannel* item) { ++g_nVisits; g_seen = item; } };
static int Check()
{
    static CSoundAtmosChannel items[2]; static CSoundAtmosChannel* entries[2] = { &items[0], &items[1] }; static SVisitor visitor; static void* raw[3]; raw[2] = raw;
    TAdapter* adapter = new (raw) TAdapter(static_cast<PKCTRItemVisitor<CSoundAtmosChannel>*>(&visitor));
    void* own = raw[0]; CVtable_012b1c90* base = adapter; base->~CVtable_012b1c90(); if (raw[0] == own || g_nFreed || raw[2] != raw) return 1;
    base = new (raw) TAdapter(static_cast<PKCTRItemVisitor<CSoundAtmosChannel>*>(&visitor)); delete base; if (g_nFreed != 1 || g_freed != raw) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c15420 FAIL step %d\n", step); return 1; }
    std::printf("CLandscapeBackgroundPatch_00c15420_TEST PASS\n");
    return 0;
}
