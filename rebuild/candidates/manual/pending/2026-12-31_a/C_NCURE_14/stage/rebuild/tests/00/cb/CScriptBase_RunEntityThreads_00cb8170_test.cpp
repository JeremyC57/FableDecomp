// Links the row's object: CScriptBase::RunEntityThreads(). Every active entity script of a copy of the map at +0x8 gets its frame in order; the ones that ask to be dropped (UpdateSpawnedFunction gives true) leave the
// live map by their key, also when the frame itself has changed the map. The copy is freed. UpdateSpawnedFunction and the two STLport range helpers are bound here.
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
struct Pair { unsigned __int64 Key; void* Object; Count* Info; };
struct Base { unsigned long Head[2]; Pair *first, *last, *end; unsigned long After; };
static Base g_base; static int g_calls = 0, g_mask = 0, g_kill = -1, g_n = 0, g_things[8]; static Count g_counts[8];
static unsigned __int64 KeyOf(int i) { return ((unsigned __int64)(i / 2) << 32) + 0x7FFFFFFF + i; }                                              // the high words differ too
static void __fastcall NoGone(void*) { CHECK(!"a script is deleted"); }
extern "C" Pair* __fastcall CopyRange(const Pair* first, const Pair* last, Pair* to, const void*) { for (; first != last; ++first, ++to) { *to = *first; ++to->Info->Refs; } return to; }
extern "C" void __fastcall DestroyRange(Pair* first, Pair* last, const void*) { for (; first != last; ++first) { --first->Info->Refs; first->Info = 0; } }
extern "C" bool __fastcall Update(Base* self, int, int* what)
{
    int i = (int)(what - g_things), k; CHECK(self == &g_base && i == g_calls && g_counts[i].Refs >= 1); ++g_calls;
    if (g_kill >= 0 && i == 0) for (k = 0; k < self->last - self->first; ++k) if (self->first[k].Object == &g_things[g_kill]) { --g_counts[g_kill].Refs; std::memmove(self->first + k, self->first + k + 1, (char*)self->last - (char*)(self->first + k + 1)); --self->last; }
    return (g_mask >> i & 1) != 0;
}
extern "C" void __fastcall Row(Base* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?RunEntityThreads@CScriptBase@@IAEXXZ")
#pragma comment(linker, "/alternatename:?__uninitialized_copy@std@@YIPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@1@PBU21@0PAU21@ABU__false_type@1@@Z=@CopyRange@16")
#pragma comment(linker, "/alternatename:?__destroy_aux@std@@YIXPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@1@0ABU__false_type@1@@Z=@DestroyRange@12")
#pragma comment(linker, "/alternatename:?UpdateSpawnedFunction@CScriptBase@@IAE_NPAVCSpawnedFuncBase@@@Z=@Update@12")
int main()
{
    int i, k;
    for (g_n = 0; g_n <= 5; ++g_n) for (g_mask = 0; g_mask < (1 << g_n); ++g_mask) for (g_kill = -1; g_kill < g_n; ++g_kill) {
        NewHeap(); std::memset(&g_base, 0x5A, sizeof(g_base)); g_base.first = (Pair*)malloc(8 * 16); g_base.last = g_base.first + g_n; g_base.end = g_base.first + 8; g_calls = 0; Base was = g_base;
        for (i = 0; i < g_n; ++i) { Count c = { 1, NoGone, &g_things[i] }; g_counts[i] = c; g_base.first[i].Key = KeyOf(i); g_base.first[i].Object = &g_things[i]; g_base.first[i].Info = &g_counts[i]; }
        Row(&g_base, 0); CHECK(g_calls == g_n);
        for (i = k = 0; i < g_n; ++i) if (!(g_mask >> i & 1) && i != g_kill) { CHECK(k < g_base.last - g_base.first && g_base.first[k].Key == KeyOf(i) && g_base.first[k].Object == &g_things[i] && g_base.first[k].Info == &g_counts[i] && g_counts[i].Refs == 1); ++k; } else CHECK(g_counts[i].Refs == 0);
        CHECK(g_base.last == g_base.first + k && g_base.first == was.first && g_base.end == was.end && g_base.Head[0] == 0x5A5A5A5A && g_base.Head[1] == 0x5A5A5A5A && g_base.After == 0x5A5A5A5A && Live() == 1 && g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00cb8170_TEST PASS\n");
    return 0;
}
