// Links the row's object: std::__uninitialized_fill_n(first, n, value, tag) for CNavQuadTree::CNavigationLayer: n copies in raw storage with blocks of their own (three vectors, the lines of every list), the end comes
// back; behind it nothing is written. A place at address 0 takes no copy.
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
struct Line { float X0, Y0, X1, Y1; };
static Line LineOf(int seed, int i) { Line l = { (float)seed, (float)i, seed + 0.5f, -1.0f - i }; return l; }
static bool SameLine(const Line& a, const Line& b) { return std::memcmp(&a, &b, 16) == 0; }
static int Len(int seed) { return (seed * 7 + 3) % 5; }                             // lengths of the inner containers, 0 too
struct Node { Node *Next, *Prev; Line Value; };
struct List { Node* Head; };                                                         // std::list<C2DLineF>: the ring's own node, 0x18 bytes, then one node per line
static List MakeList(int seed) { List l; int i; l.Head = (Node*)malloc(0x18); l.Head->Next = l.Head->Prev = l.Head; for (i = 0; i < Len(seed); ++i) { Node* n = (Node*)malloc(0x18); n->Value = LineOf(seed, i); n->Next = l.Head; n->Prev = l.Head->Prev; n->Prev->Next = n; l.Head->Prev = n; } return l; }
static bool IsList(const List& l, int seed)
{
    int i = 0; if (SizeOf(l.Head) != 0x18) return false;
    for (Node *n = l.Head->Next, *p = l.Head; ; p = n, n = n->Next, ++i) { if (n->Prev != p) return false; if (n == l.Head) return i == Len(seed); if (i == Len(seed) || SizeOf(n) != 0x18 || !SameLine(n->Value, LineOf(seed, i))) return false; }
}
static int NodesOf(const List& l) { int k = 1; for (Node* n = l.Head->Next; n != l.Head; n = n->Next) ++k; return k; }
static void EndList(List& l) { Node* n = l.Head->Next; while (n != l.Head) { Node* x = n->Next; free(n); n = x; } free(l.Head); }
struct Pair { unsigned long Low, High; List Lines; long Pad; };
struct T { void **Nodes, **NodesLast, **NodesEnd; List *Lists, *ListsLast, *ListsEnd; Pair *Pairs, *PairsLast, *PairsEnd; unsigned char Compare, Dirty, Rest[2]; };   // CNavQuadTree::CNavigationLayer
static T Make(int seed)
{
    T e; int i, a = Len(seed + 1), b = Len(seed + 2), c = Len(seed + 4); e.Nodes = a ? (void**)malloc(a * 4) : 0; e.NodesLast = e.NodesEnd = e.Nodes + a; for (i = 0; i < a; ++i) e.Nodes[i] = (void*)(seed * 100 + i);
    e.Lists = b ? (List*)malloc(b * 4) : 0; e.ListsLast = e.ListsEnd = e.Lists + b; for (i = 0; i < b; ++i) e.Lists[i] = MakeList(seed + i);
    e.Pairs = c ? (Pair*)malloc(c * 16) : 0; e.PairsLast = e.PairsEnd = e.Pairs + c; for (i = 0; i < c; ++i) { e.Pairs[i].Low = 0x90000000 + seed + i; e.Pairs[i].High = seed * 2 + i; e.Pairs[i].Lines = MakeList(seed + i + 1); e.Pairs[i].Pad = 0; }
    e.Compare = 0; e.Dirty = (unsigned char)(0x21 + seed); e.Rest[0] = e.Rest[1] = 0; return e;
}
static bool Is(const T& e, int seed)
{
    int i, a = Len(seed + 1), b = Len(seed + 2), c = Len(seed + 4); if (e.NodesLast - e.Nodes != a || e.ListsLast - e.Lists != b || e.PairsLast - e.Pairs != c || e.Dirty != 0x21 + seed) return false;
    if ((a && SizeOf(e.Nodes) != a * 4u) || (b && SizeOf(e.Lists) != b * 4u) || (c && SizeOf(e.Pairs) != c * 16u) || e.NodesEnd != e.NodesLast || e.ListsEnd != e.ListsLast || e.PairsEnd != e.PairsLast) return false;
    for (i = 0; i < a; ++i) if (e.Nodes[i] != (void*)(seed * 100 + i)) return false; for (i = 0; i < b; ++i) if (!IsList(e.Lists[i], seed + i)) return false;
    for (i = 0; i < c; ++i) if (e.Pairs[i].Low != 0x90000000u + seed + i || e.Pairs[i].High != (unsigned)(seed * 2 + i) || !IsList(e.Pairs[i].Lines, seed + i + 1)) return false; return true;
}
static int Owned(const T& e) { int k = (e.Nodes != 0) + (e.Lists != 0) + (e.Pairs != 0); for (List* l = e.Lists; l != e.ListsLast; ++l) k += NodesOf(*l); for (Pair* p = e.Pairs; p != e.PairsLast; ++p) k += NodesOf(p->Lines); return k; }
extern "C" T* __fastcall Row(T* first, unsigned int n, const T* value, const void* tag);
#pragma comment(linker, "/alternatename:@Row@16=??$__uninitialized_fill_n@PAVCNavigationLayer@CNavQuadTree@@IV12@@std@@YIPAVCNavigationLayer@CNavQuadTree@@PAV12@IABV12@ABU__false_type@0@@Z")
int main()
{
    int n, seed, i; char tag = 0; static T mem[7];
    for (n = 0; n <= 5; ++n) for (seed = 0; seed < 8; ++seed) {
        NewHeap(); std::memset(mem, 0x5A, sizeof(mem)); T x = Make(seed); int one = Owned(x); CHECK(Row(mem + 1, n, &x, &tag) == mem + 1 + n);
        for (i = 0; i < n; ++i) CHECK(Is(mem[1 + i], seed) && Owned(mem[1 + i]) == one); CHECK(Is(x, seed) && g_wrong == 0 && Live() == one * (n + 1));
        for (i = 0; i < (int)sizeof(T); ++i) CHECK(((unsigned char*)mem)[i] == 0x5A && ((unsigned char*)(mem + 1 + n))[i] == 0x5A);
    }
    NewHeap(); { T x = Make(3); int one = Live(); CHECK(Row(0, 1, &x, &tag) == (T*)sizeof(T)); CHECK(Live() == one); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a85560_TEST PASS\n");
    return 0;
}
