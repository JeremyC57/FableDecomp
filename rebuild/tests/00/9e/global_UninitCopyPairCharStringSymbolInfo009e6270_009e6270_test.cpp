// Links the row's object: std::__uninitialized_copy for the pairs of a name and its symbol. Expected: every pair is copied, member by member, into raw memory; the end of the copies is returned; a place 0 gets nothing.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; for (size_t i = 0; i < size; ++i) p[i] = (char)0xCD; return p;
    }
    std::exit(3); return 0;
}
static int Find(const void* p) { int at = (int)((const char*)p - g_arena); return at >= 0 && at < 4096 * 256 && at % 256 == 0 && g_slots[at / 256] > 0 ? at / 256 : -1; }
static bool Live(const void* p) { return Find(p) >= 0; }
static size_t Size(const void* p) { int i = Find(p); return i < 0 ? 0 : g_sizes[i]; }
extern "C" void __cdecl free(void* p)
{
    if (!p) return; int i = Find(p), k; CHECK(i >= 0); if (i < 0) return; std::memcpy(g_last, p, 256); int slots = g_slots[i]; for (k = 0; k < slots; ++k) g_slots[i + k] = 0; ++g_frees; std::memset(p, 0xDD, 256 * slots);
}
void* __cdecl operator new(size_t size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
void* __cdecl operator new[](size_t size) { return malloc(size); }
void __cdecl operator delete[](void* p) { free(p); }
static int LiveBlocks() { int n = 0; for (int i = 0; i < 4096; ++i) n += g_slots[i] > 0; return n; }
static void Reset() { g_mallocs = g_frees = 0; }
struct Str { unsigned long Id; };                                    // a string: a number while it lives
static int g_alive, g_copies; static bool Good(const Str* s) { return s->Id - 0x51000000u < 0x10000u; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
extern "C" void* __fastcall CopyString(Str* self, int, const Str* from) { CHECK(Good(from) && !Good(self)); self->Id = from->Id; ++g_alive; ++g_copies; return self; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
extern "C" void __fastcall EndString(Str* self) { CHECK(Good(self)); self->Id = 0xDEAD; --g_alive; }
struct Symbol { Str Key, File, Text; long Value; };                    // pair<CCharString, CSymbolMap::CSymbolInfo>
static void Fill(Symbol& s, int i) { s.Key.Id = 0x51000000u + 4 * i; s.File.Id = s.Key.Id + 1; s.Text.Id = s.Key.Id + 2; s.Value = 1000 - i; g_alive += 3; }
static bool Is(const Symbol& s, int i) { return s.Key.Id == 0x51000000u + 4 * i && s.File.Id == s.Key.Id + 1 && s.Text.Id == s.Key.Id + 2 && s.Value == 1000 - i; }
extern "C" Symbol* __fastcall Row(Symbol* first, Symbol* last, Symbol* result, const void* type);
#pragma comment(linker, "/alternatename:@Row@16=??$__uninitialized_copy@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@00ABU__false_type@0@@Z")
int main()
{
    static Symbol from[8], to[9]; int n, i; for (i = 0; i < 8; ++i) Fill(from[i], i);
    for (n = 0; n <= 8; ++n) {
        std::memset(to, 0x5A, sizeof to); g_copies = 0; CHECK(Row(from + (8 - n), from + 8, to, 0) == to + n); CHECK(g_copies == 3 * n);
        for (i = 0; i < 9; ++i) CHECK(i < n ? Is(to[i], 8 - n + i) : to[i].Key.Id == 0x5A5A5A5Au && to[i].Value == 0x5A5A5A5A); for (i = 0; i < 8; ++i) CHECK(Is(from[i], i));
    }
    g_copies = 0; CHECK(Row(from, from + 1, 0, 0) == (Symbol*)0 + 1); CHECK(g_copies == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009e6270_TEST PASS\n");
    return 0;
}
