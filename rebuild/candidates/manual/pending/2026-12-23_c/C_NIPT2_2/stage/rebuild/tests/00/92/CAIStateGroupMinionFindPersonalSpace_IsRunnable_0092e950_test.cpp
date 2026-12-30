// Links the row's object: CAIStateGroup_MinionFindPersonalSpace::IsRunnable(). When the creature itself passes IsSpaceInvader, the creatures in the box round its place (its whole numbers, the personal space on every side) are searched, itself left out; the first one that passes too
// becomes the target (+14). The found list is freed. The search 00725F10 stands in the row's object; the test puts its own in its place.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
typedef unsigned char Byte;
enum { ROOM = 0x4000, STEP = 0x400 };
static double g_align[ROOM / 8]; static Byte* const g_mem = (Byte*)g_align;       // every object of the test, STEP bytes each; both tellings start from the same bytes
static Byte g_first[ROOM], g_after[ROOM];
static char g_logs[2][20000], *g_log = g_logs[0]; static int g_said = 0, g_temps = 0, g_live = 0; static void* g_temp[256];
static unsigned long g_random = 1, g_replies = 1;
static int Any(int n) { g_random = g_random * 1103515245 + 12345; return (int)((g_random >> 16) % (unsigned)n); }          // the state of a case
static int Reply(int n) { g_replies = g_replies * 1103515245 + 12345; return (int)((g_replies >> 16) % (unsigned)n); }     // the answers of the functions the row calls
static Byte* At(int object) { return g_mem + object * STEP; }
#define W(p, at) (*(long*)((Byte*)(p) + (at)))
#define B(p, at) (*((Byte*)(p) + (at)))
#define F(p, at) (*(float*)((Byte*)(p) + (at)))
static const char* Val(long v)                                                     // a place in an object, a live temporary, or the number itself
{
    static char text[8][32]; static int k = 0; char* t = text[k++ % 8]; Byte* p = (Byte*)v; int i;
    for (i = g_temps; i-- > 0;) if (g_temp[i] == p) { std::sprintf(t, "temporary %d", i); return t; }
    if (p >= g_mem && p < g_mem + ROOM) std::sprintf(t, "object %d+%x", (p - g_mem) / STEP, (p - g_mem) % STEP); else if (v > -0x10000 && v < 0x20000) std::sprintf(t, "%ld", v); else if ((unsigned long)v >= 0x02000000) std::sprintf(t, "%lx", v); else std::strcpy(t, "elsewhere");   // small addresses: stack and program
    return t;
}
static void Say(const char* form, ...) { va_list v; va_start(v, form); if (g_said < 19000) g_said += std::vsprintf(g_log + g_said, form, v); va_end(v); }
// CBaseIntelligentPointer: its four functions; the test keeps the item itself at +4
struct Ptr { const void* Table; void* Item; };
extern "C" void __fastcall PtrMake(Ptr* p) { if (g_temps < 256) g_temp[g_temps++] = p; ++g_live; p->Table = 0; p->Item = (void*)0x5A5A5A5A; Say("make %s\n", Val((long)p)); }
extern "C" void __fastcall PtrSet(Ptr* p, int, void* item) { Say("set %s to %s\n", Val((long)p), Val((long)item)); if (g_log == g_logs[0] && !p->Table) Say("the temporary has no table\n"); p->Item = item; }
extern "C" void* __fastcall PtrGet(const Ptr* p) { Say("get %s\n", Val((long)p)); return p->Item; }
extern "C" void __fastcall PtrEnd(Ptr* p) { int i; Say("end %s\n", Val((long)p)); for (i = g_temps; i-- > 0;) if (g_temp[i] == p) { g_temp[i] = 0; break; } --g_live; p->Item = (void*)0x5A5A5A5A; }
extern "C" Ptr* __fastcall PtrFrom(Ptr* p, int, void* item) { PtrMake(p); p->Table = p; PtrSet(p, 0, item); return p; }      // the constructor from an item
static void PtrGone(Ptr* p)                                                         // a pointer that came by value: the function that got it ends it
{
    int i, at = -1; for (i = 0; i < g_temps; ++i) if (g_temp[i] == p) at = i;
    if (at < 0) for (i = 0; i < g_temps; ++i) if (g_temp[i] && ((Ptr*)g_temp[i])->Item == p->Item) at = i;
    PtrEnd(at < 0 ? p : (Ptr*)g_temp[at]);
}
static Ptr Copy(void* item, Ptr* t) { PtrMake(t); PtrSet(t, 0, item); return *t; }        // a pointer made for a parameter
static void Assign(void* member, void* item) { Ptr t; PtrMake(&t); PtrSet(&t, 0, item); PtrSet((Ptr*)member, 0, PtrGet(&t)); PtrEnd(&t); }      // member = item
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PtrMake@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@PtrSet@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PtrGet@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PtrEnd@4")
static void Brain() { W(At(0), 4) = (long)At(1); W(At(1), 0x18) = (long)At(2); }          // the state group, its brain (+4), the creature (+18)
static Byte* Me() { return (Byte*)W(W(At(0), 4), 0x18); }
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_early[65536]; static size_t g_used = 0, g_early_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_early + g_early_used; g_early_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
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
static int g_found;
extern "C" long __fastcall IsInvader(long self, int, long a1) { Say("IsInvader %s %s\n", Val(self), Val(a1)); return ((Reply(3)) != 0) | 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsSpaceInvader@CAIStateGroup_MinionFindPersonalSpace@@ABE_NABVCThingCreatureBase@@@Z=@IsInvader@12")
extern "C" long __fastcall PeekPos(long self) { Say("PeekPos %s\n", Val(self)); return (long)(self + 0x100); }
#pragma comment(linker, "/alternatename:?PeekPos@CThingPhysical@@QBEABVC3DVector@@XZ=@PeekPos@4")
extern "C" float __fastcall GetRadius() { Say("GetRadius \n"); return (float)(Reply(20) * 0.3f); }
#pragma comment(linker, "/alternatename:?GetPersonalSpaceRadius@CThingCreatureBase@@SIMXZ=@GetRadius@0")
extern "C" long __fastcall GetPos(long self) { Say("GetPos %s\n", Val(self)); return (long)(self + 0x100); }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
extern "C" long __fastcall GetWorld(long self) { Say("GetWorld %s\n", Val(self)); return (long)(At(5)); }
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
extern "C" void __fastcall Search(void* self, int, const long* box, void** but, void*** list)
{
    int i, n = Reply(6); Say("search by %s in %ld %ld %ld %ld without %s; %d %d %d\n", Val((long)self), box[0], box[1], box[2], box[3], Val((long)*but), !list[0], !list[1], !list[2]); if (!n) return;
    list[0] = (void**)malloc(4 * n); for (i = 0; i < n; ++i) list[0][i] = At(8 + i); list[1] = list[2] = list[0] + n;
}
extern "C" void __cdecl RealSearch();
#pragma comment(linker, "/alternatename:_RealSearch=??$GetAllThingsInRoughArea@VCThingCreatureBase@@V?$vector@PAVCThingCreatureBase@@V?$allocator@PAVCThingCreatureBase@@@std@@@std@@VCThingFilter_IsNot@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABVCThingFilter_IsNot@@AAV?$vector@PAVCThingCreatureBase@@V?$allocator@PAVCThingCreatureBase@@@std@@@std@@@Z")
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
static void Jump(void* from, void* to) { unsigned long old; Byte* p = (Byte*)from; VirtualProtect(p, 5, 0x40, &old); p[0] = 0xE9; *(long*)(p + 1) = (Byte*)to - p - 5; }
static void Patches()                                                                  // these stand in the row's object; the test puts a jump to its own at their start
{
    static bool done = false; if (done) return; done = true;
    Jump(RealSearch, Search);
}
extern "C" Byte __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?IsRunnable@CAIStateGroup_MinionFindPersonalSpace@@UAE_NXZ")
static void Setup() { int i; Patches(); Brain(); W(At(5), 0x20) = (long)At(6); for (i = 0; i < 3; ++i) F(At(2), 0x100 + 4 * i) = (Any(400) - 200) * 0.37f; }
static long Own() { long r; NewHeap(); r = Row(At(0)); CHECK(Live() == 0 && g_wrong == 0); return r; }
static long Told()
{
    long s = (long)At(0), box[4], x, y, r; float* pos; void *me = Me(), **list[3] = { 0, 0, 0 }, **p; if (!(Byte)IsInvader(s, 0, (long)me)) return 0;
    PeekPos((long)me); float radius = GetRadius(); pos = (float*)GetPos((long)me); x = (long)pos[0]; y = (long)pos[1]; r = (long)radius; box[0] = x - r; box[1] = y - r; box[2] = x + r; box[3] = y + r;
    Search((void*)W(GetWorld(s), 0x20), 0, box, &me, list); for (p = list[0]; p != list[1]; ++p) if ((Byte)IsInvader(s, 0, (long)*p)) { Assign(At(0) + 0x14, *p); return 1; } return 0;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsNot@@QBE_NABVCThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=_Never")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_g_nothing")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_g_nothing")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_g_nothing")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_g_nothing")
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_g_nothing")
enum { CASES = 150 }; static int g_seen = 0, g_least = 1 << 30;
static Byte g_dirt; static void Dirt(int fill) { Byte room[0x800]; std::memset(room, fill, sizeof room); g_dirt = room[fill]; }      // a pattern on the stack below, where the row's frame will stand
int main()
{
    int seed, i, answers[4] = { 0, 0, 0, 0 };
    for (seed = 1; seed <= CASES; ++seed) {
        g_random = seed * 0x9E3779B1u; for (i = 0; i < ROOM; ++i) g_mem[i] = (Byte)(Any(255) + 1);
        Setup(); std::memcpy(g_first, g_mem, ROOM); long result[2]; int live[2], said[2];
        for (i = 0; i < 2; ++i) {
            std::memcpy(g_mem, g_first, ROOM); g_log = g_logs[i]; g_said = g_temps = g_live = 0; g_log[0] = 0; g_replies = seed * 0x85EBCA6Bu;
            if (i) result[1] = Told(); else { Dirt(seed % 2 ? 0x5A : 0xC3); __try { result[0] = Own(); } __except (1) { std::printf("case %d: the row crashed\nFAIL\n", seed); return 1; } std::memcpy(g_after, g_mem, ROOM); }
            live[i] = g_live; said[i] = g_said;
        }
        if (std::strcmp(g_logs[0], g_logs[1]) || said[0] != said[1]) { std::printf("case %d: other calls\n-- row\n%s-- told\n%s", seed, g_logs[0], g_logs[1]); ++g_bad; }
        for (i = 0; i < ROOM; ++i) if (g_after[i] != g_mem[i]) { std::printf("case %d: object %d+%x other byte\n", seed, i / STEP, i % STEP); ++g_bad; break; }
        if (result[0] != result[1] || live[0] != live[1]) { std::printf("case %d: answer %ld, wanted %ld; live pointers %d, wanted %d\n", seed, result[0], result[1], live[0], live[1]); ++g_bad; }
        if (g_bad) break; ++answers[result[1] & 3]; if (g_seen < g_said) g_seen = g_said; if (g_least > g_said) g_least = g_said;
    }
    CHECK(answers[1] > 1 && answers[0] > 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0092e950_TEST PASS\n");
    return 0;
}
