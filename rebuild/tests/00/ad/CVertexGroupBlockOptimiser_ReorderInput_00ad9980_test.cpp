// Links the row's object: CVertexGroupBlockOptimiser::ReorderInput(solution). The input blocks are put into the order of the solution: for every solution block in turn the input blocks whose groups are all in it and that were not taken before; an input
// block that fits none is left out. The maps are bound here (a copy keeps its source's header), so are the assignment of the groups and the end of a row of blocks.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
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
struct Node { long Color; Node *Parent, *Left, *Right; unsigned long Key; long Value; }; struct Tree { Node* Header; unsigned long Count, Compare; }; struct Longs { unsigned long *first, *last, *end; }; struct Group { Longs Groups; Tree Index; }; struct Blocks { Group *first, *last, *end; };
static Node g_nodes[256]; static int g_n = 0, g_trees = 0;                                // g_trees: maps that are alive (a copy stands for its source: the header is the same)
extern "C" Tree* __fastcall TreeCopy(Tree* self, int, const Tree* other) { ++g_trees; CHECK(other->Compare == 0x77); *self = *other; return self; }
extern "C" Tree* __fastcall TreeAssign(Tree* self, int, const Tree* other) { CHECK(self->Compare == 0x77 && other->Compare == 0x77); *self = *other; return self; }
extern "C" void __fastcall TreeGone(Tree* self, int) { --g_trees; CHECK(self->Compare == 0x77); self->Compare = 0; }
extern "C" Longs* __fastcall LongsAssign(Longs* self, int, const Longs* other) { int n = (int)(other->last - other->first); if (self != other) { free(self->first); self->first = n ? (unsigned long*)malloc(4 * n) : 0; self->last = self->end = self->first + n; std::memcpy(self->first, other->first, 4 * n); } return self; }
extern "C" void __fastcall BlocksGone(Group* first, Group* last, const void*) { for (; first != last; ++first) { TreeGone(&first->Index, 0); free(first->Groups.first); } }
struct Optimiser { Blocks Input; unsigned long Rest[0x4C / 4]; };
extern "C" void __fastcall Row(Optimiser* self, int, const Blocks* solution);
#pragma comment(linker, "/alternatename:@Row@12=?ReorderInput@CVertexGroupBlockOptimiser@@QAEXABVCVertexGroupBlockList@@@Z")
#pragma comment(linker, "/alternatename:??0?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@ABV01@@Z=@TreeCopy@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAEAAV01@ABV01@@Z=@TreeAssign@12")
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@XZ=@TreeGone@8")
#pragma comment(linker, "/alternatename:??4?$vector@KV?$allocator@K@std@@@std@@QAEAAV01@ABV01@@Z=@LongsAssign@12")
#pragma comment(linker, "/alternatename:?__destroy_aux@std@@YIXPAVCVertexGroupBlock@@0ABU__false_type@1@@Z=@BlocksGone@12")
static void Fill(Group* b, unsigned long mask) { int i, n = 0; b->Groups.first = mask ? (unsigned long*)malloc(4 * 5) : 0; b->Index.Header = &g_nodes[g_n++]; Node *h = b->Index.Header, *p = h; h->Color = 0; h->Parent = 0; h->Left = h->Right = h; for (i = 0; i < 5; ++i) if (mask >> i & 1) { Node* x = &g_nodes[g_n++]; x->Color = 1; x->Key = i * 7; x->Value = n; x->Left = x->Right = 0; x->Parent = p; if (p == h) h->Parent = h->Left = x; else p->Right = x; h->Right = p = x; b->Groups.first[n++] = i * 7; } b->Groups.last = b->Groups.first + n; b->Groups.end = b->Groups.first + (mask ? 5 : 0); b->Index.Count = n; b->Index.Compare = 0x77; ++g_trees; }
static unsigned long Mask(const Group* b) { unsigned long m = 0; const unsigned long* p; for (p = b->Groups.first; p != b->Groups.last; ++p) { CHECK(*p % 7 == 0 && *p < 35); m |= 1 << (*p / 7); } return m; }
static Blocks List(const unsigned long* masks, int n, int room) { Blocks l; int i; l.first = n + room ? (Group*)malloc(sizeof(Group) * (n + room)) : 0; l.last = l.first + n; l.end = l.last + room; for (i = 0; i < n; ++i) Fill(&l.first[i], masks[i]); return l; }
static unsigned long g_seed = 1; static unsigned long Next() { g_seed = g_seed * 1103515245 + 12345; return g_seed >> 16 & 0x7FFF; }
int main()
{
    int run, n, m, i, j; unsigned long masks[9], wide[9]; Node* heads[9];
    for (run = 0; run < 900; ++run) {
        NewHeap(); g_n = g_trees = 0; n = run % 9; m = run / 9 % 5; for (i = 0; i < n; ++i) masks[i] = run % 2 ? Next() % 32 : Next() % 32 & Next(); for (i = 0; i < m; ++i) wide[i] = Next() % 32 | Next() % 32; if (m && run % 5 == 0) wide[m - 1] = 31;
        Optimiser o; std::memset(&o, 0x5A, sizeof(o)); o.Input = List(masks, n, run % 3); Blocks solution = List(wide, m, 0), was = solution; int own = 0; for (i = 0; i < m; ++i) own += solution.first[i].Groups.first != 0; for (i = 0; i < n; ++i) heads[i] = o.Input.first[i].Index.Header;
        int kept[9], k = 0; bool taken[9] = { false }; for (j = 0; j < m; ++j) for (i = 0; i < n; ++i) if (!taken[i] && (masks[i] & ~wide[j]) == 0) { taken[i] = true; kept[k++] = i; }
        Row(&o, 0, &solution); Blocks& list = o.Input; CHECK(list.last - list.first == k); int blocks = 0; for (i = 0; i < k; ++i) { CHECK(Mask(&list.first[i]) == masks[kept[i]] && list.first[i].Index.Header == heads[kept[i]] && list.first[i].Index.Compare == 0x77); blocks += list.first[i].Groups.first != 0; }
        CHECK(std::memcmp(&was, &solution, sizeof(was)) == 0); for (i = 0; i < m; ++i) CHECK(Mask(&solution.first[i]) == wide[i]); CHECK(g_wrong == 0 && g_trees == k + m && Live() == blocks + (list.first != 0) + own + (solution.first != 0)); for (i = 0; i < 0x4C / 4; ++i) CHECK(o.Rest[i] == 0x5A5A5A5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ad9980_TEST PASS\n");
    return 0;
}
