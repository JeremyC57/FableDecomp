// Behaviour test for 0x00C15400: PKCTRList<CSoundAtmosChannel>: the adapter hands the visitor the item, not the container's entry. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/gapscan_sub00c15400_00c15400.cpp"
static int g_nVisits = 0; static void* g_seen = 0; static void* g_freed = 0; static int g_nFreed = 0;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
class CSoundAtmosChannel { public: long w[3]; };
typedef PKCTRItemAdapter<CSoundAtmosChannel> TAdapter;
struct SVisitor : public PKCTRItemVisitor<CSoundAtmosChannel> { virtual void Visit(CSoundAtmosChannel* item) { ++g_nVisits; g_seen = item; } };
static int Check()
{
    static CSoundAtmosChannel items[2]; static CSoundAtmosChannel* entries[2] = { &items[0], &items[1] }; static SVisitor visitor; static void* raw[3]; raw[2] = raw;
    TAdapter* adapter = new (raw) TAdapter(static_cast<PKCTRItemVisitor<CSoundAtmosChannel>*>(&visitor));
    adapter->TAdapter::Visit(&entries[1]); if (g_nVisits != 1 || g_seen != &items[1]) return 1;
    adapter->TAdapter::Visit(&entries[0]); if (g_nVisits != 2 || g_seen != &items[0] || g_nFreed) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c15400 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c15400\n");
    return 0;
}
