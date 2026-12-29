// Links the row's object: std::vector<CSubtitledMessage::CCameraTag>::_M_insert_overflow. A new block for size + max(size, n) tags takes the tags before the position,
// n copies of the value and, unless atEnd, the tags behind it; the old block is freed.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
struct Block { char* at; size_t size; bool live; };                      // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
struct Tag { long Person, Position, Focus, FocusPosition, Zoom, View; };   // CSubtitledMessage::CCameraTag
struct Vec { char *first, *last, *end; };
extern "C" void __fastcall Row(Vec* self, int, Tag* position, const Tag* value, const void* type, unsigned int n, bool atEnd);
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@VCCameraTag@CSubtitledMessage@@V?$allocator@VCCameraTag@CSubtitledMessage@@@std@@@std@@IAEXPAVCCameraTag@CSubtitledMessage@@ABV34@ABU__false_type@2@I_N@Z")
static bool Is(const Tag& t, long seed) { const long* w = (const long*)&t; for (int i = 0; i < 6; ++i) if (w[i] != seed * 10 + i) return false; return true; }
static void Make(Tag& t, long seed) { long* w = (long*)&t; for (int i = 0; i < 6; ++i) w[i] = seed * 10 + i; }
int main()
{
    static const struct { int size, spare, at, n; bool atEnd; } cases[] = { { 3, 0, 1, 1, false }, { 3, 1, 2, 5, false }, { 4, 0, 4, 1, true }, { 4, 0, 0, 1, false }, { 0, 0, 0, 1, true }, { 3, 6, 1, 2, true }, { 2, 0, 1, 0, false } };
    int c, i; char type = 0; Tag value; Make(value, 900);
    for (c = 0; c < 7; ++c) {
        int size = cases[c].size, at = cases[c].at, n = cases[c].n, room = size + (size > n ? size : n), behind = cases[c].atEnd ? 0 : size - at, before = Live();
        Vec v = { 0, 0, 0 }; Tag* e = 0;
        if (size) { e = (Tag*)malloc((size + cases[c].spare) * sizeof(Tag)); v.first = (char*)e; v.last = (char*)(e + size); v.end = (char*)(e + size + cases[c].spare); }
        for (i = 0; i < size; ++i) Make(e[i], i);
        Row(&v, 0, e + at, &value, &type, n, cases[c].atEnd);
        e = (Tag*)v.first;
        CHECK(IsBlock(e, room * sizeof(Tag))); CHECK(v.last == (char*)(e + at + n + behind) && v.end == (char*)(e + room));
        for (i = 0; i < at; ++i) CHECK(Is(e[i], i));
        for (i = 0; i < n; ++i) CHECK(Is(e[at + i], 900));
        for (i = 0; i < behind; ++i) CHECK(Is(e[at + n + i], at + i));
        for (i = at + n + behind; i < room; ++i) CHECK(e[i].Person == (long)0xCDCDCDCD);
        CHECK(Live() == before + 1); CHECK(g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007196d0_TEST PASS\n");
    return 0;
}
