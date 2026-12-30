// Links the row's object: CTCCombat::GetBlockingAnimationEntry: the creature gives the animations of "BLOCK_IDLE". Expected: one of them by the world's seed (which goes on), without any the animation of that name; the list and the name are given back.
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
extern "C" const void* __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetBlockingAnimationEntry@CTCCombat@@QBEABVCAnimationEntry@@XZ")
static char g_self[0x40], g_creature[4]; static long g_text; static void* g_name; static unsigned long g_seed, g_rolled; static int g_count, g_step, g_strings; static char g_entries[8], g_other;
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@Name@16")
extern "C" void* __fastcall Name(void* self, int, const char* text, long length) { CHECK(!std::strcmp(text, "BLOCK_IDLE") && length == -1); ++g_strings; g_name = self; return self; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropName@4")
extern "C" void __fastcall DropName(void* self) { CHECK(self == g_name); --g_strings; }
#pragma comment(linker, "/alternatename:?GetPossibleCombatAnimations@CThingCreatureBase@@QBE_NABVCCharString@@AAV?$vector@PBVCAnimationEntry@@V?$allocator@PBVCAnimationEntry@@@std@@@std@@@Z=@Possible@16")
extern "C" bool __fastcall Possible(const void* self, int, const void* name, void*** list)
{ CHECK(self == g_creature && name == g_name); CHECK(!list[0] && !list[1] && !list[2]); if (g_count >= 0) { list[0] = (void**)malloc(32); list[1] = list[0] + g_count; list[2] = list[0] + 8; for (int i = 0; i < 8; ++i) list[0][i] = g_entries + i; } ++g_step; return g_count > 0; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CTCBase@@IBEPAKXZ=@Seed@4")
extern "C" unsigned long* __fastcall Seed(const void* self) { CHECK(self == g_self); return &g_seed; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Ror@4")
extern "C" unsigned long __fastcall Ror(unsigned long value) { g_rolled = value; return value >> 13 | value << 19; }
#pragma comment(linker, "/alternatename:?GetAnimFromName@CThingCreatureBase@@QBEABVCAnimationEntry@@ABVCCharString@@J@Z=@ByName@16")
extern "C" const void* __fastcall ByName(const void* self, int, const void* name, long index) { CHECK(self == g_creature && name == g_name && index == 0); g_step += 10; return &g_other; }
int main()
{
    unsigned long seed; int i; At<void*>(g_self, 0x24) = g_creature;
    for (g_count = -1; g_count < 8; ++g_count) for (i = 0; i < 20; ++i) {
        seed = g_seed = 12345 * i + i * i * 777777; g_step = g_frees = 0; const void* got = Row(g_self); CHECK(g_strings == 0); CHECK(g_frees == (g_count >= 0)); Reset();
        if (g_count > 0) { unsigned long next = seed * 0x24A1 + 0x24DF; next = next >> 13 | next << 19; CHECK(got == g_entries + next % g_count); CHECK(g_seed == next); CHECK(g_step == 1); }
        else { CHECK(got == &g_other); CHECK(g_seed == seed); CHECK(g_step == 11); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00733690_TEST PASS\n");
    return 0;
}
