// Links the row's object: std::__copy for CCountedPointer<CCombatSequenceBase>: ranges of 0 to 6 pointers, also moved down inside one array. Expected: the targets hold the sources, the counts fit, an object that lost its last pointer is given back once, the result is the end of the target.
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
extern "C" void* __fastcall Row(const void* first, const void* last, void* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Row@20=??$__copy@PAV?$CCountedPointer@VCCombatSequenceBase@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCCombatSequenceBase@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")
struct Info { long Count; void (__fastcall* Destroy)(void*); void* Object; };
struct Pointer { void* Object; Info* Count; };
static int g_destroyed[16]; static char g_objects[16];
static void __fastcall Destroy(void* object) { int i = (char*)object - g_objects; CHECK(i >= 0 && i < 16); ++g_destroyed[i & 15]; }
static Pointer Make(int i) { Pointer p; p.Object = g_objects + i; p.Count = (Info*)::operator new(sizeof(Info)); p.Count->Count = 1; p.Count->Destroy = Destroy; p.Count->Object = p.Object; return p; }
int main()
{
    int n, i;
    for (n = -1; n < 7; ++n) {
        Pointer from[8], to[8]; std::memset(g_destroyed, 0, sizeof g_destroyed); for (i = 0; i < 8; ++i) { from[i] = Make(i); to[i] = Make(8 + i); }
        ++to[2].Count->Count; Pointer kept = to[2]; to[1].Object = 0; to[1].Count = 0; ++from[4].Count->Count; to[4] = from[4];               // a shared, an empty and an equal target
        CHECK(Row(from, from + n, to, 0, 0) == to + (n < 0 ? 0 : n));
        for (i = 0; i < 8; ++i) { bool done = i < n; if (done) { CHECK(to[i].Object == from[i].Object && to[i].Count == from[i].Count); CHECK(from[i].Count->Count == 2); } else if (i != 1 && i != 4) { CHECK(to[i].Object == g_objects + 8 + i); CHECK(from[i].Count->Count == 1); } CHECK(g_destroyed[8 + i] == (done && i != 1 && i != 2 && i != 4)); CHECK(g_destroyed[i] == 0); }
        CHECK(kept.Count->Count == (n > 2 ? 1 : 2));
    }
    Pointer row[5]; std::memset(g_destroyed, 0, sizeof g_destroyed); for (i = 0; i < 5; ++i) row[i] = Make(i);
    CHECK(Row(row + 1, row + 5, row, 0, 0) == row + 4); CHECK(g_destroyed[0] == 1);
    for (i = 0; i < 4; ++i) { CHECK(row[i].Object == g_objects + i + 1); CHECK(row[i].Count->Count == (i == 3 ? 2 : 1)); CHECK(g_destroyed[i + 1] == 0); }
    Pointer empty[2]; std::memset(empty, 0, sizeof empty); Pointer one = Make(7); CHECK(Row(empty, empty + 1, &one, 0, 0) == &one + 1); CHECK(one.Object == 0 && one.Count == 0); CHECK(g_destroyed[7] == 1);
    CHECK(g_bad == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006f1410_TEST PASS\n");
    return 0;
}
