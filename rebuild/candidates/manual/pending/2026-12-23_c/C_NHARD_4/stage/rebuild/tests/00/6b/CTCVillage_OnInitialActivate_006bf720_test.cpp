// Behaviour test for 0x006BF720 CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Update, linked with the row's object: std::sort over all elements with the comparator of the map, then the mark goes; without the mark nothing is done.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SText { long Id; };                                               // CWideString: the test keeps a number in it
struct SEntry { SText Src, Dst; float Gain, Offset; char Cache; char Pad[3]; };       // CMusicManager::CRegisteredMusicEntry
struct SPair { long Key; SEntry Entry; };                               // 0x18 bytes
struct SVector { SPair* Start; SPair* Finish; SPair* End; };
static int g_live;                                                      // strings alive
static void Put(SPair& p, long key, long tag) { p.Key = key; p.Entry.Src.Id = tag; p.Entry.Dst.Id = ~tag; p.Entry.Gain = (float)tag; p.Entry.Offset = -(float)tag; p.Entry.Cache = (char)(tag & 1); }
static bool Holds(const SPair& p, long key, long tag) { return p.Key == key && p.Entry.Src.Id == tag && p.Entry.Dst.Id == ~tag && p.Entry.Gain == (float)tag && p.Entry.Offset == -(float)tag && p.Entry.Cache == (tag & 1); }
struct SMap { SPair* Start; SPair* Finish; SPair* End; char Compare, Dirty, Pad[2]; };      // CVectorMap: the vector, the comparator, the mark of unsorted elements +0x0d
static SPair g_pair; static char g_dirtyThen;
static SMap* g_map;
extern "C" void __fastcall Sort(SPair* first, SPair* last, int compare) { LOG('S', first, last, compare & 0xff); g_dirtyThen = g_map ? g_map->Dirty : 0; }
#pragma NAME("??$sort@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z", "@Sort@12")
#pragma NAME("?sort@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@1@0V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z", "@Sort@12")
extern "C" void __fastcall SortMap(SMap* self);
#pragma NAME("@SortMap@4", "?Update@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXXZ")

int main()
{
    static SPair a[4]; SMap map; g_map = &map;
    for (int n = 0; n < 4; ++n) for (int dirty = 0; dirty < 2; ++dirty) {
        g_case = n * 10 + dirty; g_calls = 0; map.Start = a; map.Finish = a + n; map.End = a + 4; map.Compare = 0x35; map.Dirty = (char)dirty; map.Pad[0] = 0x77;
        SortMap(&map);
        if (!dirty) CHECK(g_calls == 0); else CHECK(g_calls == 1 && IS(0, 'S', a, a + n, 0x35) && g_dirtyThen == dirty);      // the mark is taken off after the sort
        CHECK(map.Dirty == 0 && map.Compare == 0x35 && map.Pad[0] == 0x77 && map.Start == a && map.Finish == a + n && map.End == a + 4);
    }
    puts("PASS_006bf720");
    return 0;
}
