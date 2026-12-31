// Links the row's object: std::vector<pair<unsigned long, CCountedPointer<CVertexBufferWin32> > >::insert(place, value). Room at the end, room elsewhere, a full vector: the value stands at the place
// that is returned, the others keep their order, every count block keeps one user per element. __destroy_aux is bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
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
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; };
struct Pair { unsigned long Key; void* Object; Count* Info; };
struct Vector { Pair *first, *last, *end; };
static int g_gone = 0; static void* g_what = 0; static void __fastcall Gone(void* object) { ++g_gone; g_what = object; }
extern "C" void __fastcall DestroyRange(Pair* first, Pair* last, const void*) { for (; first != last; ++first) if (first->Info && --first->Info->Refs == 0) { Gone(first->Info->Object); free(first->Info); } }
static Count* NewCount(long refs, void* object) { Count* c = (Count*)malloc(12); c->Refs = refs; c->Gone = Gone; c->Object = object; return c; }
extern "C" Pair* __fastcall Row(Vector* self, int, Pair* place, const Pair* value);
#pragma comment(linker, "/alternatename:@Row@16=?insert@?$vector@U?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@V?$allocator@U?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@@2@@std@@QAEPAU?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@2@PAU32@ABU32@@Z")
#pragma comment(linker, "/alternatename:?__destroy_aux@std@@YIXPAU?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@1@0ABU__false_type@1@@Z=@DestroyRange@12")
int main()
{
    int n, room, at, i, k, things[8];
    for (n = 0; n <= 5; ++n) for (room = 0; room < 3; ++room) for (at = 0; at <= n; ++at) for (k = 0; k < 2; ++k) {
        NewHeap(); g_gone = 0; Vector v; Count* c[7]; Pair x; v.first = n + room ? (Pair*)malloc((n + room) * 12) : 0; v.last = v.first + n; v.end = v.last + room; Vector was = v;
        for (i = 0; i < 7; ++i) c[i] = NewCount(1, &things[i]);
        for (i = 0; i < n; ++i) { v.first[i].Key = i + 20; v.first[i].Object = i == 2 ? 0 : &things[i]; v.first[i].Info = i == 2 ? 0 : c[i]; }
        x.Key = 99; x.Object = k ? &things[6] : 0; x.Info = k ? c[6] : 0;
        Pair* r = Row(&v, 0, v.first + at, &x); CHECK(r == v.first + at && v.last == v.first + n + 1);
        for (i = 0; i <= n; ++i) { int s = i < at ? i : i == at ? 6 : i - 1; bool none = s == 2 || (s == 6 && !k); const Pair& p = v.first[i]; CHECK(p.Key == (s == 6 ? 99u : s + 20u) && p.Object == (none ? 0 : &things[s]) && p.Info == (none ? 0 : c[s])); }
        for (i = 0; i < 7; ++i) CHECK(c[i]->Refs == (i == 6 ? 1 + k : 1));
        CHECK(g_gone == 0 && g_wrong == 0 && Live() == 8); if (room) CHECK(v.first == was.first && v.end == was.end); else CHECK(v.end - v.first == (n ? 2 * n : 1) && SizeOf(was.first) == 0);
    }
    {   // the value is the last user of its block's twin: a place at address 0 takes nothing, the end moves on
        Vector v = { 0, 0, (Pair*)120 }; Pair x = { 1, 0, 0 }; CHECK(Row(&v, 0, 0, &x) == 0 && v.last == (Pair*)12);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b8f950_TEST PASS\n");
    return 0;
}
