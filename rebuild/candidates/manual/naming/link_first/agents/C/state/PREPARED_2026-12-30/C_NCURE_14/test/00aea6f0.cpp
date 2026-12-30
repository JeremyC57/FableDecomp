// Links the row's object: CVectorMap<long, CCountedPointer<CParticleEmitter> >::Insert. The pair goes behind the last one (a full vector grows to twice its size), its count block
// gets one user more, the map is marked as changed. __destroy_aux is bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; };
struct Pointer { void* Object; Count* Info; };
struct Pair { long Key; void* Object; Count* Info; };
struct Map { Pair *first, *last, *end; unsigned char Sorted, Changed, Rest[2]; long After; };
static int g_gone = 0; static void* g_what = 0; static void __fastcall Gone(void* object) { ++g_gone; g_what = object; }
extern "C" void __fastcall Row(Map* self, int, const long* key, const Pointer* value);
extern "C" void __fastcall DestroyRange(Pair* first, Pair* last, const void*) { for (; first != last; ++first) if (first->Info) --first->Info->Refs; }
#pragma comment(linker, "/alternatename:@Row@16=?Insert@?$CVectorMap@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@@QAEXABJABV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@Z")
#pragma comment(linker, "/alternatename:?__destroy_aux@std@@YIXPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@1@0ABU__false_type@1@@Z=@DestroyRange@12")
int main()
{
    int n, cap, i, k;
    for (n = 0; n < 6; ++n) for (cap = n; cap < n + 2; ++cap) for (k = 0; k < 2; ++k) {
        NewHeap(); Count c[8]; Map m; std::memset(&m, 0x5A, sizeof(m)); long key = 70 + n; Pointer v; g_gone = 0;
        m.first = cap ? (Pair*)malloc(cap * 12) : 0; m.last = m.first + n; m.end = m.first + cap; Pair* was = m.first;
        for (i = 0; i < 8; ++i) { c[i].Refs = 1; c[i].Gone = Gone; c[i].Object = &c[i]; }
        for (i = 0; i < n; ++i) { m.first[i].Key = i * 5; m.first[i].Object = &c[i]; m.first[i].Info = i == 1 ? 0 : &c[i]; }
        v.Object = &c[7]; v.Info = k ? &c[7] : 0;
        Row(&m, 0, &key, &v);
        CHECK(m.last == m.first + n + 1 && m.Changed == 1 && m.Sorted == 0x5A && m.Rest[0] == 0x5A && m.After == 0x5A5A5A5A);
        CHECK(m.first[n].Key == 70 + n && m.first[n].Object == &c[7] && m.first[n].Info == v.Info && c[7].Refs == 1 + k);
        for (i = 0; i < n; ++i) CHECK(m.first[i].Key == i * 5 && m.first[i].Object == &c[i] && m.first[i].Info == (i == 1 ? 0 : &c[i]) && c[i].Refs == 1);
        if (cap > n) CHECK(m.first == was && m.end == was + cap); else CHECK(m.first != was && m.end == m.first + (n ? 2 * n : 1) && SizeOf(m.first) == (size_t)((char*)m.end - (char*)m.first));
        CHECK(Live() == 1 && g_wrong == 0 && g_gone == 0);
    }
    {   // a place at address 0 takes no pair: the pair made for the call is the only user of the block and frees it
        NewHeap(); Map m; long key = 1; Pointer v; Count* c = (Count*)malloc(12); c->Refs = 0; c->Gone = Gone; c->Object = &key; v.Object = &key; v.Info = c;
        m.first = m.last = 0; m.end = (Pair*)120; m.Changed = 0; Row(&m, 0, &key, &v); CHECK(m.last == (Pair*)12 && g_gone == 1 && g_what == &key && Live() == 0 && g_wrong == 0 && m.Changed == 1);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00aea6f0_TEST PASS\n");
    return 0;
}
