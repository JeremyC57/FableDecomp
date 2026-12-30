// Links the row's object: std::list<CEnginePrimitiveHandle>::_M_fill_insert. n new nodes before the place, each with a handle on the value's primitive (one user more each, none for an empty handle); the ring
// stays closed in both directions.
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
struct Primitive { void* const* Table; long Refs; };
struct Handle { const void* Table; Primitive* Item; };
extern "C" void* const HandleTable[];                                                  // the handle's vtable in the row's object
struct Node { Node *Next, *Prev; Handle Value; };
extern "C" void __fastcall Row(void* list, int, Node* place, unsigned int n, const Handle* value);
#pragma comment(linker, "/alternatename:@Row@20=?_M_fill_insert@?$list@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXU?$_List_iterator@VCEnginePrimitiveHandle@@U?$_Nonconst_traits@VCEnginePrimitiveHandle@@@std@@@2@IABVCEnginePrimitiveHandle@@@Z")
#pragma comment(linker, "/alternatename:_HandleTable=??_7CEnginePrimitiveHandle@@6B@")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Never")
int main()
{
    int n, at, add, empty, i; char list;
    for (n = 0; n < 4; ++n) for (at = 0; at <= n; ++at) for (add = 0; add < 5; ++add) for (empty = 0; empty < 2; ++empty) {
        NewHeap(); Node node[5]; Primitive item = { 0, 7 }; Handle value = { 0, empty ? 0 : &item };          // node[n] is the head
        for (i = 0; i <= n; ++i) { node[i].Next = &node[(i + 1) % (n + 1)]; node[i].Prev = &node[(i + n) % (n + 1)]; node[i].Value.Table = 0; node[i].Value.Item = (Primitive*)(i + 1); }
        Row(&list, 0, &node[at], add, &value); Node* p = &node[n]; int made = 0;
        for (i = 0; i < n + add; ++i) {
            Node* q = p->Next; CHECK(q->Prev == p); p = q;
            if (i >= at && i < at + add) { ++made; CHECK(SizeOf(p) == 16 && p->Value.Table == HandleTable && p->Value.Item == value.Item); if (SizeOf(p) != 16) break; } else CHECK(p == &node[i < at ? i : i - add]);
        }
        CHECK(p->Next == &node[n] && node[n].Prev == p && made == add && Live() == add && item.Refs == (empty ? 7 : 7 + add) && value.Item == (empty ? 0 : &item));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bbdad0_TEST PASS\n");
    return 0;
}
