// Links the row's object: NGameText::CGroupEntry, the scalar deleting destructor. Expected: the entry lets go of its bank (the last owner destroys it), gives its block back and ends as a CResource; bit 0 of the flag gives back the entry itself; the entry is returned.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees; static bool g_full;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_full) return 0; int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; std::memset(p, 0xCD, 256 * need); return p;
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
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GCGroupEntry@NGameText@@UAEPAXI@Z")
struct Count { long Refs; void (__fastcall* Destroy)(void*); void* What; };
static int g_destroyed, g_ended; static void *g_self, *g_what;
extern "C" void __fastcall Destroy(void* what) { ++g_destroyed; CHECK(what == g_what); CHECK(g_ended == 0); }
#pragma comment(linker, "/alternatename:??1CResource@@UAE@XZ=@EndResource@4")
extern "C" void __fastcall EndResource(void* self) { ++g_ended; CHECK(self == g_self); CHECK(At<void*>(self, 0x28) == 0 && At<void*>(self, 0x2C) == 0); CHECK(At<long>(self, 0x18) == 0x33333333 && At<long>(self, 0x20) == 0x33333333 && At<long>(self, 0x24) == 0x33333333); }
int main()
{
    int flags, refs, block, start = LiveBlocks(); char what;
    for (flags = 0; flags < 8; ++flags) for (refs = 0; refs < 4; ++refs) for (block = 0; block < 2; ++block) {
        char* entry = (char*)malloc(0x30); std::memset(entry, 0x33, 0x30); g_self = entry; g_what = &what; void* mine = block ? malloc(5) : 0; Count* count = 0;
        if (refs) { count = (Count*)malloc(sizeof(Count)); count->Refs = refs; count->Destroy = Destroy; count->What = &what; }
        At<void*>(entry, 0x1C) = mine; At<void*>(entry, 0x28) = refs ? &what : 0; At<void*>(entry, 0x2C) = count; g_destroyed = g_ended = 0;
        CHECK(Row(entry, 0, flags) == entry); CHECK(g_ended == 1); CHECK(g_destroyed == (refs == 1)); if (refs > 1) { CHECK(Live(count) && count->Refs == refs - 1); free(count); }
        CHECK(Live(entry) == !(flags & 1)); if (!(flags & 1)) free(entry); CHECK(LiveBlocks() == start);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_009cae40_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
#pragma comment(linker, "/alternatename:??0CResource@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CanAbortResourceLoad@CResource@@UBE_NJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDebugMemoryInUse@CResource@@UBEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetUnloadableMemory@CResource@@UBEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsResourceLoaded@CResource@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnResourceLoadAborted@CResource@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnResourceLoaded@CResource@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ResetDebugMemoryInUse@CResource@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SetResourceSize@CResource@@QAEXK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Sizeof@CBankFileAsyncData@@QBEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UnloadResource@CGroupEntry@NGameText@@UAE_NXZ=_Unexpected")
