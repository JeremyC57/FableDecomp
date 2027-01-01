// Behaviour test for 0x004C1060, CTCGraphicAppearance::GetFocalPos: the main focal point of a mesh, else the point for the targeting cursor, else the place of the thing; GetHelperPoint by itself with all flags. Runs the text of the row's file: it stands in this file, because it uses names of an unnamed namespace, which no other file can define.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/compiled/00/4c/NGraphicAppearanceCTCGraphicAppearance_GetFocalPos_004c1060.cpp"
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
extern "C" void* __fastcall Place(void* result, const CThing* thing, float interpolate);
namespace { C3DVector __fastcall GetRenderPositionForThing(const CThing& thing, float interpolate) { C3DVector v; Place(&v, &thing, interpolate); return v; } }
extern "C" void __fastcall SortPrimary(void* first, void* last, int first_kind);
inline int WhichEnd(CSortPrimaryMeshesFirst) { return 1; } inline int WhichEnd(CSortPrimaryMeshesLast) { return -1; }
namespace std { template<class I, class C> void __fastcall sort(I first, I last, C c) { SortPrimary(first, last, WhichEnd(c)); } }
namespace BehaviourTest {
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
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// a graphic appearance with its meshes: NGraphicAppearance::CTCGraphicAppearance::GetHelperPoint asks each mesh for a named point
struct V3 { float X, Y, Z; }; struct Part { int Kind; void* What; }; struct Thing { char Head[0x28]; unsigned int Parts; char Gap[0x18]; Vec Map; }; namespace NGraphicAppearance { class CMeshInfo { public: int Id, Order; float Scale; }; } typedef NGraphicAppearance::CMeshInfo Info;
struct Link { Link *Next, *Previous; struct Source* From; }; struct Source { void** Table; Info List[3]; int Count; }; struct Share { int Uses; void (__fastcall *End)(void*); void* Of; }; struct Kind { char Head[0x7A]; unsigned char Moves, Rest; }; struct Mesh { void* Table; int Base; Kind* Shape; Share* Shared; };
struct Look { void* Table; Thing* Of; char Gap[0x20]; V3 Offset; char Gap2[8]; Link* Sources; char Gap3[0x19]; unsigned char Flags, Rest[6]; }; struct World { char Head[0x44]; void* Animations; };
enum { MESHES = 6 }; struct Data { bool Loaded, Has[2]; int Points; Kind Shape; }; static Data g_data[MESHES + 1]; static Look g_look; static Thing g_thing; static Part g_parts[3]; static Source g_source[2]; static Link g_link[2], g_end; static World g_world; static Info g_order[8]; static float g_time; static const void* g_name; static int g_id, g_index, g_meshes, g_loads, g_open, g_ended, g_motion[2]; static bool g_reduce, g_still, g_shared; extern "C" { int g_main[2], g_cursor[2], g_bank_of[1]; void* g_bank = g_bank_of; }
#pragma comment(linker, "/alternatename:?MAIN_FOCAL_POSITION_NAME@@3VCCharString@@B=_g_main")
#pragma comment(linker, "/alternatename:?TARGETING_CURSOR_POSITION_NAME@@3VCCharString@@B=_g_cursor")
#pragma comment(linker, "/alternatename:?PMeshBank@CTCGraphicAppearance@NGraphicAppearance@@1PAVCMeshDataBank@@A=_g_bank")
static int Which(const void* name) { CHECK(name == g_main || name == g_cursor); return name == g_cursor; }
extern "C" int __fastcall Reduce(const Look* l) { CHECK(l == &g_look); return g_reduce | 0x3300; }
extern "C" void* __fastcall Animation(void* part) { CHECK(part == g_motion); return g_motion + 1; }
extern "C" int __fastcall Ignored(void* thing) { CHECK(thing == g_motion + 1); return g_still | 0x3300; }
extern "C" void __fastcall Reserve(Vec* v, void*, unsigned int n) { CHECK(!v->First && n == 4); v->First = v->Last = (char*)malloc(12 * n); v->End = v->First + 12 * n; }
static void __fastcall Give(Source* s, void*, Vec* v) { CHECK(v->Last + 12 * s->Count <= v->End); memcpy(v->Last, s->List, 12 * s->Count); v->Last += 12 * s->Count; }
static void Sort(Info* first, Info* last, int way) { for (Info* a = first; a != last; ++a) for (Info* b = a; b != first && (b->Order - b[-1].Order) * way < 0; --b) { Info x = *b; *b = b[-1]; b[-1] = x; } }
extern "C" void __fastcall SortPrimary(void* first, void* last, int kind) { Sort((Info*)first, (Info*)last, kind); }
//D ??$sort@PAVCMeshInfo@NGraphicAppearance@@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@0VCSortPrimaryMeshesFirst@@@Z
//D ??$sort@PAVCMeshInfo@NGraphicAppearance@@VCSortPrimaryMeshesLast@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@0VCSortPrimaryMeshesLast@@@Z
extern "C" Data* __fastcall MeshOf(const void* bank, void*, int id) { CHECK(bank == g_bank_of && id > 0 && id <= MESHES); g_id = id; ++g_meshes; return &g_data[id]; }
extern "C" int __fastcall Loaded(const Data* d) { CHECK(d == &g_data[g_id]); return d->Loaded | 0x3300; }
extern "C" void __fastcall Load(const Data* d, void*, int a, int b, int c) { CHECK(d == &g_data[g_id] && a == -1 && !b && !c); ++g_loads; }
extern "C" Mesh* __fastcall NewMesh(Mesh* m) { m->Table = 0; m->Base = 5; ++g_open; return m; } extern "C" void __fastcall EndMesh(Mesh* m) { CHECK(m->Table && !m->Shape && !m->Shared); --g_open; }
static void __fastcall EndShare(void* of) { CHECK(of == &g_ended); ++g_ended; }
extern "C" void __fastcall Fill(const Look* l, void*, const Info* i, float time, Mesh* m) { CHECK(l == &g_look && i->Id == g_id && time == g_time && m->Table && !m->Shape && !m->Shared); m->Shape = &g_data[g_id].Shape; if (g_shared) { Share* s = (Share*)malloc(12); s->Uses = 1; s->End = EndShare; s->Of = &g_ended; m->Shared = s; } }
extern "C" int __fastcall HasPoint(const Mesh* m, void*, const void* name) { CHECK(m->Shape == &g_data[g_id].Shape); return g_data[g_id].Has[Which(name)] | 0x3300; }
extern "C" int __fastcall Points(const Mesh* m, void*, const void* name) { CHECK(g_data[g_id].Has[Which(name)]); return g_data[g_id].Points; }
struct Motion { int A[8]; }; static int g_motions;
extern "C" Motion* __fastcall NewMotion(Motion* m) { ++g_motions; memset(m, 0, 0x20); m->A[0] = 0x4D; return m; } extern "C" void __fastcall EndMotion(Motion* m) { CHECK(m->A[0] == 0x4D); --g_motions; }
extern "C" int __fastcall Motions(const Look* l, void*, Motion* m) { CHECK(l == &g_look && m->A[0] == 0x4D); m->A[1] = 0x51; m->A[3] = 0x53; return 1; }
extern "C" World* __fastcall WorldOf(const Look* l) { CHECK(l == &g_look); return &g_world; }
extern "C" V3* __fastcall MovingPoint(const Mesh* m, void*, V3* r, const void* name, int index, const int* from, const int* to, float time, const void* animations) { printf("%d %x %x %d %f %f %d\n", m->Shape == &g_data[g_id].Shape, *from, *to, to-from, time, g_time, animations==&g_world); CHECK(m->Shape == &g_data[g_id].Shape && *from == 0x51 && *to == 0x53 && to == from + 2 && time == g_time && animations == &g_world); r->X = (float)(g_id * 10 + Which(name)); r->Y = time; r->Z = (float)index; return r; }
extern "C" V3* __fastcall StillPoint(const Mesh* m, void*, V3* r, const void* name, int index) { CHECK(m->Shape == &g_data[g_id].Shape); r->X = (float)(g_id * 10 + Which(name)); r->Y = -7; r->Z = (float)index; return r; }
extern "C" V3* __fastcall Place(V3* r, const Thing* t, float time) { CHECK(t == &g_thing); r->X = 500; r->Y = time; r->Z = -time; return r; }
#pragma comment(linker, "/alternatename:?IsToReduceLODForDummiesAndHelpers@CTCGraphicAppearance@NGraphicAppearance@@IBE_NXZ=@Reduce@4")
#pragma comment(linker, "/alternatename:?PeekAnimation@CTCAnimationComplex@@QBEABVCAnimateThing@@XZ=@Animation@4")
#pragma comment(linker, "/alternatename:?AnimsCanBeIgnored@CAnimateThing@@QBE_NXZ=@Ignored@4")
#pragma comment(linker, "/alternatename:?reserve@?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@QAEXI@Z=@Reserve@12")
#pragma comment(linker, "/alternatename:?PeekMeshInfo@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z=@MeshOf@12")
#pragma comment(linker, "/alternatename:?IsLoaded@C3DMeshInfo@@QBE_NXZ=@Loaded@4")
#pragma comment(linker, "/alternatename:?BeginLoading@C3DMeshInfo@@QBEXK_N0@Z=@Load@20")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@NewMesh@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@EndMesh@4")
#pragma comment(linker, "/alternatename:?GetMeshObject@CTCGraphicAppearance@NGraphicAppearance@@IBEXABVCMeshInfo@2@MAAVC3DMeshObject@@@Z=@Fill@20")
#pragma comment(linker, "/alternatename:?HasHelperPoint@C3DMeshObject@@QBE_NABVCCharString@@@Z=@HasPoint@12")
#pragma comment(linker, "/alternatename:?GetNoHelperPoints@C3DMeshObject@@QBEJABVCCharString@@@Z=@Points@12")
#pragma comment(linker, "/alternatename:??0C3DAnimationInterpolator@@QAE@XZ=@NewMotion@4")
#pragma comment(linker, "/alternatename:??1C3DAnimationInterpolator@@UAE@XZ=@EndMotion@4")
#pragma comment(linker, "/alternatename:?GetAnims@CTCGraphicAppearance@NGraphicAppearance@@IBE_NAAVC3DAnimationInterpolator@@@Z=@Motions@12")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@WorldOf@4")
#pragma comment(linker, "/alternatename:?GetHelperPointPositionAnimated@C3DMeshObject@@QBE?AVC3DVector@@ABVCCharString@@JABVC3DAnimationBlendState@@1MAAVC3DAnimationManager@@@Z=@MovingPoint@36")
#pragma comment(linker, "/alternatename:?GetHelperPointPositionStatic@C3DMeshObject@@QBE?AVC3DVector@@ABVCCharString@@J@Z=@StillPoint@20")
typedef int __fastcall HelperCall(const Look* self, void*, const void* name, int index, unsigned int flags, V3* out, float time); extern "C" HelperCall HelperPoint;
#pragma comment(linker, "/alternatename:@HelperPoint@28=?GetHelperPoint@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@M@Z")
static void NewLook()
{
    static void* table[3]; table[2] = (void*)Give; CHECK(&((Look*)0)->Sources == (Link**)0x3C && &((Look*)0)->Flags == (unsigned char*)0x59 && &((Look*)0)->Offset == (V3*)0x28 && &((Thing*)0)->Map == (Vec*)0x44 && sizeof(Mesh) == 16); g_world.Animations = &g_world; int i, k; g_look.Of = &g_thing; g_look.Sources = &g_end; g_look.Flags = (unsigned char)Random(256);
    g_parts[0].Kind = 4; g_parts[1].Kind = 0x5A; g_parts[1].What = g_motion; g_parts[2].Kind = 0x60; g_thing.Map.First = (char*)g_parts; g_thing.Map.Last = g_thing.Map.End = (char*)(g_parts + 3); g_thing.Parts = ~0x4000000u | Random(2) << 26; g_end.Next = g_end.Previous = &g_end; int have = Random(5);
    for (i = 0; i < 2; ++i) { Source* s = &g_source[i]; s->Table = table; s->Count = i ? have - g_source[0].Count : have / 2; if (s->Count > 3) s->Count = 3; for (k = 0; k < s->Count; ++k) { s->List[k].Id = Random(5) ? 1 + Random(MESHES) : 0; s->List[k].Order = Random(9); s->List[k].Scale = 1; } g_link[i].From = s; g_link[i].Next = &g_end; g_link[i].Previous = g_end.Previous; g_end.Previous->Next = &g_link[i]; g_end.Previous = &g_link[i]; }
    for (i = 1; i <= MESHES; ++i) { Data* d = &g_data[i]; d->Loaded = Random(6) != 0; d->Has[0] = Random(3) == 0; d->Has[1] = Random(3) == 0; d->Points = 1 + Random(3); d->Shape.Moves = (unsigned char)Random(2); } g_reduce = Random(2) != 0; g_still = Random(2) != 0; g_shared = Random(3) != 0;
}
static bool Want(const void* name, int index, unsigned int flags, V3* out, float time, int* loads)        // flags: 1 where detail is to be saved and the animations do not matter the place of the thing will do, 2 ask for no loading, 4 the point at rest, 8 / 16 main meshes first / last, 2 or 32 give up at a mesh that is not loaded
{
    bool simple = flags & 1 && g_reduce && g_thing.Parts & 0x4000000 && g_still; Info list[8]; int n = 0, i, k; for (i = 0; i < 2; ++i) for (k = 0; k < g_source[i].Count; ++k) list[n++] = g_source[i].List[k]; if (flags & 8) Sort(list, list + n, 1); else if (flags & 16) Sort(list, list + n, -1);
    for (i = 0; i < n; ++i) if (list[i].Id) { const Data& d = g_data[list[i].Id]; if (!d.Loaded) { if (!(flags & 2)) ++*loads; if (flags & 34) return false; } if (!d.Has[Which(name)]) continue; if (index >= d.Points) return false;
        if (d.Shape.Moves && !(flags & 4) && simple) { out->X = 500; out->Y = 1; out->Z = -1; } else { out->X = (float)(list[i].Id * 10 + Which(name)); out->Y = d.Shape.Moves && !(flags & 4) ? time : -7; out->Z = (float)index; } return true; }
    return false;
}
static bool Same(const V3& a, const V3& b) { return a.X == b.X && a.Y == b.Y && a.Z == b.Z; }
static void Before(float time) { FreshHeap(); g_time = time; g_loads = g_meshes = 0; } static void After(int loads) { CHECK(g_loads == loads && !g_open && !g_motions); HeapIsEmpty(); }
static void HelperTest()
{
    int good = 0; for (int turn = 0; turn < 20000; ++turn) { NewLook(); int index = Random(4), loads = 0; unsigned int flags = Random(64) | Random(1000) << 6; float time = (float)Random(64) / 64; const void* name = Random(2) ? g_main : g_cursor; V3 want = { 1, 2, 3 }, got = want; bool w = Want(name, index, flags, &want, time, &loads); Before(time);
        bool g = (HelperPoint(&g_look, 0, name, index, flags, &got, time) & 0xFF) != 0; CHECK(g == w && Same(got, want)); After(loads); good += g; if (g_fails > 10) break; }
    CHECK(good > 2500);
}
extern "C" V3* __fastcall Function(const Look* self, void*, V3* result, float time);
#pragma comment(linker, "/alternatename:@Function@16=?GetFocalPos@CTCGraphicAppearance@NGraphicAppearance@@QBE?AVC3DVector@@M@Z")
int Run()
{
    HelperTest(); int kinds[3] = { 0, 0, 0 };
    for (int turn = 0; turn < 12000; ++turn) { NewLook(); int loads = 0; float time = (float)Random(64) / 64; V3 want, got = { 1, 2, 3 }; int k = Want(g_main, 0, 0, &want, time, &loads) ? 0 : Want(g_cursor, 0, 0, &want, time, &loads) ? 1 : 2; if (k == 2) { want.X = 500; want.Y = time; want.Z = -time; } Before(time); CHECK(Function(&g_look, 0, &got, time) == &got && Same(got, want)); After(loads); ++kinds[k]; if (g_fails > 10) break; }
    CHECK(kinds[0] > 1000 && kinds[1] > 1000 && kinds[2] > 1000);
    printf(g_fails ? "004c1060_TEST FAIL\n" : "004c1060_TEST PASS\n");
    return g_fails ? 1 : 0;
}
}
int main() { return BehaviourTest::Run(); }
