// Behaviour test for 0x006BF500 CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Insert, linked with the row's object: a pair of the key and a copy of the entry goes to push_back, its strings are let go again, the map is marked unsorted.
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
extern "C" SText* __fastcall CopyText(SText* self, void*, const SText& from) { ++g_live; self->Id = from.Id; return self; }
#pragma NAME("??0CWideString@@QAE@ABV0@@Z", "@CopyText@12")
extern "C" void __fastcall DestroyText(SText* self) { --g_live; self->Id = 0xdddddddd; }
#pragma NAME("??1CWideString@@QAE@XZ", "@DestroyText@4")
extern "C" void __fastcall PushBack(SMap* self, void*, const SPair& value) { LOG('B', self, value.Key, value.Entry.Src.Id); g_pair = value; g_dirtyThen = self->Dirty; }
#pragma NAME("?push_back@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@@Z", "@PushBack@12")
extern "C" void __fastcall Insert(SMap* self, void*, const long& key, const SEntry& entry);
#pragma NAME("@Insert@16", "?Insert@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXABJABVCRegisteredMusicEntry@CMusicManager@@@Z")

int main()
{
    SMap map; SPair source; long key;
    for (int dirty = 0; dirty < 2; ++dirty) for (int tag = 1; tag < 4; ++tag) {
        g_case = tag; g_calls = g_live = 0; map.Start = map.Finish = map.End = 0; map.Compare = 3; map.Dirty = (char)dirty; Put(source, 5, tag); key = tag * 100;
        Insert(&map, 0, key, source.Entry);
        CHECK(g_calls == 1 && IS(0, 'B', &map, key, tag) && Holds(g_pair, key, tag) && g_live == 0 && g_dirtyThen == dirty && map.Dirty == 1 && map.Compare == 3 && Holds(source, 5, tag));
    }
    puts("006bf500_TEST PASS");
    return 0;
}
