// Takes in the unit of the row (0080B4F0) and calls std::sort. The comparison is a draw of the world's random numbers, here a list of heads and tails; the same function told with places in a list has to make the same draws and to leave the same list.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
#include "../src/compiled/00/80/global_SortSElement80080b4f0_0080b4f0.cpp"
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
extern "C" void __fastcall PtrMake(Ptr* p) { ++g_live; p->Table = 0; p->Item = (void*)0x5A5A5A5A; }
extern "C" void __fastcall PtrSet(Ptr* p, int, void* item) { p->Item = item; }
extern "C" void* __fastcall PtrGet(const Ptr* p) { return p->Item; }
extern "C" void __fastcall PtrEnd(Ptr* p) { --g_live; p->Item = (void*)0x5A5A5A5A; }
extern "C" Ptr* __fastcall MoveBack(Ptr* first, Ptr* last, Ptr* to, const void* tag, int* none) { while (last != first) { --to; --last; to->Item = last->Item; } return to; }
#pragma comment(linker, "/alternatename:?__copy_backward@std@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV2@00ABUrandom_access_iterator_tag@1@PAH@Z=@MoveBack@20")
extern "C" void* g_game[2]; void* g_game[2];
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
static int g_heads;                                                                   // of 8 draws so many are heads: the comparison says true
extern "C" long __fastcall Turn(long a0) { Say("Turn %s\n", Val(a0)); return (long)(Reply(8) < g_heads ? 6 : 7); }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
typedef CIntelligentPointer<CThing> P; typedef CDoNotUseBinaryPredicate Coin;
static P* Real(int i) { return (P*)At(8) + i; }                                          // the list, with room on both sides: the comparison is a draw, so a search may leave it
static void*& It(int i) { return ((Ptr*)At(8))[i].Item; }
static void Deal(int heads) { int i; g_heads = heads; g_game[0] = At(0) - 0x1613c; for (i = -480; i < 1000; ++i) It(i) = At(1) + (i + 480) % 1000; }
// the same functions of STLport told with plain numbers of places; Heads() is the comparison
static bool Heads() { long* seed = (long*)At(0); *seed = *seed * 0x24a1 + 0x24df; *seed = Turn(*seed); return !(*seed & 1); }
static int Median(int a, int b, int c) { if (Heads()) return Heads() ? b : Heads() ? c : a; return Heads() ? a : Heads() ? c : b; }
static int Split(int first, int last) { void* t; for (;;) { while (Heads()) ++first; --last; while (Heads()) --last; if (first >= last) return first; t = It(first); It(first) = It(last); It(last) = t; ++first; } }
static void Push(int first, int hole, int top, void* item) { int parent = (hole - 1) / 2; while (hole > top && Heads()) { It(first + hole) = It(first + parent); hole = parent; parent = (hole - 1) / 2; } It(first + hole) = item; }
static void Adjust(int first, int hole, int size, void* item)
{
    int top = hole, child = 2 * hole + 2; while (child < size) { if (Heads()) --child; It(first + hole) = It(first + child); hole = child; child = 2 * child + 2; }
    if (child == size) { It(first + hole) = It(first + child - 1); hole = child - 1; } Push(first, hole, top, item);
}
static void Make(int first, int last) { int size = last - first, parent; for (parent = (size - 2) / 2; size > 1 && parent >= 0; --parent) Adjust(first, parent, size, It(first + parent)); }
static void Pop(int first, int last, int to, void* item) { It(to) = It(first); Adjust(first, 0, last - first, item); }
static void Unheap(int first, int last) { for (; last - first > 1; --last) Pop(first, last - 1, last - 1, It(last - 1)); }
static void Part(int first, int middle, int last) { int i; Make(first, middle); for (i = middle; i < last; ++i) if (Heads()) Pop(first, middle, i, It(i)); Unheap(first, middle); }
static void Loop(int first, int last, int depth)
{
    int cut; while (last - first > 16) { if (!depth) { Part(first, last, last); return; } --depth; Median(first, first + (last - first) / 2, last - 1); cut = Split(first, last); Loop(cut, last, depth); last = cut; }
}
static void Slide(int last, void* item) { int next = last - 1; while (Heads()) { It(last) = It(next); last = next; --next; } It(last) = item; }
static void Insert(int first, int last, void* item) { int i; if (Heads()) { for (i = last; i > first; --i) It(i) = It(i - 1); It(first) = item; } else Slide(last, item); }
static void InsertAll(int first, int last) { int i; if (first == last) return; for (i = first + 1; i != last; ++i) Insert(first, i, It(i)); }
static void SlideAll(int first, int last) { int i; for (i = first; i != last; ++i) Slide(i, It(i)); }
static void Sort(int first, int last)
{
    int depth = 0, n; if (first == last) return; for (n = last - first; n > 1; n /= 2) ++depth; Loop(first, last, 2 * depth);
    if (last - first > 16) { InsertAll(first, first + 16); SlideAll(first + 16, last); } else InsertAll(first, last);
}
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PtrMake@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@PtrSet@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PtrGet@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PtrEnd@4")
static int g_n, g_k, g_m;
static void Setup() { Deal(1 + Any(6)); g_n = Any(60); g_k = 0; g_m = 0; }
static long Own() { std::sort(Real(3), Real(3 + g_n), Coin()); return 0; }
static long Told() { Sort(3, 3 + g_n); return 0; }
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Never")
enum { CASES = 300 }; static int g_seen = 0, g_least = 1 << 30;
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
    CHECK(g_seen > g_least);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0080b4f0_TEST PASS\n");
    return 0;
}
