// Behaviour test of 0x00B67EC0, CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority), run on the row's own object.
// Expected from the code of Fable.exe: a priority below 0 counts as 0. For each texture: a number beyond the priorities (+0x698) makes them number + 1 long with -1.0f, and the flags (+0x6A4) as long with 0
// (longer flags are cut). A texture whose priority is below 0 goes to the end of the used list (+0x68C) and takes the priority; else the lower priority stays. A full list gets a block for twice its size, one
// at least, and only then is the old block freed; there is never a malloc(0) or a free(0).
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
struct Words { long* First; long* Last; long* End; }; struct Floats { float* First; float* Last; float* End; }; struct Bytes { unsigned char* First; unsigned char* Last; unsigned char* End; };
struct Renderer { unsigned char Before[0x68C]; Words Used; Floats Priorities; Bytes Flags; unsigned char After[16]; };
extern "C" void __fastcall AddTextures(Renderer* self, int, const unsigned short* textures, long count, float priority);
#pragma comment(linker, "/alternatename:@AddTextures@20=?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z")
static Renderer g_renderer; static char g_heap[6000000]; static unsigned int g_top; static bool g_on; static int g_live, g_mallocs, g_frees, g_firsts; static unsigned int g_size;
static void* Take(unsigned int size) { char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) { Fail(__LINE__); g_top = 0; p = g_heap + 8; } *(long*)(p - 8) = 0x600D; memset(p, 0x5B, size); ++g_live; return p; }
static void Give(void* p) { CHECK(p && ((long*)p)[-2] == 0x600D); if (p) ((long*)p)[-2] = 0; --g_live; }
extern "C" void* __cdecl malloc(unsigned int size) { static char own[60000]; static unsigned int at; if (g_on) { CHECK(size && g_mallocs == g_frees + g_firsts); g_firsts += !g_renderer.Used.First; ++g_mallocs; g_size = size; return Take(size); } void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void* p) { if (g_on) { CHECK(p == g_renderer.Used.First && g_mallocs == g_frees + g_firsts + 1); ++g_frees; Give(p); } }
extern "C" void __fastcall FillFloats(Floats* self, int, float* position, unsigned int count, const float* value)
{
    CHECK(self == &g_renderer.Priorities && position == self->Last && count && *value == -1.0f); int n = self->Last - self->First; float* block = (float*)Take((n + count + 1) * 4); memcpy(block, self->First, n * 4); for (unsigned int i = 0; i < count; ++i) block[n + i] = *value;
    if (self->First) Give(self->First); self->First = block; self->Last = block + n + count; self->End = self->Last + 1;
}
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@MV?$allocator@M@std@@@std@@QAEXPAMIABM@Z=@FillFloats@20")
extern "C" void __fastcall FillBytes(Bytes* self, int, unsigned char* position, unsigned int count, const unsigned char* value)
{
    CHECK(self == &g_renderer.Flags && position == self->Last && *value == 0); int n = self->Last - self->First; unsigned char* block = (unsigned char*)Take(n + count + 5); memcpy(block, self->First, n); memset(block + n, *value, count);
    if (self->First) Give(self->First); self->First = block; self->Last = block + n + count; self->End = self->Last + 5;
}
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z=@FillBytes@20")
static unsigned int g_seed = 11;
static int Any(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7FFF) % n; }
enum { MOST = 41000 }; static long g_used[2000]; static int g_usedCount, g_room; static float g_priorities[MOST]; static int g_priorityCount; static unsigned char g_flags[MOST]; static int g_flagCount;   // the model
static void Flags(int count) { Give(g_renderer.Flags.First); g_renderer.Flags.First = (unsigned char*)Take(count); g_renderer.Flags.Last = g_renderer.Flags.End = g_renderer.Flags.First + count; for (int i = 0; i < count; ++i) g_flags[i] = g_renderer.Flags.First[i] = (unsigned char)(1 + Any(200)); g_flagCount = count; }
static void Run(const unsigned short* textures, long count, float priority)
{
    int i; float p = priority < 0.0f ? 0.0f : priority; int grown = 0;
    for (i = 0; i < count; ++i) {
        int t = textures[i]; if (t >= g_priorityCount) { while (g_priorityCount <= t) g_priorities[g_priorityCount++] = -1.0f; while (g_flagCount <= t) g_flags[g_flagCount++] = 0; g_flagCount = t + 1; }
        if (g_priorities[t] < 0.0f) { if (g_usedCount == g_room) { g_room += g_room ? g_room : 1; ++grown; } g_used[g_usedCount++] = t; g_priorities[t] = p; } else if (g_priorities[t] > p) g_priorities[t] = p;
    }
    bool none = !g_renderer.Used.First; g_mallocs = g_frees = g_firsts = 0; g_on = true; char* level = (char*)_alloca(16); AddTextures(&g_renderer, 0, textures, count, priority); int moved = level - (char*)_alloca(16); g_on = false;
    CHECK(moved == 16 && g_mallocs == grown && g_frees == grown - (none && grown ? 1 : 0)); CHECK(!grown || g_size == (unsigned int)g_room * 4);
    Renderer* r = &g_renderer; CHECK(r->Used.Last - r->Used.First == g_usedCount && r->Used.End - r->Used.First == g_room && !memcmp(r->Used.First, g_used, g_usedCount * 4));
    CHECK(r->Priorities.Last - r->Priorities.First == g_priorityCount && !memcmp(r->Priorities.First, g_priorities, g_priorityCount * 4)); CHECK(r->Flags.Last - r->Flags.First == g_flagCount && !memcmp(r->Flags.First, g_flags, g_flagCount));
    for (i = 0; i < 0x68C; ++i) CHECK(r->Before[i] == 0x5A); for (i = 0; i < 16; ++i) CHECK(r->After[i] == 0x5A); CHECK(g_live == (r->Used.First != 0) + (r->Priorities.First != 0) + (r->Flags.First != 0));
}
int main()
{
    int i, round; unsigned short textures[64]; float priority;
    for (round = 0; round < 60; ++round) {
        memset(&g_renderer, 0x5A, sizeof g_renderer); memset(&g_renderer.Used, 0, 36); g_top = 0; g_live = 0; g_usedCount = g_room = g_priorityCount = g_flagCount = 0; int range = 1 + Any(60);
        for (int call = 0; call < 8; ++call) {
            int count = Any(20); for (i = 0; i < count; ++i) textures[i] = (unsigned short)Any(range); priority = (float)(Any(2000) - 400) / 16.0f; if (Any(9) == 0) priority = -0.0f;
            if (g_flagCount && Any(4) == 0) { Flags(1 + Any(80)); range += Any(30); }
            Run(textures, count, priority);
            if (Any(3) == 0) for (i = 0; i < g_priorityCount; ++i) if (Any(2)) g_priorities[i] = g_renderer.Priorities.First[i] = -1.0f;   // a new frame for some
        }
    }
    Run(textures, 0, 1.0f); Run(textures, -3, 1.0f); textures[0] = 40000; textures[1] = 3; textures[2] = 40000; Run(textures, 3, 2.5f); CHECK(g_used[g_usedCount - 1] != 3 || g_usedCount > 1);
    long bits = 0x7FC00001; memcpy(&priority, &bits, 4); textures[0] = 40001; Run(textures, 1, priority); Run(textures, 1, 1.0f);   // a priority that is no number stays as it is
    printf(g_fails ? "00b67ec0_TEST FAIL\n" : "00b67ec0_TEST PASS\n"); return g_fails ? 1 : 0;
}
