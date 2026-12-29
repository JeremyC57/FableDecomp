// Links the row's object: CTCCarryable::SetAsCarriedBy. No carrier: the thing is put down at its place (physics on, thing scans on, map number of its position, mesh
// effects of the carrier gone); a carrier: physics off, thing scans by IncludeInThingScansWhenCarried of the definition (+0x4C), then the carrier's bypass filter, mesh
// effects, containment tracker, alpha, position and orientation go to the thing. Each case is compared with the calls in their order; the engine is bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
static long g_ifaces[8][2]; static int g_ifaceCount;
static void Interface(unsigned char* thing, long (*map)[2], int n, const long* types, void* const* components)      // the interface map (+0x44) of a thing and its bits (+0x20)
{
    int i; std::memset(thing + 0x20, 0, 0x24); At<void*>(thing, 0x44) = map; At<void*>(thing, 0x48) = map + n;
    for (i = 0; i < n; ++i) { map[i][0] = types[i]; map[i][1] = (long)components[i]; thing[0x20 + types[i] / 8] |= 1 << (types[i] % 8); }
}
struct Vector { float X, Y, Z; };
extern "C" void __fastcall Row(void* self, int, void* carrier);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?SetAsCarriedBy@CTCCarryable@@AAEXPAVCTCCarrying@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z=@Bound@12")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?SetAlpha@CTCGraphicAppearance@NGraphicAppearance@@QAEXE@Z=@SetAlpha@12")
#pragma comment(linker, "/alternatename:?OnThingCarried@CTCVolumeContainmentTracker@@QAEXAAVCThing@@@Z=@Contained@12")
#pragma comment(linker, "/alternatename:?InheritMeshEffectsFromCarrier@CTCGraphicAppearance@NGraphicAppearance@@QAEXPBV12@@Z=@EffectsFrom@12")
#pragma comment(linker, "/alternatename:?ResetAllCarriedThingsAsBypassFilter@CTCCarrying@@QAEXXZ=@Bypass@8")
#pragma comment(linker, "/alternatename:?RemoveAllMeshEffectsInheritedFromCarrier@CTCGraphicAppearance@NGraphicAppearance@@QAEXXZ=@EffectsGone@8")
#pragma comment(linker, "/alternatename:?SetCurrentMapNumber@CThing@@QAEXJ@Z=@SetMap@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Position@8")
#pragma comment(linker, "/alternatename:?GetWorldMap@CTCBase@@IAEAAVCWorldMap@@XZ=@WorldMap@8")
#pragma comment(linker, "/alternatename:?SetThingScanInclusion@CThing@@QAEX_N@Z=@Scan@12")
#pragma comment(linker, "/alternatename:?UpdateCarriedPosition@CTCCarryable@@QAEX_N@Z=@PutDown@12")
#pragma comment(linker, "/alternatename:?ClearAllWeaponTrails@CTCWeaponTrail@@QAEXXZ=@ClearTrails@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
static char g_log[64], g_want[64]; static int g_logs, g_wants; static void Log(char c) { g_log[g_logs++] = c; g_log[g_logs] = 0; } static void Want(char c) { g_want[g_wants++] = c; g_want[g_wants] = 0; }
static unsigned char g_self[0x30], g_carrier[0x30], g_thing[0x100], g_bearer[0x100], g_graphic[0x80], g_bearerGraphic[0x80]; static char g_trail, g_tracker; static void *g_physics[8], *g_bearerPhysics[8], *g_map[2]; static char g_rhset; static Vector g_place = { 12.75f, -3.5f, 9 };
static Def g_base, g_def; static long g_index = 4711; static bool g_known;
extern "C" long* __fastcall Bound(void** self, int, const long* key) { long* p = (long*)self[0]; while (p != (long*)self[1] && *p < *key) p += 2; return p; }
static long* __fastcall FindSub(Def* self, int, const char** name) { CHECK(self == &g_base && std::strcmp(*name, "CCarryableDef") == 0); return g_known ? &g_index : 0; }
extern "C" Def** __fastcall DefOf(void* self, int, Def** result, long index) { CHECK(self == g_thing && index == 4711); ++g_def.References; *result = &g_def; return result; }
extern "C" void __fastcall ClearTrails(void* self, int) { CHECK(self == &g_trail); Log('t'); }
extern "C" void __fastcall PutDown(void* self, int, bool now) { CHECK(self == g_self && now); Log('u'); }
extern "C" void __fastcall Scan(void* self, int, bool on) { CHECK(self == g_thing); Log(on ? 'S' : 's'); }
extern "C" void* __fastcall WorldMap(void* self, int) { CHECK(self == g_self); Log('w'); return g_map; }
extern "C" const Vector* __fastcall Position(void* self, int) { CHECK(self == g_thing); return &g_place; }
extern "C" void __fastcall SetMap(void* self, int, long number) { CHECK(self == g_thing && number == 37); Log('n'); }
extern "C" void __fastcall EffectsGone(void* self, int) { CHECK(self == g_graphic); Log('g'); }
extern "C" void __fastcall EffectsFrom(void* self, int, void* other) { CHECK(self == g_graphic && other == g_bearerGraphic); Log('i'); }
extern "C" void __fastcall Bypass(void* self, int) { CHECK(self == g_carrier); Log('b'); }
extern "C" void __fastcall Contained(void* self, int, void* thing) { CHECK(self == &g_tracker && thing == g_thing); Log('c'); }
extern "C" void __fastcall SetAlpha(void* self, int, unsigned char alpha) { CHECK(self == g_graphic && alpha == 0x9C); Log('a'); }
static long __fastcall MapNumber(void* self, int, const long* at) { CHECK(self == g_map && at[0] == 12 && at[1] == -3); Log('m'); return 37; }
static void __fastcall Still(void* self, int) { CHECK(self == g_physics); Log('r'); }
static void __fastcall Physics(void* self, int, bool on) { CHECK(self == g_physics); Log(on ? 'P' : 'p'); }
static void __fastcall SetPlace(void* self, int, const void* place) { CHECK(self == g_physics && place == g_bearerPhysics + 3); Log('x'); }
static const void* __fastcall Orientation(void* self, int) { CHECK(self == g_bearerPhysics); Log('o'); return &g_rhset; }
static void __fastcall SetOrientation(void* self, int, const void* set) { CHECK(self == g_physics && set == &g_rhset); Log('O'); }
int main()
{
    void *table[24], *physics[96], *map[24]; int c, i; static const long types[2] = { 0x4C, 0x90 }, others[2] = { 0x4D, 0x75 }; static long maps[2][2][2]; void* parts[2];
    for (i = 0; i < 24; ++i) table[i] = map[i] = (void*)WrongSlot; for (i = 0; i < 96; ++i) physics[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x38 / 4] = (void*)FindSub; map[0x44 / 4] = (void*)MapNumber;
    physics[0x140 / 4] = (void*)Still; physics[0x90 / 4] = (void*)Physics; physics[0x7C / 4] = (void*)SetPlace; physics[0x120 / 4] = (void*)Orientation; physics[0x80 / 4] = (void*)SetOrientation; g_physics[0] = g_bearerPhysics[0] = physics; g_map[0] = map;
    for (c = 0; c < 256; ++c) {
        bool carried = (c & 1) != 0, trail = (c & 2) != 0, graphic = (c & 4) != 0 || carried, bearerGraphic = (c & 8) != 0, tracker = (c & 16) != 0, include = (c & 32) != 0, bypass = (c & 64) != 0, held = (c & 128) != 0; unsigned char was[0x30];
        g_known = !(c & 4); g_logs = g_wants = 0; g_log[0] = g_want[0] = 0; g_deletes = 0; g_strings = g_stringsGone = 0;
        std::memset(g_thing, 0x5A, sizeof(g_thing)); parts[0] = &g_trail; parts[1] = &g_map; Interface(g_thing, maps[0], 2, types, parts); if (!trail) g_thing[0x29] &= ~0x10; At<void*>(g_thing, 0x60) = g_physics; At<void*>(g_thing, 0x64) = graphic ? g_graphic : 0; At<void*>(g_thing, 0x70) = &g_base;
        std::memset(g_bearer, 0x5A, sizeof(g_bearer)); parts[0] = &g_map; parts[1] = &g_tracker; Interface(g_bearer, maps[1], 2, others, parts); if (!tracker) g_bearer[0x2E] &= ~0x20; At<void*>(g_bearer, 0x60) = g_bearerPhysics; At<void*>(g_bearer, 0x64) = bearerGraphic ? g_bearerGraphic : 0;
        std::memset(&g_base, 0, sizeof(Def)); std::memset(&g_def, 0, sizeof(Def)); g_base.Table = g_def.Table = table; g_base.References = 5; g_base.Manager = g_thing; g_def.References = held; At<char>(&g_def, 0x4C) = include;
        std::memset(g_self, 0x5A, sizeof(g_self)); At<void*>(g_self, 4) = g_thing; std::memset(g_carrier, 0x5A, sizeof(g_carrier)); At<void*>(g_carrier, 4) = g_bearer; g_carrier[0x1C] = bypass; std::memset(g_graphic, 0, sizeof(g_graphic)); g_graphic[0x59] = 0x41; g_bearerGraphic[0x59] = 0x33; g_bearerGraphic[0x5A] = 0x9C; g_bearerGraphic[0x5B] = 0x44;
        std::memcpy(was, g_self, sizeof(was)); At<void*>(was, 0x10) = carried ? g_carrier : 0;
        if (trail) Want('t');
        if (!carried) { Want('u'); Want('r'); Want('P'); Want('S'); Want('w'); Want('m'); Want('n'); if (graphic) Want('g'); }
        else { Want('p'); Want(g_known && include ? 'S' : 's'); if (bypass) Want('b'); if (bearerGraphic) Want('i'); if (tracker) Want('c'); if (bearerGraphic) Want('a'); Want('x'); Want('o'); Want('O'); Want('r'); }
        Row(g_self, 0, carried ? g_carrier : 0);
        CHECK(std::strcmp(g_log, g_want) == 0); CHECK(std::memcmp(was, g_self, sizeof(was)) == 0); CHECK(g_graphic[0x59] == (carried ? 0x43 : 0x41));
        CHECK(g_def.References == held && g_base.References == 5 && g_deletes == (carried && g_known && !held) && g_strings == carried && g_stringsGone == carried);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00705d40_TEST PASS\n");
    return 0;
}
