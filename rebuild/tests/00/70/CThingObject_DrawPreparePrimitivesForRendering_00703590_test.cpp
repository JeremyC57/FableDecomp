// Behaviour test for 0x00703590: CThingObject::DrawPreparePrimitivesForRendering(info) -- weapon trail, stock item, tavern game, then the graphic appearance at the place of the carrier or at its own
// Every combination of the components, with numbers just below and above in the map; carried or not; the two interpolators go from call to call and are destroyed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(void* self, void*, const void* info);
#pragma comment(linker, "/alternatename:@Function@12=?DrawPreparePrimitivesForRendering@CThingObject@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z")
extern "C" { bool g_trails[2]; }
struct Entry { long type; void* component; };
static void SetMap(unsigned char* thing, Entry* entry, int count) { At<Entry*>(thing, 0x44) = entry; At<Entry*>(thing, 0x48) = entry + count; At<Entry*>(thing, 0x4C) = entry + count; memset(thing + 0x50, 0, 4); }
static void SetBit(unsigned char* thing, int type, bool on) { unsigned char mask = (unsigned char)(1 << (type & 7)); if (on) thing[0x20 + type / 8] |= mask; else thing[0x20 + type / 8] &= ~mask; }
static unsigned char g_thing[0xA0]; static struct { long word; float time; } g_info = { 0, 0.625f }; static void *g_table[0x30], *g_physicsTable[0x30]; static struct Part { void** table; long rest[3]; void* carrier; } g_part[16]; static void** g_physics = g_physicsTable; static long g_appearance; static bool g_base; static unsigned char *g_position, *g_orientation; static int g_made;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall PartDraw(Part* self, void*, const void* info) { CHECK(info == &g_info); Log(self == &g_part[4] ? "stock" : self == &g_part[13] ? "game" : "?"); }
static void __fastcall SetPosition(void* self, void*, const void* position) { CHECK(self == &g_physics && position == g_position + 0x10); Log("setpos"); }
static void __fastcall SetSet(void* self, void*, const void* set) { CHECK(self == &g_physics && set == g_orientation + 0x1C); Log("setrhs"); }
extern "C" bool __fastcall Base(void* self, void*, const void* info) { CHECK(self == g_thing && info == &g_info); Log("base"); return g_base; }
extern "C" void __fastcall Trail(const Part* self, void*, const void* info) { CHECK(self == &g_part[1] && info == &g_info); Log("trail"); }
extern "C" void* __fastcall Construct(unsigned char* self) { if (g_made++) g_orientation = self; else g_position = self; At<long>(self, 0) = 1; return self; }
extern "C" void __fastcall Destroy(unsigned char* self) { CHECK(self == (--g_made ? g_orientation : g_position)); }
extern "C" bool __fastcall CarriedInfo(const Part* self, void*, void* position, void* orientation, float time) { CHECK(self == &g_part[7] && position == g_position && orientation == g_orientation && time == 0.625f && At<long>(g_position, 0) != 1 && At<long>(g_orientation, 0) != 1); Log("carried"); return true; }
extern "C" void __fastcall Particles(Part* self, void*, float time) { CHECK(self == &g_part[10] && time == 0.625f); Log("particles"); }
extern "C" void __fastcall OwnPosition(const void* self, void*, void* position) { CHECK(self == &g_physics && position == g_position); Log("ownpos"); }
extern "C" void __fastcall OwnOrientation(const void* self, void*, void* orientation) { CHECK(self == &g_physics && orientation == g_orientation); Log("ownrhs"); }
extern "C" void __fastcall Draw(void* self, void*, const void* info, const void* position, const void* orientation) { CHECK(self == &g_appearance && info == &g_info && position == g_position && orientation == g_orientation && g_made == 2); Log("draw"); }
#pragma comment(linker, "/alternatename:?GDrawWeaponTrails@@3_NA=_g_trails")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z=@Base@12")
#pragma comment(linker, "/alternatename:?DrawAddWeaponTrails@CTCWeaponTrail@@QBEXABVCEnginePrimitivePrepareInfo@@@Z=@Trail@12")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@Construct@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:?GetCarriedPositionInfo@CTCCarryable@@QBE_NAAVC3DPositionInterpolator@@AAVC3DOrientationInterpolator@@M@Z=@CarriedInfo@20")
#pragma comment(linker, "/alternatename:?UpdateAttachedParticles@CTCParticleAttachmentTracker@@QAEXM@Z=@Particles@12")
#pragma comment(linker, "/alternatename:?GetPositionInterpolator@CTCPhysicsBase@@QBEXAAVC3DPositionInterpolator@@@Z=@OwnPosition@12")
#pragma comment(linker, "/alternatename:?GetOrientationInterpolator@CTCPhysicsBase@@QBEXAAVC3DOrientationInterpolator@@@Z=@OwnOrientation@12")
#pragma comment(linker, "/alternatename:?Draw@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitivePrepareInfo@@ABVC3DPositionInterpolator@@ABVC3DOrientationInterpolator@@@Z=@Draw@20")
int main()
{
    char* const level = Here();
    static const long types[] = { 0x46, 0x47, 0x48, 0x4B, 0x4C, 0x4D, 0x53, 0x54, 0x55, 0xCE, 0xCF, 0xD0, 0xD7, 0xD8, 0xD9 }; static const int parts[] = { 6, 7, 8, 0, 1, 2, 3, 4, 5, 12, 13, 14, 9, 10, 11 }; Entry entry[15]; int i;
    for (i = 0; i < 0x30; ++i) g_table[i] = g_physicsTable[i] = (void*)Wrong; g_table[0x2C / 4] = (void*)PartDraw; g_physicsTable[31] = (void*)SetPosition; g_physicsTable[32] = (void*)SetSet; for (i = 0; i < 15; ++i) { entry[i].type = types[i]; entry[i].component = &g_part[parts[i]]; g_part[i].table = g_table; }
    for (int k = 0; k < 512; ++k) { const bool trails = k & 1, trail = (k & 2) != 0, stock = (k & 4) != 0, game = (k & 8) != 0, carryable = (k & 16) != 0, carried = (k & 32) != 0, particles = (k & 64) != 0, look = (k & 128) != 0; g_base = (k & 256) == 0; memset(g_thing, k & 1 ? 0xFF : 0, sizeof g_thing); g_trails[0] = trails; g_trails[1] = !trails; g_made = 0;
        SetBit(g_thing, 0x4C, trail); SetBit(g_thing, 0x54, stock); SetBit(g_thing, 0xCF, game); SetBit(g_thing, 0x47, carryable); SetBit(g_thing, 0xD8, particles); SetMap(g_thing, entry, 15); g_part[7].carrier = carried ? &g_part[0] : 0; At<void*>(g_thing, 0x60) = &g_physics; At<void*>(g_thing, 0x64) = look ? &g_appearance : 0;
        char want[200]; strcpy(want, "base "); if (g_base) { if (trails && trail) strcat(want, "trail "); if (stock) strcat(want, "stock "); if (game) strcat(want, "game "); if (carryable && carried) { strcat(want, "carried setpos setrhs "); if (particles) strcat(want, "particles "); } else strcat(want, "ownpos ownrhs "); if (look) strcat(want, "draw "); }
        Dirty(); CHECK(Function(g_thing, 0, &g_info) == g_base && g_made == 0); EXPECT(want); }
    CHECK(Here() == level);
    printf(g_fails ? "00703590_TEST FAIL\n" : "00703590_TEST PASS\n");
    return g_fails ? 1 : 0;
}
