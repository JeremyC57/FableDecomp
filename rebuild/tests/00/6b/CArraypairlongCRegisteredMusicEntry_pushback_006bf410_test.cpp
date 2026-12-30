// Behaviour test for 0x006BF410 std::vector<std::pair<long, CMusicManager::CRegisteredMusicEntry> >::push_back, linked with the row's object: with room the pair is built at the end; without it _M_insert_overflow gets the end, the value, a count of 1 and atEnd.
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
extern "C" SText* __fastcall CopyText(SText* self, void*, const SText& from) { ++g_live; self->Id = from.Id; return self; }
#pragma NAME("??0CWideString@@QAE@ABV0@@Z", "@CopyText@12")
extern "C" void __fastcall DestroyText(SText* self) { --g_live; self->Id = 0xdddddddd; }
#pragma NAME("??1CWideString@@QAE@XZ", "@DestroyText@4")
extern "C" void __fastcall InsertOverflow(SVector* self, void*, SPair* place, const SPair& value, const char&, unsigned int fill, bool atEnd) { if (self && atEnd) LOG('O', place, &value, fill); }
#pragma NAME("?_M_insert_overflow@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@IAEXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@ABU32@ABU__false_type@2@I_N@Z", "@InsertOverflow@28")
extern "C" void __fastcall PushBack(SVector* self, void*, const SPair& value);
#pragma NAME("@PushBack@12", "?push_back@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@QAEXABU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@2@@Z")

int main()
{
    static SPair a[5]; SPair value; SVector v; Put(value, 7, 77);
    for (int n = 0; n <= 4; ++n) for (int cap = n; cap <= 4; ++cap) {
        g_case = n * 10 + cap; g_calls = g_live = 0; int i; for (i = 0; i < 5; ++i) Put(a[i], i, 10 + i);
        v.Start = a; v.Finish = a + n; v.End = a + cap; PushBack(&v, 0, value);
        if (n == cap) CHECK(g_calls == 1 && IS(0, 'O', a + n, &value, 1) && v.Finish == a + n && g_live == 0);
        else CHECK(g_calls == 0 && v.Finish == a + n + 1 && Holds(a[n], 7, 77) && g_live == 2);
        for (i = 0; i < 5; ++i) if (i != n || n == cap) CHECK(Holds(a[i], i, 10 + i)); CHECK(v.Start == a && v.End == a + cap && Holds(value, 7, 77));
    }
    puts("006bf410_TEST PASS");
    return 0;
}
