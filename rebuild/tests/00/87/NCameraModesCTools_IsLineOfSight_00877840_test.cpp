// Links the row's object: NCameraModes::CTools::IsLineOfSight(things, from, to, place, direction, size, thing, tests, camera). A ray longer than the limit is held against the things (tests 9), the themes (4, 10 hex) and the
// land (2). The nearest hit gives place, direction and the size of its kind (+10 mesh, +14 creature, +18 land, +1C theme); the answer is whether nothing was hit. The search of the things stands in the row's object; the test puts its own in its place.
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
extern "C" extern const float g_limit = 0.5f;
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_limit")
static bool Hit(const char* what, void* self, void* from, void* to, float* place, float* way, int flag)
{
    int i; Say("%s of %s from %s to %s, %d\n", what, Val((long)self), Val((long)from), Val((long)to), flag); for (i = 0; i < 3; ++i) { place[i] = Reply(200) * 0.25f - 25; way[i] = Reply(200) * 0.5f; } return Reply(3) != 0;
}
extern "C" long __fastcall Things(void* self, int, void* things, void* from, void* to, float* place, float* way, void** thing, long camera, long tests)
{
    Say("things %s, tests %ld\n", Val((long)things), tests); bool r = Hit("things", self, from, to, place, way, (Byte)camera); *thing = At(5 + Reply(4)); return r ? 0x5A5A01 : 0x5A5A00;
}
extern "C" void __cdecl RealThings();
#pragma comment(linker, "/alternatename:_RealThings=?GetThingPointIntersectionFromTo@CTools@NCameraModes@@QBE_NABV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@ABVC3DVector@@1AAV5@2PAPBVCThing@@_NW4ELOSTest@12@@Z")
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
static void Jump(void* from, void* to) { unsigned long old; Byte* p = (Byte*)from; VirtualProtect(p, 5, 0x40, &old); p[0] = 0xE9; *(long*)(p + 1) = (Byte*)to - p - 5; }
static void Patches()                                                                  // these stand in the row's object; the test puts a jump to its own at their start
{
    static bool done = false; if (done) return; done = true;
    Jump(RealThings, Things);
}
extern "C" long __fastcall Theme(void* self, int, void* from, void* to, float* place, float* way, long first) { return Hit("theme", self, from, to, place, way, (Byte)first) ? 0x5A5A01 : 0x5A5A00; }
#pragma comment(linker, "/alternatename:?GetThemePointIntersectionFromTo@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1_N@Z=@Theme@28")
extern "C" long __fastcall Land(void* self, int, void* from, void* to, float* place, float* way, long camera) { return Hit("land", self, from, to, place, way, (Byte)camera) ? 0x5A5A01 : 0x5A5A00; }
#pragma comment(linker, "/alternatename:?GetLandscapePointIntersectionFromTo@CTools@NCameraModes@@QBE_NABVC3DVector@@0AAV3@1_N@Z=@Land@28")
extern "C" Byte __fastcall Row(void* self, int, void* things, void* from, void* to, void* place, void* way, void* size, void* thing, long tests, long camera);
#pragma comment(linker, "/alternatename:@Row@44=?IsLineOfSight@CTools@NCameraModes@@QBE_NABV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@ABVC3DVector@@1AAV5@2AAMPAPBVCThing@@W4ELOSTest@12@_N@Z")
static long g_tests, g_camera;
static void Setup()
{
    int i; Patches(); g_tests = Any(32); g_camera = Any(2); for (i = 0; i < 4; ++i) F(At(0), 0x10 + 4 * i) = 1 + i * 3 + Any(8) * 0.25f; for (i = 0; i < 3; ++i) { F(At(1), 4 * i) = Any(40) * 0.5f; F(At(2), 4 * i) = Any(6) ? Any(40) * 0.5f : F(At(1), 4 * i); }
    if (!Any(6)) { for (i = 0; i < 3; ++i) F(At(2), 4 * i) = F(At(1), 4 * i); F(At(2), 4 * Any(3)) += Any(8) * 0.125f; } for (i = 5; i < 9; ++i) W(At(i), 0x6c) = Any(2) ? 0xff : 0xf7;
}
static long Own() { return Row(At(0), 0, At(9), At(1), At(2), At(3), At(3) + 0x10, At(3) + 0x20, At(3) + 0x30, g_tests, g_camera); }
static float Far(const float* a, const float* b) { float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2]; return x * x + y * y + z * z; }
static long Told()
{
    float *from = (float*)At(1), *to = (float*)At(2), place[3], way[3], best[7]; void *thing, *found = 0; bool any = false; int kind, i;
    if (Far(from, to) <= 0.25f) return 1;
    for (kind = 0; kind < 4; ++kind) {
        bool hit; float size;
        if (kind == 0) { if (!(g_tests & 9)) continue; hit = (Byte)Things(At(0), 0, At(9), from, to, place, way, &thing, g_camera, g_tests) != 0; size = F(At(0), W(thing, 0x6c) & 8 && g_tests & 8 ? 0x14 : 0x10); }
        else if (kind == 3) { if (!(g_tests & 2)) continue; hit = (Byte)Land(At(0), 0, from, to, place, way, g_camera) != 0; size = F(At(0), 0x18); }
        else { if (!(g_tests & (kind == 1 ? 4 : 0x10))) continue; hit = (Byte)Theme(At(0), 0, from, to, place, way, kind == 1) != 0; size = F(At(0), 0x1c); }
        if (!hit) continue; if (kind == 0) found = thing;
        if (!any || Far(place, from) < Far(best, from)) { for (i = 0; i < 3; ++i) { best[i] = place[i]; best[3 + i] = way[i]; } best[6] = size; }
        any = true;
    }
    if (!any) return 1; for (i = 0; i < 3; ++i) { F(At(3), 4 * i) = best[i]; F(At(3), 0x10 + 4 * i) = best[3 + i]; } F(At(3), 0x20) = best[6]; W(At(3), 0x30) = (long)found; return 0;
}
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?GetBoundingSphere@CTCHitLocations@@QBEXAAVC3DVector@@AAM_N@Z=_Never")
#pragma comment(linker, "/alternatename:?IsThingAbleToComeBetweenCameraAndObservedThing@CThingPhysical@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:??1CPhysicsMeshObject@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetCameraPhysicsMeshObject@CTCCameraCollision@@QBE?AVCPhysicsMeshObject@@XZ=_Never")
#pragma comment(linker, "/alternatename:?HasCameraPhysicsMeshObject@CTCCameraCollision@@QBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetPCombatFirstHitLocationIntersectionWithFiniteLine@CTCHitLocations@@QBEPBVCHitLocation@NHitLocations@@ABVC3DVector@@0AAV4@1M@Z=_g_nothing")
#pragma comment(linker, "/alternatename:?GetPointIntersectionFromTo@CPhysicsMeshObject@@QBE_NABVC3DVector@@0AAVCMeshIntersectionData@@@Z=_g_nothing")
enum { CASES = 300 }; static int g_seen = 0, g_least = 1 << 30;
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
    std::printf("00877840_TEST PASS\n");
    return 0;
}
