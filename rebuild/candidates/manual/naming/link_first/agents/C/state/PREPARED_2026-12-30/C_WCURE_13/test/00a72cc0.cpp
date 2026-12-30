// Links the row's object: std::vector<pair<long, C3DMeshVolume> >::_M_insert_overflow(place, value, tag, n, at_end). The new block has room for size + max(size, n) elements: the ones before the place, n copies of the value, the ones
// behind it (none at the end of the vector); the old elements are ended and their block is freed. No block is lost or freed twice.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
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
struct T { long Key; unsigned long Name; void* Volume; Count* Info; };                // pair<long, C3DMeshVolume>; the string is one word, the pointer two
static int g_strings = 0, g_gone = 0; static Count g_counts[32]; static void __fastcall Gone(void*) { ++g_gone; }
extern "C" unsigned long* __fastcall StringCopy(unsigned long* self, int, const unsigned long* other) { ++g_strings; CHECK((*other & 0xFF000000) == 0x77000000); *self = *other; return self; }
extern "C" void __fastcall StringGone(unsigned long* self, int) { --g_strings; CHECK((*self & 0xFF000000) == 0x77000000); *self = 0xDEAD; }
static T Make(int seed) { T e; int i = seed % 32; ++g_strings; e.Key = seed * 3 - 5; e.Name = 0x77000000 + seed; e.Volume = seed % 3 == 1 ? 0 : &g_counts[i]; e.Info = seed % 3 == 1 ? 0 : &g_counts[i]; g_counts[i].Gone = Gone; g_counts[i].Object = &g_counts[i]; if (e.Info) ++e.Info->Refs; return e; }
static bool Is(const T& e, int seed) { return e.Key == seed * 3 - 5 && e.Name == 0x77000000u + seed && e.Volume == (seed % 3 == 1 ? 0 : &g_counts[seed % 32]) && e.Info == (void*)e.Volume; }
static int Owned(const T&) { return 0; }
static void End(T& e) { --g_strings; if (e.Info) --e.Info->Refs; }
struct Vec { T *first, *last, *end; };
static Vec Fill(int n, int cap) { Vec v; int i; v.first = cap ? (T*)malloc(cap * sizeof(T)) : 0; for (i = 0; i < n; ++i) v.first[i] = Make(i); v.last = v.first + n; v.end = v.first + cap; return v; }
static int Blocks(const Vec& v) { int n = v.first != 0; for (T* e = v.first; e != v.last; ++e) n += Owned(*e); return n; }
static bool Holds(const Vec& v, int n, int at, int add, int what)                     // elements 0 .. n - 1 with `add` copies of element `what` at place `at`
{
    int i; if (v.last - v.first != n + add) return false;
    for (i = 0; i < n + add; ++i) if (!Is(v.first[i], i < at ? i : i < at + add ? what : i - add)) return false; return true;
}
extern "C" void __fastcall Row(Vec* self, int, T* place, const T* value, const void* tag, unsigned int n, int at_end);
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@U?$pair@JVC3DMeshVolume@@@std@@V?$allocator@U?$pair@JVC3DMeshVolume@@@std@@@2@@std@@IAEXPAU?$pair@JVC3DMeshVolume@@@2@ABU32@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
int main()
{
    int n, at, add, end, own;
    for (n = 0; n <= 5; ++n) for (at = 0; at <= n; ++at) for (add = 1; add < 8; ++add) for (end = 0; end < 2; ++end) for (own = -1; own < n; ++own) {
        if (end && at != n) continue;
        NewHeap(); std::memset(g_counts, 0, sizeof(g_counts)); g_strings = g_gone = 0; Vec v = Fill(n, n + 1), was = v; T x = Make(9); char tag = 0; Row(&v, 0, v.first + at, own < 0 ? &x : v.first + own, &tag, add, 0x7A00 + end);
        CHECK(Holds(v, n, at, add, own < 0 ? 9 : own) && v.end - v.first == n + (n > add ? n : add) && SizeOf(v.first) == (size_t)((char*)v.end - (char*)v.first));
        CHECK(Is(x, 9) && g_wrong == 0 && SizeOf(was.first) == 0 && Live() == Blocks(v) + Owned(x)); CHECK(g_strings == n + add + 1 && g_gone == 0); { int i, k; for (i = 0; i < 32; ++i) { long refs = x.Info == &g_counts[i]; for (k = 0; k < n + add; ++k) refs += v.first[k].Info == &g_counts[i]; CHECK(g_counts[i].Refs == refs); } }
    }
    NewHeap(); { Vec v = Fill(3, 3); T x = Make(9); char tag = 0; Row(&v, 0, v.first + 1, &x, &tag, 1, 1); CHECK(v.last - v.first == 2 && Is(v.first[0], 0) && Is(v.first[1], 9) && v.end - v.first == 6 && Live() == Blocks(v) + Owned(x)); }   // at_end: nothing behind the place is copied
    NewHeap(); { Vec v = { 0, 0, 0 }; T x = Make(9); char tag = 0; Row(&v, 0, 0, &x, &tag, 0, 1); CHECK(v.first == 0 && v.last == 0 && v.end == 0 && Live() == Owned(x)); }   // nothing to make: no block
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a72cc0_TEST PASS\n");
    return 0;
}
