// Links the row's object: std::uninitialized_fill_n over CAttackHistoryCombo. n copies of one combo, the attacks through the copy constructor of their vector
// (0x004F9408, bound here), then the multiplier; the place behind the last copy is returned.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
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
struct Vec { char *first, *last, *end; };
struct Combo { Vec Attacks; float Multiplier; };                      // CAttackHistoryCombo, 16 bytes; an attack is a pair of two long
static void Make(Combo& c, int seed, int attacks)
{
    int i; c.Attacks.first = attacks ? (char*)malloc(attacks * 8) : 0; c.Attacks.last = c.Attacks.end = c.Attacks.first + attacks * 8; c.Multiplier = seed + 0.5f;
    for (i = 0; i < attacks * 2; ++i) ((long*)c.Attacks.first)[i] = seed * 100 + i;
}
static bool Is(const Combo& c, int seed, int attacks)
{
    int i; if (c.Multiplier != seed + 0.5f || c.Attacks.last != c.Attacks.first + attacks * 8 || (attacks && !IsBlock(c.Attacks.first, c.Attacks.end - c.Attacks.first))) return false;
    for (i = 0; i < attacks * 2; ++i) if (((long*)c.Attacks.first)[i] != seed * 100 + i) return false;
    return true;
}
static int g_copies = 0;
extern "C" Vec* __fastcall VecCopy(Vec* self, int, const Vec* other)  // 0x004F9408
{
    size_t bytes = other->last - other->first; ++g_copies; self->first = bytes ? (char*)malloc(bytes) : 0; std::memcpy(self->first, other->first, bytes);
    self->last = self->end = self->first + bytes; return self;
}
extern "C" Combo* __fastcall Row(Combo* first, unsigned int n, const Combo* value);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=??$uninitialized_fill_n@PAVCAttackHistoryCombo@@IV1@@std@@YIPAVCAttackHistoryCombo@@PAV1@IABV1@@Z")
#pragma comment(linker, "/alternatename:??0?$vector@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@QAE@ABV01@@Z=@VecCopy@12")
int main()
{
    Combo value, out[5]; int i, live;
    std::memset(out, 0xCD, sizeof(out)); Make(value, 7, 2); live = Live();
    CHECK(Row(out, 0, &value) == out && g_copies == 0);
    CHECK(Row(out, 4, &value) == out + 4 && g_copies == 4 && Live() == live + 4 && g_wrong == 0);
    for (i = 0; i < 4; ++i) CHECK(Is(out[i], 7, 2) && out[i].Attacks.first != value.Attacks.first);
    CHECK(Is(value, 7, 2) && out[4].Attacks.first == (char*)0xCDCDCDCD);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006dc670_TEST PASS\n");
    return 0;
}
