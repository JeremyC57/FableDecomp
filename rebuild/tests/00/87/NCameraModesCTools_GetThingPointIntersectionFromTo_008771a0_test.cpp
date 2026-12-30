// Links the row's object: NCameraModes::CTools::GetThingPointIntersectionFromTo(things, from, to, place, direction, thing, camera, tests). Every living thing of the list with type bit 2 (and without bit 8, but for test 8) is held against
// the ray: with `camera` first the mesh of its camera component (F8 hex), then its hit locations (7F hex), these a second time from beyond the end of the ray when the thing may stand between camera and target. The nearest hit wins.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
typedef unsigned char Byte;
enum { ROOM = 0x4000, STEP = 0x400 };
static double g_align[ROOM / 8]; static Byte* const g_mem = (Byte*)g_align;       // every object of the test, STEP bytes each; both tellings start from the same bytes
static Byte g_first[ROOM], g_after[ROOM];
static char g_logs[2][20000], *g_log = g_logs[0]; static int g_said = 0, g_temps = 0, g_live = 0; static void* g_temp[256];
static unsigned long g_random = 1, g_replies = 1;
static int Any(int n) { g_random = g_random * 1103515245 + 12345; return (int)((g_random >> 16) % (unsigned)n); }          // the state of a case
static int Reply(int n) { g_replies = g_replies * 1103515245 + 12345; return (int)((g_replies >> 16) % (unsigned)n); }     // the answers of the functions the row calls
static Byte* At(int object) { return g_mem + object * STEP; }
#define W(p, at) (*(long*)((Byte*)(p) + (at)))
#define B(p, at) (*((Byte*)(p) + (at)))
#define F(p, at) (*(float*)((Byte*)(p) + (at)))
static const char* Val(long v)                                                     // a place in an object, a live temporary, or the number itself
{
    static char text[8][32]; static int k = 0; char* t = text[k++ % 8]; Byte* p = (Byte*)v; int i;
    for (i = g_temps; i-- > 0;) if (g_temp[i] == p) { std::sprintf(t, "temporary %d", i); return t; }
    if (p >= g_mem && p < g_mem + ROOM) std::sprintf(t, "object %d+%x", (p - g_mem) / STEP, (p - g_mem) % STEP); else if (v > -0x10000 && v < 0x20000) std::sprintf(t, "%ld", v); else if ((unsigned long)v >= 0x02000000) std::sprintf(t, "%lx", v); else std::strcpy(t, "elsewhere");   // small addresses: stack and program
    return t;
}
static void Say(const char* form, ...) { va_list v; va_start(v, form); if (g_said < 19000) g_said += std::vsprintf(g_log + g_said, form, v); va_end(v); }
// CBaseIntelligentPointer: its four functions; the test keeps the item itself at +4
struct Ptr { const void* Table; void* Item; };
extern "C" void __fastcall PtrMake(Ptr* p) { if (g_temps < 256) g_temp[g_temps++] = p; ++g_live; p->Table = 0; p->Item = (void*)0x5A5A5A5A; Say("make %s\n", Val((long)p)); }
extern "C" void __fastcall PtrSet(Ptr* p, int, void* item) { Say("set %s to %s\n", Val((long)p), Val((long)item)); if (g_log == g_logs[0] && !p->Table) Say("the temporary has no table\n"); p->Item = item; }
extern "C" void* __fastcall PtrGet(const Ptr* p) { Say("get %s\n", Val((long)p)); return p->Item; }
extern "C" void __fastcall PtrEnd(Ptr* p) { int i; Say("end %s\n", Val((long)p)); for (i = g_temps; i-- > 0;) if (g_temp[i] == p) { g_temp[i] = 0; break; } --g_live; p->Item = (void*)0x5A5A5A5A; }
extern "C" Ptr* __fastcall PtrFrom(Ptr* p, int, void* item) { PtrMake(p); p->Table = p; PtrSet(p, 0, item); return p; }      // the constructor from an item
static void PtrGone(Ptr* p)                                                         // a pointer that came by value: the function that got it ends it
{
    int i, at = -1; for (i = 0; i < g_temps; ++i) if (g_temp[i] == p) at = i;
    if (at < 0) for (i = 0; i < g_temps; ++i) if (g_temp[i] && ((Ptr*)g_temp[i])->Item == p->Item) at = i;
    PtrEnd(at < 0 ? p : (Ptr*)g_temp[at]);
}
static Ptr Copy(void* item, Ptr* t) { PtrMake(t); PtrSet(t, 0, item); return *t; }        // a pointer made for a parameter
static void Assign(void* member, void* item) { Ptr t; PtrMake(&t); PtrSet(&t, 0, item); PtrSet((Ptr*)member, 0, PtrGet(&t)); PtrEnd(&t); }      // member = item
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@PtrGet@4")
// the components of a thing: bit set at +20, sorted table {type, component} from +44 to +48
enum { FIND_TOLD = 0 };                                                             // 1: the search is a function outside the row's object and writes its line
struct Entry { long Type; void* Component; };
extern "C" Entry* __fastcall Find(Entry** map, int, const long* type) { Entry* e = map[0]; if (FIND_TOLD) Say("find %s in %s\n", Val(*type), Val((long)map)); while (e != map[1] && e->Type < *type) ++e; return e; }
static void NoComponents(Byte* thing) { std::memset(thing + 0x20, 0, 0x24); W(thing, 0x44) = W(thing, 0x48) = (long)(thing + 0x380); }
static void Component(Byte* thing, long type, void* component)
{
    Entry* e = (Entry*)W(thing, 0x48); e[1] = e[0]; while (e != (Entry*)W(thing, 0x44) && e[-1].Type > type) { *e = e[-1]; --e; } e->Type = type; e->Component = component; W(thing, 0x48) += 8; W(thing, 0x20 + type / 32 * 4) |= 1 << type % 32;
}
static bool Get(Byte* thing, long type, void* to)
{
    if (!(W(thing, 0x20 + type / 32 * 4) & 1 << type % 32)) return false;
    Entry* e = Find((Entry**)(thing + 0x44), 0, &type); if (e == (Entry*)W(thing, 0x48) || type < e->Type) e = (Entry*)W(thing, 0x48); *(void**)to = e->Component; return true;
}
static void Lost(Byte* thing, long type, void* component)                                 // the bit is set, the table has no entry of the type (a neighbour stands there): the search answers with the place behind the last entry
{
    if (Any(2)) Component(thing, type + 1 + Any(3), At(15)); W(thing, 0x20 + type / 32 * 4) |= 1 << type % 32; Entry* e = (Entry*)W(thing, 0x48); e->Type = Any(200); e->Component = component;
}
static bool Crowd(Byte* thing, long wanted, void* component)                              // some components, the wanted one among them when it is given (now and then only its bit: true)
{
    bool lost = component && !Any(5);
    int i; NoComponents(thing); for (i = 0; i < 6; ++i) { long type = i * 45 + Any(45); if (type != wanted && Any(3)) Component(thing, type, At(15)); } if (lost) Lost(thing, wanted, component); else if (component) Component(thing, wanted, component); return lost;
}
static void Three(const char* what, const float* v) { Say("%s %g %g %g\n", what, v[0], v[1], v[2]); }
static void Fill(float* v) { int i; for (i = 0; i < 3; ++i) v[i] = Reply(80) * 0.25f - 10; }
extern "C" void* __fastcall Unit(float* v) { int i; Three("unit of", v); for (i = 0; i < 3; ++i) v[i] *= 0.125f; return v; }
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Unit@4")
extern "C" long __fastcall HasMesh(void* self) { Say("has mesh %s\n", Val((long)self)); return Reply(3) ? 0x5A5A01 : 0x5A5A00; }
#pragma comment(linker, "/alternatename:?HasCameraPhysicsMeshObject@CTCCameraCollision@@QBE_NXZ=@HasMesh@4")
extern "C" void* __fastcall MeshOf(void* self, int, void* to) { Say("mesh of %s\n", Val((long)self)); ++g_live; W(to, 4) = 77 + Reply(9); return to; }
#pragma comment(linker, "/alternatename:?GetCameraPhysicsMeshObject@CTCCameraCollision@@QBE?AVCPhysicsMeshObject@@XZ=@MeshOf@12")
extern "C" long __fastcall MeshHit(void* mesh, int, const float* from, const float* to, float* data) { Say("hit mesh %ld\n", W(mesh, 4)); Three("from", from); Three("to", to); Fill(data); Fill(data + 3); return Reply(2) ? 0x5A5A01 : 0x5A5A00; }
#pragma comment(linker, "/alternatename:?GetPointIntersectionFromTo@CPhysicsMeshObject@@QBE_NABVC3DVector@@0AAVCMeshIntersectionData@@@Z=@MeshHit@20")
extern "C" void __fastcall MeshEnd(void* mesh) { Say("end mesh %ld\n", W(mesh, 4)); --g_live; }
#pragma comment(linker, "/alternatename:??1CPhysicsMeshObject@@UAE@XZ=@MeshEnd@4")
extern "C" long __fastcall First(void* self, int, const float* from, const float* to, float* place, float* way, float size) { Say("first hit of %s, %g\n", Val((long)self), size); Three("from", from); Three("to", to); Fill(place); Fill(way); return Reply(3) ? 0x100 : 0; }
#pragma comment(linker, "/alternatename:?GetPCombatFirstHitLocationIntersectionWithFiniteLine@CTCHitLocations@@QBEPBVCHitLocation@NHitLocations@@ABVC3DVector@@0AAV4@1M@Z=@First@28")
extern "C" long __fastcall Between(void* self) { Say("between %s\n", Val((long)self)); return Reply(2) ? 0x5A5A01 : 0x5A5A00; }
#pragma comment(linker, "/alternatename:?IsThingAbleToComeBetweenCameraAndObservedThing@CThingPhysical@@QBE_NXZ=@Between@4")
extern "C" void __fastcall Sphere(void* self, int, float* centre, float* radius, long flag) { Say("sphere of %s, %d\n", Val((long)self), (Byte)flag); Fill(centre); *radius = 1 + Reply(16) * 0.25f; }
#pragma comment(linker, "/alternatename:?GetBoundingSphere@CTCHitLocations@@QBEXAAVC3DVector@@AAM_N@Z=@Sphere@20")
extern "C" Byte __fastcall Row(void* self, int, void* things, void* from, void* to, void* place, void* way, void* thing, long camera, long tests);
#pragma comment(linker, "/alternatename:@Row@40=?GetThingPointIntersectionFromTo@CTools@NCameraModes@@QBE_NABV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@ABVC3DVector@@1AAV5@2PAPBVCThing@@_NW4ELOSTest@12@@Z")
static long g_tests, g_camera;
static void Setup()
{
    int i, n = Any(7); g_tests = Any(2) ? 0xff : 0xf7; g_camera = Any(3) != 0; W(At(1), 0) = (long)(At(1) + 0x40); W(At(1), 4) = (long)(At(1) + 0x40 + 4 * n);
    for (i = 0; i < 3; ++i) { F(At(0), 4 * i) = Any(40) * 0.25f; F(At(0), 0x10 + 4 * i) = 15 + Any(40) * 0.25f; }
    for (i = 0; i < n; ++i) {
        Byte* t = At(2 + i); W(At(1), 0x40 + 4 * i) = Any(7) ? (long)t : 0; B(t, 0x91) = (Byte)(Any(6) ? 0xfe : 1); W(t, 0x6c) = Any(6) ? (Any(3) ? 0xf7 : 0xff) : 0xf5; NoComponents(t); Component(t, 0x20 + i, At(15));
        bool lost = !Any(6); if (lost) Lost(t, 0xf8, At(9 + Any(2))); else if (Any(2)) Component(t, 0xf8, At(9 + Any(2))); if (Any(4)) { if (lost || Any(4)) Component(t, 0x7f, At(11 + Any(3))); else Lost(t, 0x7f, At(11 + Any(3))); } if (Any(2)) Component(t, 0x101, At(15)); if (Any(2)) Component(t, 0x90, At(15));
    }
}
static long Own() { return Row(At(14), 0, At(1), At(0), At(0) + 0x10, At(0) + 0x20, At(0) + 0x30, At(0) + 0x40, g_camera, g_tests); }
static float Square(const float* a, const float* b) { float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2]; return x * x + y * y + z * z; }
static long Told()
{
    float *from = (float*)At(0), *to = from + 4, ray[3], near2 = Square(to, from), best[6]; void **p, *found = 0; int i;
    for (i = 0; i < 3; ++i) ray[i] = to[i] - from[i]; Unit(ray);
    for (p = (void**)W(At(1), 0); p != (void**)W(At(1), 4); ++p) {
        Byte* t = (Byte*)*p; float hit[6]; bool got = false; void *camera = 0, *body;
        if (!t || B(t, 0x91) & 1 || !(W(t, 0x6c) & 2) || (W(t, 0x6c) & 8 && !(g_tests & 8))) continue;
        if (g_camera) {
            if (!Get(t, 0xf8, &camera) || !(Byte)HasMesh(camera)) camera = 0;
            if (camera) { long mesh[16]; float data[6]; MeshOf(camera, 0, mesh); if ((Byte)MeshHit(mesh, 0, from, to, data)) { got = true; for (i = 0; i < 3; ++i) { hit[i] = data[i]; hit[3 + i] = -data[3 + i]; } } MeshEnd(mesh); }
        }
        if (!got && Get(t, 0x7f, &body) && First(body, 0, from, to, hit, hit + 3, 0.25f)) {
            got = true;
            if (g_camera && (camera || (Byte)Between(t))) {
                float centre[3], radius, start[3], end[3], other[6]; Sphere(body, 0, centre, &radius, 1);
                for (i = 0; i < 3; ++i) { start[i] = ray[i] * radius * 2.5f + to[i]; end[i] = to[i] - ray[i] * 0.2f; }
                got = First(body, 0, start, end, other, other + 3, 0.25f) != 0;
            }
        }
        if (got && Square(hit, from) < near2) { near2 = Square(hit, from); found = t; for (i = 0; i < 6; ++i) best[i] = hit[i]; }
    }
    if (!found) return 0; W(At(0), 0x40) = (long)found; for (i = 0; i < 3; ++i) { F(At(0), 0x20 + 4 * i) = best[i]; F(At(0), 0x30 + 4 * i) = best[3 + i]; } return 1;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?GetLandscapePointIntersectionFromTo@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1_N@Z=_g_nothing")
#pragma comment(linker, "/alternatename:?GetThemePointIntersectionFromTo@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1_N@Z=_g_nothing")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_nothing")
enum { CASES = 400 }; static int g_seen = 0, g_least = 1 << 30;
static Byte g_dirt; static void Dirt(int fill) { Byte room[0x800]; std::memset(room, fill, sizeof room); g_dirt = room[fill]; }      // a pattern on the stack below, where the row's frame will stand
int main()
{
    int seed, i, answers[4] = { 0, 0, 0, 0 };
    for (seed = 1; seed <= CASES; ++seed) {
        g_random = seed * 0x9E3779B1u; for (i = 0; i < ROOM; ++i) g_mem[i] = (Byte)(Any(255) + 1);
        Setup(); std::memcpy(g_first, g_mem, ROOM); long result[2]; int live[2], said[2];
        for (i = 0; i < 2; ++i) {
            std::memcpy(g_mem, g_first, ROOM); g_log = g_logs[i]; g_said = g_temps = g_live = 0; g_log[0] = 0; g_replies = seed * 0x85EBCA6Bu;
            if (i) result[1] = Told(); else { Dirt(seed % 2 ? 0x5A : 0xC3); __try { result[0] = Own(); } __except (1) { std::printf("case %d: the row crashed\nFAIL\n", seed); return 1; } std::memcpy(g_after, g_mem, ROOM); }
            live[i] = g_live; said[i] = g_said;
        }
        if (std::strcmp(g_logs[0], g_logs[1]) || said[0] != said[1]) { std::printf("case %d: other calls\n-- row\n%s-- told\n%s", seed, g_logs[0], g_logs[1]); ++g_bad; }
        for (i = 0; i < ROOM; ++i) if (g_after[i] != g_mem[i]) { std::printf("case %d: object %d+%x other byte\n", seed, i / STEP, i % STEP); ++g_bad; break; }
        if (result[0] != result[1] || live[0] != live[1]) { std::printf("case %d: answer %ld, wanted %ld; live pointers %d, wanted %d\n", seed, result[0], result[1], live[0], live[1]); ++g_bad; }
        if (g_bad) break; ++answers[result[1] & 3]; if (g_seen < g_said) g_seen = g_said; if (g_least > g_said) g_least = g_said;
    }
    CHECK(answers[1] > 1 && answers[0] > 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008771a0_TEST PASS\n");
    return 0;
}
