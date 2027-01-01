// a graphic appearance with its meshes: NGraphicAppearance::CTCGraphicAppearance::GetHelperPoint asks each mesh for a named point
struct V3 { float X, Y, Z; }; struct Part { int Kind; void* What; }; struct Thing { char Head[0x28]; unsigned int Parts; char Gap[0x18]; Vec Map; }; namespace NGraphicAppearance { class CMeshInfo { public: int Id, Order; float Scale; }; } typedef NGraphicAppearance::CMeshInfo Info;
struct Link { Link *Next, *Previous; struct Source* From; }; struct Source { void** Table; Info List[3]; int Count; }; struct Share { int Uses; void (__fastcall *End)(void*); void* Of; }; struct Kind { char Head[0x7A]; unsigned char Moves, Rest; }; struct Mesh { void* Table; int Base; Kind* Shape; Share* Shared; };
struct Look { void* Table; Thing* Of; char Gap[0x20]; V3 Offset; char Gap2[8]; Link* Sources; char Gap3[0x19]; unsigned char Flags, Rest[6]; }; struct World { char Head[0x44]; void* Animations; };
enum { MESHES = 6 }; struct Data { bool Loaded, Has[2]; int Points; Kind Shape; }; static Data g_data[MESHES + 1]; static Look g_look; static Thing g_thing; static Part g_parts[3]; static Source g_source[2]; static Link g_link[2], g_end; static World g_world; static Info g_order[8]; static float g_time; static const void* g_name; static int g_id, g_index, g_meshes, g_loads, g_open, g_ended, g_motion[2]; static bool g_reduce, g_still, g_shared; extern "C" { int g_main[2], g_cursor[2], g_bank_of[1]; void* g_bank = g_bank_of; }
//A 013bac48 _g_main
//A 013bac50 _g_cursor
//A 013b8a04 _g_bank
static int Which(const void* name) { CHECK(name == g_main || name == g_cursor); return name == g_cursor; }
extern "C" int __fastcall Reduce(const Look* l) { CHECK(l == &g_look); return g_reduce | 0x3300; }
extern "C" void* __fastcall Animation(void* part) { CHECK(part == g_motion); return g_motion + 1; }
extern "C" int __fastcall Ignored(void* thing) { CHECK(thing == g_motion + 1); return g_still | 0x3300; }
extern "C" void __fastcall Reserve(Vec* v, void*, unsigned int n) { CHECK(!v->First && n == 4); v->First = v->Last = (char*)malloc(12 * n); v->End = v->First + 12 * n; }
static void __fastcall Give(Source* s, void*, Vec* v) { CHECK(v->Last + 12 * s->Count <= v->End); memcpy(v->Last, s->List, 12 * s->Count); v->Last += 12 * s->Count; }
static void Sort(Info* first, Info* last, int way) { for (Info* a = first; a != last; ++a) for (Info* b = a; b != first && (b->Order - b[-1].Order) * way < 0; --b) { Info x = *b; *b = b[-1]; b[-1] = x; } }
class CSortPrimaryMeshesFirst { char A; }; class CSortPrimaryMeshesLast { char A; }; namespace std { template<class I, class C> void __fastcall sort(I first, I last, C c); template<> void __fastcall sort(Info* first, Info* last, CSortPrimaryMeshesFirst) { Sort(first, last, 1); } template<> void __fastcall sort(Info* first, Info* last, CSortPrimaryMeshesLast) { Sort(first, last, -1); } }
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
struct Motion { int A[5]; }; static int g_motions;
extern "C" Motion* __fastcall NewMotion(Motion* m) { ++g_motions; memset(m, 0, 0x14); m->A[0] = 0x4D; return m; } extern "C" void __fastcall EndMotion(Motion* m) { CHECK(m->A[0] == 0x4D); --g_motions; }
extern "C" int __fastcall Motions(const Look* l, void*, Motion* m) { CHECK(l == &g_look && m->A[0] == 0x4D); m->A[1] = 0x51; m->A[3] = 0x53; return 1; }
extern "C" World* __fastcall WorldOf(const Look* l) { CHECK(l == &g_look); return &g_world; }
extern "C" V3* __fastcall MovingPoint(const Mesh* m, void*, V3* r, const void* name, int index, const int* from, const int* to, float time, const void* animations) { CHECK(m->Shape == &g_data[g_id].Shape && *from == 0x51 && *to == 0x53 && to == from + 2 && time == g_time && animations == &g_world); r->X = (float)(g_id * 10 + Which(name)); r->Y = time; r->Z = (float)index; return r; }
extern "C" V3* __fastcall StillPoint(const Mesh* m, void*, V3* r, const void* name, int index) { CHECK(m->Shape == &g_data[g_id].Shape); r->X = (float)(g_id * 10 + Which(name)); r->Y = -7; r->Z = (float)index; return r; }
extern "C" V3* __fastcall Place(V3* r, const Thing* t, float time) { CHECK(t == &g_thing); r->X = 500; r->Y = time; r->Z = -time; return r; }
//A 004bd2e0 Reduce 4
//A 0070b470 Animation 4
//A 0070c100 Ignored 4
//A 004c46c0 Reserve 12
//A 00a24260 MeshOf 12
//A 00a23e40 Loaded 4
//A 00a256f0 Load 20
//A 0099a2d0 NewMesh 4
//A 0099a2e0 EndMesh 4
//A 004bc4f0 Fill 20
//A 00a36100 HasPoint 12
//A 00a36140 Points 12
//A 004c2e20 NewMotion 4
//A 004c2e90 EndMotion 4
//A 004bc000 Motions 12
//A 00686a80 WorldOf 4
//A 00a36350 MovingPoint 36
//A 00a361a0 StillPoint 20
//A 004bbf00 Place 12
typedef int __fastcall HelperCall(const Look* self, void*, const void* name, int index, unsigned int flags, V3* out, float time); extern "C" HelperCall HelperPoint;
//X 004c0560 HelperPoint 28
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
