// Behaviour test for 0x00C153F0: PKCTRList<CSoundAtmosChannel>: the adapter's destructor leaves the table of its base behind and touches nothing else. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CBase_CBase_00c153f0.cpp"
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
    void* own = raw[0]; adapter->TAdapter::~TAdapter(); if (raw[0] == own || raw[0] == 0 || raw[1] != &visitor || raw[2] != raw || g_nFreed) return 1;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c153f0 FAIL step %d\n", step); return 1; }
    std::printf("PASS_00c153f0\n");
    return 0;
}
