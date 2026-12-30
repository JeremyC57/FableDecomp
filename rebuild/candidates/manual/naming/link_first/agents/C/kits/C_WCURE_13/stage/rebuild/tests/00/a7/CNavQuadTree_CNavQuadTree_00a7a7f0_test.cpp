// Links the row's object: CNavQuadTree::~CNavQuadTree(). ClearNodes first, then the members from the last to the first: the pairs of the connector map give up their count blocks, the regions are cleared with their connections (counted) and their node freed, the blocks of the
// vectors go, every layer gives up its three vectors with the lists in them; the base's destructor is last. ClearNodes and the base's destructor are bound here; the regions' clear is the copy in the row's object.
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
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; }; struct Pair { long Key; void* Object; Count* Info; }; struct Node { Node *Next, *Prev; long Value[4]; }; struct Array { char *first, *last, *end; };
struct Place { __int64 Id; Node* Lines; long Pad; }; struct Layer { Array Nodes, Lists, Places; long Last; };
extern "C" void* const OwnTable[]; static unsigned char g_mem[0xA0]; static int g_step = 0, g_gone = 0; static int g_live = 0; static void __fastcall Gone(void* object) { ++g_gone; CHECK(*(long*)object == 77 && g_step == 1); }
void __cdecl operator delete(void* p) { free(p); }
extern "C" void __fastcall ClearNodes(void* self, int) { CHECK(self == g_mem + 8 && g_step == 0 && *(void* const**)self == OwnTable && Live() == g_live); g_step = 1; }
extern "C" void __fastcall BaseGone(void* self, int) { CHECK(self == g_mem + 8 && g_step == 1); g_step = 3; }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??1CNavQuadTree@@UAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CNavQuadTree@@6B@")
#pragma comment(linker, "/alternatename:?ClearNodes@CNavQuadTree@@AAEXXZ=@ClearNodes@8")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseGone@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCNavQuadTree@@UAEPAXI@Z=_Never")
static Node* List(int n) { Node* h = (Node*)malloc(sizeof(Node)); int i; h->Next = h->Prev = h; for (i = 0; i < n; ++i) { Node* x = (Node*)malloc(sizeof(Node)); x->Next = h; x->Prev = h->Prev; h->Prev->Next = x; h->Prev = x; } return h; }
static Count* One(void* object) { Count* x = (Count*)malloc(12); x->Refs = 1; x->Gone = Gone; x->Object = object; return x; }
static void Link(Node* h, Node* x) { x->Next = h; x->Prev = h->Prev; h->Prev->Next = x; h->Prev = x; }
int main()
{
    static const int plain[6] = { 0x28, 0x34, 0x40, 0x50, 0x5C, 0x68 }; int mask, n, i, k, seven = 77; Count shared = { 0, Gone, &seven };
    for (mask = 0; mask < 512; ++mask) for (n = 0; n < 4; ++n) {
        NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); unsigned char* self = g_mem + 8; Count* kept = 0; int wanted = 0; g_step = g_gone = 0;
        for (i = 0; i < 6; ++i) { Array* a = (Array*)(self + plain[i]); a->first = (mask >> i & 1) ? (char*)malloc(8) : 0; a->last = a->end = a->first; }
        Array* c = (Array*)(self + 0x78); c->first = c->last = c->end = 0; if (mask >> 6 & 1) { Pair* p = (Pair*)malloc(sizeof(Pair) * (n + 1)); c->first = (char*)p; c->last = (char*)(p + n); for (i = 0; i < n; ++i) { p[i].Key = i; p[i].Object = &seven; p[i].Info = 0; if (i != 1) { Count* x = (Count*)malloc(12); x->Refs = i == 2 ? 2 : 1; x->Gone = Gone; x->Object = &seven; p[i].Info = x; if (i == 2) kept = x; else ++wanted; } } }
        Node* regions = List(0); *(Node**)(self + 0x74) = regions; int links = 0; shared.Refs = 1000;      // a region: ID, its connections, a search number; a connection: object, count
        if (mask >> 7 & 1) for (i = 0; i < n; ++i) { Node* x = List(0); Link(regions, x); x->Value[0] = i; x->Value[2] = 99; Node* h = List(0); x->Value[1] = (long)h; for (k = 0; k < i + 1; ++k) { Node* y = List(0); Link(h, y); y->Value[0] = (long)&seven; if (k == 0) { y->Value[1] = (long)One(&seven); ++wanted; } else if (k == 1) { y->Value[1] = (long)&shared; ++links; } else y->Value[1] = 0; } }
        Array* l = (Array*)(self + 0x1C); l->first = l->last = l->end = 0;
        if (mask >> 8 & 1) { Layer* y = (Layer*)malloc(sizeof(Layer) * (n + 1)); CHECK(sizeof(Layer) == 0x28 && sizeof(Place) == 0x10); l->first = (char*)y; l->last = (char*)(y + n); for (i = 0; i < n; ++i) { std::memset(&y[i], 0, sizeof(Layer)); if (i == 1) continue; y[i].Nodes.first = (char*)malloc(4); Node** q = (Node**)malloc(4 * (i + 1)); y[i].Lists.first = (char*)q; y[i].Lists.last = (char*)(q + i); for (k = 0; k < i; ++k) q[k] = List(k); Place* r = (Place*)malloc(sizeof(Place) * (i + 1)); y[i].Places.first = (char*)r; y[i].Places.last = (char*)(r + i); for (k = 0; k < i; ++k) r[k].Lines = List(k + 1); } }
        g_live = Live(); Row(self, 0); CHECK(g_step == 3 && g_gone == wanted && g_wrong == 0 && Live() == (kept != 0)); if (kept) CHECK(kept->Refs == 1); CHECK(shared.Refs == 1000 - links);
        for (i = 0; i < 8; ++i) CHECK(g_mem[i] == 0x5A); for (i = 8 + 0x84; i < 0xA0; ++i) CHECK(g_mem[i] == 0x5A); CHECK(*(void* const**)self == OwnTable);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a7a7f0_TEST PASS\n");
    return 0;
}
