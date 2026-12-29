// Links the row's object: std::vector<CIVCountedPointer<C3DAnimationTransitionState> >::~vector. Every state loses one reference and is deleted through slot 1 of its table when
// it was the last one; then the block is freed.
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
struct State { void** Table; long References; int Deleted; };
struct Vec { State **first, **last, **end; };
extern "C" void __fastcall Row(Vec* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=??1?$vector@V?$CIVCountedPointer@VC3DAnimationTransitionState@@@@V?$allocator@V?$CIVCountedPointer@VC3DAnimationTransitionState@@@@@std@@@std@@QAE@XZ")
extern "C" void __fastcall DeleteState(State* self, int) { CHECK(self->References == 0); ++self->Deleted; }
extern "C" void __fastcall Wrong(State*, int) { CHECK(!"slot"); }
void* operator new(size_t size) { return malloc(size); }
void operator delete(void* p) { free(p); }
static void* g_table[4] = { (void*)Wrong, (void*)DeleteState, (void*)Wrong, (void*)Wrong };
int main()
{
    int n, before = Live();
    for (n = 0; n <= 4; ++n) {
        State a = { g_table, 1, 0 }, b = { g_table, 3, 0 }, c = { g_table, 2, 0 }; State* items[4]; Vec v; int i;
        items[0] = &a; items[1] = &b; items[2] = 0; items[3] = &c;
        v.first = (State**)malloc(5 * sizeof(State*)); for (i = 0; i < n; ++i) v.first[i] = items[i]; v.last = v.first + n; v.end = v.first + 5;
        Row(&v, 0);
        CHECK(a.References == (n < 1) && a.Deleted == (n >= 1) && b.References == 3 - (n >= 2) && b.Deleted == 0 && c.References == 2 - (n >= 4) && c.Deleted == 0); CHECK(Live() == before && g_wrong == 0);
    }
    { Vec v = { 0, 0, 0 }; Row(&v, 0); CHECK(Live() == before && g_wrong == 0); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00711760_TEST PASS\n");
    return 0;
}
