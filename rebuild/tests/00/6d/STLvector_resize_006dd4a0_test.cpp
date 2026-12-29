// Links the row's object: std::vector<CAttackHistoryCombo>::resize(size_type). Smaller: the combos behind the new end are destroyed; larger: empty combos go
// behind the last one, in the block or in a new one of size + max(size, added). The operators of the attack vector and _M_clear 0x004F963D are bound here.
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
extern "C" void __fastcall Row(Vec* self, int, unsigned int size);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?resize@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@QAEXI@Z")
#pragma comment(linker, "/alternatename:??0?$_Vector_base@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@QAE@IABV?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@1@@Z=@VecBase@16")
#pragma comment(linker, "/alternatename:??4?$vector@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=@VecAssign@12")
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@IAEXXZ=@Clear@8")
extern "C" Vec* __fastcall VecBase(Vec* self, int, unsigned int n, const void*)      // the constructor of _Vector_base
{ self->first = n ? (char*)malloc(n * 8) : 0; self->last = self->first; self->end = self->first + n * 8; return self; }
extern "C" Vec* __fastcall VecAssign(Vec* self, int, const Vec* other)
{
    size_t bytes = other->last - other->first; if (self->first) free(self->first); self->first = bytes ? (char*)malloc(bytes) : 0;
    std::memcpy(self->first, other->first, bytes); self->last = self->end = self->first + bytes; return self;
}
static int g_clears = 0;
extern "C" void __fastcall Clear(Vec* self, int)                      // 0x004F963D
{ Combo* c = (Combo*)self->first; ++g_clears; for (; c != (Combo*)self->last; ++c) if (c->Attacks.first) free(c->Attacks.first); if (self->first) free(self->first); }
void* operator new(size_t size) { return malloc(size); }
void operator delete(void* p) { free(p); }
int main()
{
    static const int attacks[5] = { 2, 0, 1, 3, 1 }; int size, room, n, i;
    for (size = 0; size <= 5; ++size) for (room = size; room <= size + 2; ++room) for (n = 0; n <= 8; ++n) {
        Vec v; Combo* old = room ? (Combo*)malloc(room * sizeof(Combo)) : 0; Combo* e; int kept = 0, block = room, before = Live() - (room != 0);
        for (i = 0; i < size; ++i) { Make(old[i], i + 1, attacks[i]); if (i < n) kept += attacks[i] != 0; }
        v.first = (char*)old; v.last = (char*)(old + size); v.end = (char*)(old + room); g_clears = 0;
        if (n > room) block = size + (size > n - size ? size : n - size);
        Row(&v, 0, n);
        e = (Combo*)v.first;
        CHECK(v.last == (char*)(e + n)); CHECK(v.end == (char*)(e + block)); CHECK((e != old) == (n > room)); CHECK(g_clears == (n > room)); CHECK(block == 0 || IsBlock(e, block * sizeof(Combo)));
        for (i = 0; i < n; ++i) if (i < size) CHECK(Is(e[i], i + 1, attacks[i])); else CHECK(e[i].Attacks.first == 0 && e[i].Attacks.last == 0 && e[i].Attacks.end == 0);
        CHECK(Live() == before + kept + (block != 0)); CHECK(g_wrong == 0);
        for (i = 0; i < n; ++i) if (e[i].Attacks.first) free(e[i].Attacks.first);
        if (e) free(e);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006dd4a0_TEST PASS\n");
    return 0;
}
