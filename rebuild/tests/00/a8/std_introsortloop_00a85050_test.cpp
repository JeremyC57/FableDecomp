// Behaviour test for 0x00A85050, std::__introsort_loop over pairs of a 64-bit number and a list of lines: parts of more than 16 are split around the middle one of three, whose copy has a list of its own; at depth 0 the rest is sorted. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
struct Line { float F[4]; }; struct Link { Link *Next, *Previous; Line Value; }; typedef unsigned __int64 Number;
static Link* NewList(Number key) { Link* h = (Link*)malloc(0x18); h->Next = h->Previous = h; int n = (int)(key % 4); for (int i = 0; i < n; ++i) { Link* x = (Link*)malloc(0x18); for (int k = 0; k < 4; ++k) x->Value.F[k] = (float)((int)(key % 1000) + i * 4 + k); x->Next = h; x->Previous = h->Previous; h->Previous->Next = x; h->Previous = x; } return h; }
static bool IsList(const Link* h, Number key) { int n = 0; if (SizeOf(h) != 0x18) return false; for (const Link* x = h->Next; x != h; x = x->Next, ++n) { if (SizeOf(x) != 0x18 || x->Previous->Next != x || n > 3) return false; for (int k = 0; k < 4; ++k) if (x->Value.F[k] != (float)((int)(key % 1000) + n * 4 + k)) return false; } return n == (int)(key % 4); }
static void EndList(Link* h) { for (Link* x = h->Next; x != h;) { Link* n = x->Next; free(x); x = n; } free(h); }
class C2DLineF; template<class K, class V> class CKeyPairCompareLess { };
namespace std { template<class T> class allocator; template<class T, class A> class list { public: Link* Head; ~list() { EndList(Head); } }; template<class A, class B> struct pair { A first; B second; };
template<class I, class T, class C> void __fastcall __partial_sort(I first, I middle, I last, T*, C); template<class I, class T, class C> I __fastcall __unguarded_partition(I first, I last, T pivot, C); }
typedef std::list<C2DLineF, std::allocator<C2DLineF> > List; typedef std::pair<Number, List> Item; typedef CKeyPairCompareLess<Number, List> Order;
static int g_sorts, g_splits, g_live; static Item *g_first, *g_last; static void Swap(Item* a, Item* b) { char t[16]; memcpy(t, a, 16); memcpy(a, b, 16); memcpy(b, t, 16); }
namespace std { template<> void __fastcall __partial_sort(Item* first, Item* middle, Item* last, Item* tag, Order) { ++g_sorts; CHECK(first >= g_first && middle == last && last <= g_last && last - first > 16 && !tag); for (Item* i = first; i < last; ++i) for (Item* j = i; j > first && j->first < j[-1].first; --j) Swap(j, j - 1); }
template<> Item* __fastcall __unguarded_partition(Item* first, Item* last, Item pivot, Order) { ++g_splits; CHECK(first >= g_first && last <= g_last && last - first > 16); Number a = first->first, b = first[(last - first) / 2].first, c = last[-1].first, m = a < b ? b < c ? b : a < c ? c : a : a < c ? a : b < c ? c : b;
    CHECK(pivot.first == m && IsList(pivot.second.Head, m)); for (Item* i = first; i < last; ++i) CHECK(pivot.second.Head != i->second.Head);
    for (;;) { while (first->first < m) ++first; --last; while (m < last->first) --last; if (!(first < last)) return first; Swap(first, last); ++first; } } }
extern "C" void __fastcall Function(Item* first, Item* last, Item* tag, int depth, Order);
#pragma comment(linker, "/alternatename:@Function@20=??$__introsort_loop@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@U12@HV?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@std@@YIXPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@00HV?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@Z")
extern "C" void __fastcall Dispatch(Link** list, void*, Link* place, Link* first, Link* last, const void* tag);
#pragma comment(linker, "/alternatename:@Dispatch@24=??$_M_insert_dispatch@U?$_List_iterator@VC2DLineF@@U?$_Const_traits@VC2DLineF@@@std@@@std@@@?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@QAEXU?$_List_iterator@VC2DLineF@@U?$_Nonconst_traits@VC2DLineF@@@std@@@1@U?$_List_iterator@VC2DLineF@@U?$_Const_traits@VC2DLineF@@@std@@@1@1ABU__false_type@1@@Z")
static Number Some() { return ((Number)Random(3) << 32) + (Random(2) ? Random(20) : 0xFFFFFF00u + Random(200)); }
int main()
{
    CHECK(sizeof(Item) == 16); Order order; static char room[200 * 16];
    for (int turn = 0; turn < 900; ++turn) {
        int n = Random(turn % 3 ? 120 : 30), depth = turn % 4 == 0 ? Random(3) : 99, i; Item* d = (Item*)room; Number sum = 0; FreshHeap(); for (i = 0; i < n; ++i) { d[i].first = Some(); sum += d[i].first * (d[i].first | 1); d[i].second.Head = NewList(d[i].first); }
        g_sorts = g_splits = 0; g_first = d; g_last = d + n; Function(d, d + n, 0, depth, order); CHECK(n > 16 || !g_sorts && !g_splits); CHECK(n <= 16 || (depth ? g_splits : g_sorts) > 0); CHECK(depth != 99 || !g_sorts); CHECK(depth || g_splits == 0 && g_sorts == (n > 16));
        for (i = 0; i < n; ++i) { sum -= d[i].first * (d[i].first | 1); CHECK(IsList(d[i].second.Head, d[i].first)); for (int j = i + 16; j < n; ++j) CHECK(!(d[j].first < d[i].first)); } CHECK(sum == 0); for (i = 0; i < n; ++i) EndList(d[i].second.Head); HeapIsEmpty();
    }
    for (int turn = 0; turn < 300; ++turn) {        // the copying of a list: the lines go before the place, the source stays
        FreshHeap(); Number a = Random(4000), b = Random(4000); Link *from = NewList(a), *to = NewList(b), *place = to; int at = Random((int)(b % 4) + 1), i; for (i = 0; i < at; ++i) place = place->Next; Link* before = place->Previous; Dispatch(&to, 0, place, from->Next, from, 0); CHECK(IsList(from, a));
        Link* x = before->Next; for (i = 0; i < (int)(a % 4); ++i, x = x->Next) { CHECK(SizeOf(x) == 0x18 && x->Previous->Next == x); for (int k = 0; k < 4; ++k) CHECK(x->Value.F[k] == (float)((int)(a % 1000) + i * 4 + k)); } CHECK(x == place); EndList(from); EndList(to); HeapIsEmpty();
    }
    printf(g_fails ? "00a85050_TEST FAIL\n" : "00a85050_TEST PASS\n");
    return g_fails ? 1 : 0;
}
