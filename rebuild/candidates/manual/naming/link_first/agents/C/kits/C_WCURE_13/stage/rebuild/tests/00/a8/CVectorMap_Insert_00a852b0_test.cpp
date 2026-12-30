// Links the row's object: CVectorMap<unsigned __int64, list<C2DLineF> >::Insert(key, lines). The pair with lists of its own goes behind the last one (a full vector grows to twice its size and frees the old block), the others and
// the source stay, the map is marked as changed; no node is lost.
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
struct T { unsigned long Low, High; List Lines; long Pad; };                          // pair<unsigned __int64, list<C2DLineF> >
static T Make(int seed) { T e; e.Low = 0x80000000 + seed; e.High = 0x700 + seed; e.Lines = MakeList(seed); e.Pad = 0; return e; }
static bool Is(const T& e, int seed) { return e.Low == 0x80000000 + seed && e.High == 0x700u + seed && IsList(e.Lines, seed); }
static int Owned(const T& e) { return NodesOf(e.Lines); }
static void End(T& e) { EndList(e.Lines); }
struct Vec { T *first, *last, *end; };
static Vec Fill(int n, int cap) { Vec v; int i; v.first = cap ? (T*)malloc(cap * sizeof(T)) : 0; for (i = 0; i < n; ++i) v.first[i] = Make(i); v.last = v.first + n; v.end = v.first + cap; return v; }
static int Blocks(const Vec& v) { int n = v.first != 0; for (T* e = v.first; e != v.last; ++e) n += Owned(*e); return n; }
static bool Holds(const Vec& v, int n, int at, int add, int what)                     // elements 0 .. n - 1 with `add` copies of element `what` at place `at`
{
    int i; if (v.last - v.first != n + add) return false;
    for (i = 0; i < n + add; ++i) if (!Is(v.first[i], i < at ? i : i < at + add ? what : i - add)) return false; return true;
}
struct Map { Vec Data; unsigned char Sorted, Changed, Rest[2]; long After; };
extern "C" void __fastcall Row(Map* self, int, const unsigned long* key, const List* lines);
#pragma comment(linker, "/alternatename:@Row@16=?Insert@?$CVectorMap@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@@QAEXAB_KABV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@Z")
int main()
{
    int n, room, seed;
    for (n = 0; n < 6; ++n) for (room = 0; room < 3; ++room) for (seed = 6; seed < 11; ++seed) {
        NewHeap(); Map m; std::memset(&m, 0x5A, sizeof(m)); m.Data = Fill(n, n + room); Vec was = m.Data; List x = MakeList(seed); unsigned long key[2] = { 0x80000000 + seed, 0x700 + seed };
        Row(&m, 0, key, &x); CHECK(Holds(m.Data, n, n, 1, seed) && m.Changed == 1 && m.Sorted == 0x5A && m.Rest[0] == 0x5A && m.After == 0x5A5A5A5A && IsList(x, seed));
        if (room) CHECK(m.Data.first == was.first && m.Data.end == was.end); else CHECK(m.Data.end - m.Data.first == (n ? 2 * n : 1) && SizeOf(was.first) == 0);
        CHECK(g_wrong == 0 && Live() == Blocks(m.Data) + NodesOf(x));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a852b0_TEST PASS\n");
    return 0;
}
