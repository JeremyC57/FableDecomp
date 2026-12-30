// Links the row's object: CParticle::SetPrimitiveInfo(list, index, parent, id). The lists at +0x84 and the parents at +0x90 grow when list or index lie behind their ends; the id is kept at [list][index] and the list's parent
// handle becomes the given one: the primitive it held loses a user (told before when it is the last one, deleted after). The resize of the handle vector and the assignment of the inner vector are bound here.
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
struct Primitive { void* const* Table; long Refs; };
struct Handle { const void* Table; Primitive* Item; };
struct Vec { long *first, *last, *end; };
struct Particle { unsigned long a[0x84 / 4]; Vec *Lists, *ListsLast, *ListsEnd; Handle *Parents, *ParentsLast, *ParentsEnd; unsigned long After; };
static char g_log[8]; static int g_logs = 0; static void Log(char c) { if (g_logs < 7) g_log[g_logs++] = c; g_log[g_logs] = 0; }
static Primitive g_old, g_new; static Handle g_parents[8];
static void __fastcall Wrong(Primitive*, int) { CHECK(!"table entry"); }
static void __fastcall Delete(Primitive* self, int) { CHECK(self == &g_old && self->Refs == 0); Log('D'); }
static void __fastcall Going(Primitive* self, int, Handle* handle) { CHECK(self == &g_old && self->Refs == 1 && handle->Item == self); Log('G'); }
static void* const g_table[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Going };
extern "C" Vec* __fastcall Assign(Vec* self, int, const Vec* other)
{
    int i, n = (int)(other->last - other->first); if (self == other) return self;
    long* p = n ? (long*)malloc(n * 4) : 0; for (i = 0; i < n; ++i) p[i] = other->first[i]; free(self->first); self->first = p; self->last = self->end = p + n; return self;
}
extern "C" void __fastcall GrowParents(Handle** self, int, unsigned int n) { Log('P'); CHECK(self[0] == g_parents && (int)n > self[1] - self[0]); self[1] = self[0] + n; }
extern "C" void __fastcall Row(Particle* self, int, long list, long index, const Handle* parent, long id);
#pragma comment(linker, "/alternatename:@Row@24=?SetPrimitiveInfo@CParticle@NParticleEngine@@QAEXJJABVCEnginePrimitiveHandle@@J@Z")
#pragma comment(linker, "/alternatename:??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z=@GrowParents@12")
static int Len(int i) { return (i * 3 + 1) % 4; }
int main()
{
    int n, list, index, held, refs, parents, i, j;                                     // held: 0 no old primitive, else its users; refs: the new parent has none, or is the old one
    for (n = 0; n < 4; ++n) for (list = 0; list < 5; ++list) for (index = 0; index < 5; ++index) for (held = 0; held < 3; ++held) for (refs = 0; refs < 3; ++refs) for (parents = 0; parents < 2; ++parents) {
        NewHeap(); static Particle p; std::memset(&p, 0x5A, sizeof(p)); p.Lists = n ? (Vec*)malloc(n * 12) : 0; p.ListsLast = p.ListsEnd = p.Lists + n;
        for (i = 0; i < n; ++i) { int l = Len(i); p.Lists[i].first = l ? (long*)malloc(l * 4) : 0; p.Lists[i].last = p.Lists[i].end = p.Lists[i].first + l; for (j = 0; j < l; ++j) p.Lists[i].first[j] = 10 * i + j; }
        for (i = 0; i < 8; ++i) { g_parents[i].Table = &g_log; g_parents[i].Item = 0; } g_old.Table = g_new.Table = g_table; g_old.Refs = held; g_new.Refs = 5; if (held) g_parents[list].Item = &g_old;
        p.Parents = g_parents; p.ParentsLast = g_parents + (parents ? list + 1 : list); p.ParentsEnd = g_parents + 8; Handle* last = p.ParentsLast; g_logs = 0; g_log[0] = 0; Handle parent; parent.Table = 0; parent.Item = refs == 0 ? 0 : refs == 1 ? &g_new : held == 2 ? &g_old : 0;
        Row(&p, 0, list, index, &parent, 4711);
        char want[8] = ""; if (!parents) std::strcat(want, "P"); if (held == 1) std::strcat(want, "GD"); CHECK(std::strcmp(g_log, want) == 0);
        CHECK(p.ListsLast - p.Lists == (list < n ? n : list + 1) && p.ParentsLast == (parents ? last : last + 1));
        for (i = 0; i < p.ListsLast - p.Lists; ++i) { int l = i < n ? Len(i) : 0, m = i == list && index >= l ? index + 1 : l; const Vec& v = p.Lists[i]; CHECK(v.last - v.first == m); for (j = 0; j < m; ++j) CHECK(v.first[j] == (i == list && j == index ? 4711 : j < l ? 10 * i + j : 0)); }
        CHECK(g_parents[list].Item == parent.Item && g_parents[list].Table == &g_log && g_new.Refs == (refs == 1 ? 6 : 5) && g_old.Refs == (held == 0 ? 0 : held - 1 + (parent.Item == &g_old)) && p.a[0] == 0x5A5A5A5A && p.After == 0x5A5A5A5A && g_wrong == 0);
        for (i = j = 0; i < p.ListsLast - p.Lists; ++i) j += p.Lists[i].first != 0; CHECK(Live() == j + 1);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00afe9b0_TEST PASS\n");
    return 0;
}
