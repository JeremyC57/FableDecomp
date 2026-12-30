// Links the row's object: GetClosestAttackersToPos(attackers, pos, outer, inner). Expected: both lists are emptied and filled anew with the creatures whose combat type prefers the outer ring, and the others; then each list is sorted by the distance from pos.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The comparison of the game gives back the nearer creature, never 0, and list::sort takes every answer but 0 for "comes first": with it each list ends in the reverse of its order. With an answer of 0 for "not nearer" the lists end in the order of the distance.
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
struct Node { long Color; Node *Parent, *Left, *Right; unsigned __int64 Id; char* Thing; }; struct Tree { Node* Header; long Count; };
struct Link { Link *Next, *Prev; char* Thing; };
static char g_things[10][0x20], g_manager; static Node g_nodes[10], g_header; static int g_skew, g_asked; static float g_far[10]; static bool g_never0; static const float g_pos[3] = { 1.5f, -2.0f, 7.0f };
class CThingCreatureBase { };
class CThingCompare_Nearest {                                        // the callee is a template: its name is spelled by the compiler
public:
    float X, Y, Z;
    template <class T> T* operator()(T* a, T* b) const;
};
template <class T> T* CThingCompare_Nearest::operator()(T* a, T* b) const
{
    CHECK(X == g_pos[0] && Y == g_pos[1] && Z == g_pos[2]); bool nearer = g_far[((char*)a - g_things[0]) / 0x20] < g_far[((char*)b - g_things[0]) / 0x20]; return nearer ? a : g_never0 ? b : 0;
}
template const CThingCreatureBase* CThingCompare_Nearest::operator()(const CThingCreatureBase*, const CThingCreatureBase*) const;
#pragma comment(linker, "/alternatename:?GetCombatManager@CThingCreatureBase@@QBEABVCCombatManager@@XZ=@Manager@4")
extern "C" void* __fastcall Manager(void* self) { CHECK(((char*)self - g_things[0]) % 0x20 == 0); return &g_manager; }
static char g_types[2][0x80];
#pragma comment(linker, "/alternatename:?GetCombatTypeDef@CThingCreatureBase@@QBEABVCCombatTypeDef@@XZ=@TypeOf@4")
extern "C" void* __fastcall TypeOf(char* self) { ++g_asked; return g_types[(int)self[4]]; }
extern "C" void __fastcall Row(const Tree* attackers, const float* pos, Link** outer, Link** inner);
#pragma comment(linker, "/alternatename:@Row@16=?GetClosestAttackersToPos@?A0x23d54357@@YIXABV?$map@_KPAVCThingCreatureBase@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KPAVCThingCreatureBase@@@std@@@3@@std@@ABVC3DVector@@AAV?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@3@2@Z")
static int Skew(int n) { return g_skew == 0 ? n / 2 : g_skew == 1 ? 0 : g_skew == 2 ? n - 1 : (n * 7 + 3) % n; }
static Node* Build(int first, int last, Node* up) { if (first >= last) return 0; int m = first + Skew(last - first); Node* n = &g_nodes[m]; n->Color = 1; n->Id = m; n->Thing = g_things[m]; n->Parent = up; n->Left = Build(first, m, n); n->Right = Build(m + 1, last, n); return n; }
static Link* NewList(int old) { Link* h = (Link*)malloc(sizeof(Link)); h->Next = h->Prev = h; while (old--) { Link* l = (Link*)malloc(sizeof(Link)); l->Thing = 0; l->Prev = h; l->Next = h->Next; h->Next->Prev = l; h->Next = l; } return h; }
static void Check(Link* h, int kind, int n)
{
    int want[10], k = 0, i, j; for (i = 0; i < n; ++i) if (g_things[i][4] == kind) want[k++] = i;
    if (g_never0) for (i = 0; i < k / 2; ++i) { j = want[i]; want[i] = want[k - 1 - i]; want[k - 1 - i] = j; } else for (i = 1; i < k; ++i) for (j = i; j > 0 && g_far[want[j]] < g_far[want[j - 1]]; --j) { int t = want[j]; want[j] = want[j - 1]; want[j - 1] = t; }
    Link *l = h->Next, *prev = h; for (i = 0; i < k; ++i) { CHECK(l != h && l->Prev == prev && Size(l) == 12); CHECK(l->Thing == g_things[want[i]]); if (l == h) return; prev = l; l = l->Next; } CHECK(l == h && h->Prev == prev);
    for (l = h->Next; l != h;) { prev = l; l = l->Next; free(prev); } free(h);
}
int main()
{
    int n, bits, start = LiveBlocks(), round; g_types[0][0x68] = 0; g_types[1][0x68] = 1; std::memset(&g_header, 0, sizeof g_header);
    for (round = 0; round < 2; ++round) for (n = 0; n <= 10; ++n) for (bits = 0; bits < 1024; bits += 31) {
        g_never0 = round == 0; g_skew = bits % 4; for (int i = 0; i < 10; ++i) { g_things[i][4] = (char)(bits >> i & 1); g_far[i] = (float)((i * 7 + bits) % 5); }
        g_header.Parent = Build(0, n, &g_header); g_header.Left = n ? g_nodes : &g_header; g_header.Right = n ? g_nodes + n - 1 : &g_header; Tree tree = { &g_header, n }; Link *outer = NewList(bits % 3), *inner = NewList(n % 3); g_asked = 0;
        Row(&tree, g_pos, &outer, &inner); CHECK(g_asked == n); Check(outer, 1, n); Check(inner, 0, n); CHECK(LiveBlocks() == start);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006eba60_TEST PASS\n");
    return 0;
}
