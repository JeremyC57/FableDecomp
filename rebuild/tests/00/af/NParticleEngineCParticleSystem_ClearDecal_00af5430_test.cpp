// Links the row's object: CParticleSystem::ClearDecal(it). For every list of the decal with a parent handle that holds a primitive: every id of the list (up to the first negative one) goes to the engine's table entry 30 with a handle
// on the parent, then the parent handle and the list are emptied. At the first list without a primitive it stops; then all handles are ended and all lists erased. The assignment of the inner vector is bound here.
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
struct Particle {                                              // a decal
    unsigned long a[0x5C / 4]; Vec *Lists, *ListsLast, *ListsEnd; Handle *Parents, *ParentsLast, *ParentsEnd; unsigned long After; };
struct Node { Node *Next, *Prev; Particle* Item; };
static Particle g_particle; static Handle g_parents[4]; static Primitive g_items[4]; static Vec g_lists[4]; static int g_users = 0; static int g_told[4], g_deleted[4], g_ended = 0, g_calls = 0; static long g_seen[32]; static int g_in[32];
static void __fastcall Wrong(Primitive*, int) { CHECK(!"table entry"); }
static void __fastcall Delete(Primitive* self, int) { CHECK(self->Refs == 0); ++g_deleted[self - g_items]; }
static void __fastcall Going(Primitive* self, int, Handle* handle) { CHECK(self->Refs == 1 && handle->Item == self); ++g_told[self - g_items]; }
static void* const g_table[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Going };
static void* __fastcall EndHandle(Handle* self, int, unsigned int flags) { CHECK(flags == 0); if (self->Item && --self->Item->Refs == 0) ++g_deleted[self->Item - g_items]; self->Item = 0; self->Table = 0; ++g_ended; return self; }
static void* const g_handle_table[1] = { (void*)EndHandle };
struct Engine { void* const* Table; }; static void* g_engine_table[40]; static Engine g_engine = { g_engine_table };
static void __fastcall ClearChild(Engine* self, int, const Handle* parent, long id) { CHECK(self == &g_engine && g_calls < 32 && parent->Item && parent->Item->Refs == g_users + 1); g_seen[g_calls] = id; g_in[g_calls++] = (int)(parent->Item - g_items); }
extern "C" Vec* __fastcall Assign(Vec*, int, const Vec*) { CHECK(!"no list stands behind the erased ones"); return 0; }
extern "C" void __fastcall BaseVoid(void*, int) { }
static unsigned long g_system[4];
extern "C" void __fastcall Row(void* self, int, Node** it);
#pragma comment(linker, "/alternatename:@Row@12=?ClearDecal@CParticleSystem@NParticleEngine@@QAEXAAU?$_List_iterator@PAVCDecal@NParticleEngine@@U?$_Nonconst_traits@PAVCDecal@NParticleEngine@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseVoid@8")
extern "C" void* __fastcall BaseMake(void* self, int) { return self; }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseMake@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCEnginePrimitiveHandle@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Delete@CDecal@NParticleEngine@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??3CDecal@NParticleEngine@@SIXPAX@Z=_Never")
int main()
{
    int parents, lists, hole, engine, users, i, j, k;                                  // hole: the parent handle without a primitive (4: none)
    for (i = 0; i < 40; ++i) g_engine_table[i] = (void*)Wrong; g_engine_table[30] = (void*)ClearChild;
    for (parents = 0; parents < 5; ++parents) for (lists = parents; lists < 5; ++lists) for (hole = 0; hole < 5; ++hole) for (engine = 0; engine < 2; ++engine) for (users = 1; users < 3; ++users) {
        NewHeap(); static const long ids[4][4] = { { 5, 0, 7, 9 }, { 1, -1, 3, 4 }, { 0, 0, 0, 0 }, { 8, 6, -5, 2 } }; static const int lens[4] = { 3, 4, 0, 4 }, live[4] = { 3, 1, 0, 2 }; std::memset(&g_particle, 0x5A, sizeof(g_particle));
        g_users = users; for (i = 0; i < 4; ++i) { g_items[i].Table = g_table; g_items[i].Refs = users; g_told[i] = g_deleted[i] = 0; g_parents[i].Table = g_handle_table; g_parents[i].Item = i < parents && i != hole ? &g_items[i] : 0; long* p = i < lists ? (long*)malloc(16) : 0; if (p) std::memcpy(p, ids[i], 16); g_lists[i].first = p; g_lists[i].last = p + (p ? lens[i] : 0); g_lists[i].end = p + (p ? 4 : 0); }
        g_particle.Lists = g_lists; g_particle.ListsLast = g_lists + lists; g_particle.ListsEnd = g_lists + 4; g_particle.Parents = g_parents; g_particle.ParentsLast = g_parents + parents; g_particle.ParentsEnd = g_parents + 4; g_system[2] = (unsigned long)(engine ? &g_engine : 0);
        Node node = { 0, 0, &g_particle }; Node* it = &node; g_calls = g_ended = 0; int stop = hole < parents ? hole : parents;
        Row(g_system, 0, &it);
        for (i = k = 0; i < stop && engine; ++i) for (j = 0; j < live[i]; ++j, ++k) CHECK(k < g_calls && g_seen[k] == ids[i][j] && g_in[k] == i); CHECK(g_calls == k);
        CHECK(it == &node && g_particle.ListsLast == g_lists && g_particle.ParentsLast == g_parents && g_ended == parents && Live() == 0 && g_wrong == 0 && g_particle.a[0x16] == 0x5A5A5A5A && g_particle.After == 0x5A5A5A5A);
        for (i = 0; i < 4; ++i) { bool held = i < parents && i != hole, last = users == 1; CHECK(g_items[i].Refs == users - held && g_deleted[i] == (held && last) && g_told[i] == (last && i < stop)); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00af5430_TEST PASS\n");
    return 0;
}
