// Behaviour test for 0x006E11F0 CTCDParticleEmitter::Create(long, long, float, const C3DVector&, bool), one file with the row's own text (it names a variable of the unnamed namespace of its file): a thing with an interpolating emitter is made on the map of the position; without an emitter it waits FPS * 0.9 frames with its creation parameters, or is killed when the load is forced.
// The row's own code, optimised as in the row (optimize("gty")) while the test is not. Its headers are read first: some end with optimize("", on).
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_WORLDMAP
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_MOVEPLAYERPOS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE_PASS33
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_INTERPOLATED_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTC_DRIVER_BASE
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
#pragma optimize("gty", on)
#include "../src/compiled/00/6e/CTCDParticleEmitter_Create_006e11f0.cpp"
#pragma optimize("", on)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECK2(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
#define CHECKV(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fflush(stdout); exit(1); } } while (0)
namespace { const CRightHandedSet DEFAULT_RHSET; }                                                 // 0x01380104, a variable of the file; main gives it six different numbers
static const float g_axes[6] = { 1.5f, 2.5f, 3.5f, 4.5f, 5.5f, 6.5f };
static char g_log[64]; static void Log(char c) { size_t n = strlen(g_log); CHECKV(n < 60); g_log[n] = c; g_log[n + 1] = 0; }     // one letter for each call, in order
static char g_position[12]; static char g_manager[4]; static char g_emitter[4]; static void* g_created;
static char g_block[0x4C]; static bool g_noMemory;
void* __cdecl operator new(unsigned int size) { Log('n'); CHECKV(size == 0x4C); return g_noMemory ? 0 : g_block; }             // the creation parameters have 76 bytes
extern "C" { long TestFPS; }
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_TestFPS")
extern "C" void* __fastcall Manager() { Log('m'); return g_manager; }
#pragma comment(linker, "/alternatename:?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ=@Manager@0")
static char g_object[0x48 + 8];                                                                    // the emitter component: type +0x10, frames left +0x38, creation parameters +0x3C, flags +0x44
extern "C" void __fastcall SetEmitter(void* self, int, void* emitter) { Log('S'); CHECKV(self == g_object && emitter == g_emitter); }
#pragma comment(linker, "/alternatename:?SetPEmitter@CTCDParticleEmitter@@AAEXPAVCParticleEmitter@NParticleEngine@@@Z=@SetEmitter@12")
extern "C" void __fastcall Reset(void* self, int, void* block) { Log('R'); CHECKV(self == g_object + 0x3C && block == (g_noMemory ? 0 : g_block)); }
#pragma comment(linker, "/alternatename:?Reset@?$CCountedPointer@VCParticleCreationParameters@CTCDParticleEmitter@@@@QAEXPAVCParticleCreationParameters@CTCDParticleEmitter@@@Z=@Reset@12")
static long& At(void* p, int offset) { return *(long*)((char*)p + offset); }
static void Dirty() { long below[64]; memset(below, 0x5A, sizeof(below)); }                              // the stack that the row gets does not hold 0
static bool g_loading, g_forced; static long g_map; static long g_thing[0x40];                          // the thing: components +0x28 (bit 11 = particle emitter), emitter component +0x5C, physics +0x60
extern "C" void* __fastcall WorldMapOf(void*); extern "C" long __fastcall MapNumber(void* self, int, const void* position); extern "C" void __fastcall Construct(void* self, int, const void* parameters);
static void* g_worldTable[14]; static void* g_mapTable[17]; static void* g_physicsTable[4];
static void** g_world = g_worldTable; static void** g_worldMap = g_mapTable; static void** g_managerMap = g_mapTable; static void** g_physics = g_physicsTable;
extern "C" void* __fastcall WorldMapOf(void* self) { Log('w'); CHECKV(self == &g_world); return &g_worldMap; }
extern "C" long __fastcall MapNumber(void* self, int, const void* position) { Log('a'); CHECKV(self == &g_managerMap && position == g_position); return g_map; }
extern "C" long __fastcall Loading(void* self) { Log('l'); CHECKV(self == &g_worldMap); return 0x5A5A5A00 | (long)g_loading; }
#pragma comment(linker, "/alternatename:?IsLoadingAnyMap@CWorldMap@@QBE_NXZ=@Loading@4")
static long g_component[10]; static long g_things[11];                                                    // the game component has the world at +0x24, the thing manager the map at +0x28
extern "C" { void* TestGame = g_component; void* TestThings = g_things; }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_TestGame")
#pragma comment(linker, "/alternatename:?PCurrentThingManager@CThing@@0PAVCThingManager@@A=_TestThings")
static const void* g_name;
extern "C" void* __fastcall NewName(void* self, int, const char* text, long length) { Log('('); CHECKV(strcmp(text, "PARTICLE_EMITTER_NORMAL") == 0 && length == -1); g_name = self; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NewName@16")
extern "C" void __fastcall EndName(void* self) { Log(')'); CHECKV(self == g_name); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndName@4")
static char g_definitions[4];
extern "C" void* __fastcall Definitions() { Log('d'); return g_definitions; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Definitions@0")
extern "C" long __fastcall Definition(void* self, int, const void* name) { Log('g'); CHECKV(self == g_definitions && name == g_name); return 31; }
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@Definition@12")
extern "C" void* __fastcall MakeThing(long definition, long player, long map, long flag) { Log('t'); CHECKV(definition == 31 && player == 4 && map == g_map && (flag & 0xFF) == 1); return g_thing; }
#pragma comment(linker, "/alternatename:?Create@CThing@@SIPAV1@JJJ_N@Z=@MakeThing@16")
static const void* g_parameters;
extern "C" void* __fastcall PhysicsParameters(void* self, int, const void* position, const void* axes) { Log('['); CHECKV(position == g_position && memcmp(axes, g_axes, 24) == 0); g_parameters = self; return self; }
#pragma comment(linker, "/alternatename:??0CTCParamsPhysicsBase@@QAE@ABVC3DVector@@ABVCRightHandedSet@@@Z=@PhysicsParameters@16")
extern "C" void __fastcall EndPhysicsParameters(void* self) { Log(']'); CHECKV(self == g_parameters); }
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@EndPhysicsParameters@4")
extern "C" void __fastcall Construct(void* self, int, const void* parameters) { Log('C'); CHECKV(self == &g_physics && parameters == g_parameters); }
extern "C" long __fastcall Activate(void* self) { Log('A'); CHECKV(self == g_thing && At(g_object, 0x10) == 0 && (At(g_object, 0x44) >> 1 & 3) == (long)g_forced); return 1; }   // type 0, force and independent are set before
#pragma comment(linker, "/alternatename:?DoActivationSequence@CThing@@QAE_NXZ=@Activate@4")
extern "C" void* __fastcall MakeEmitter(void* self, int, long from, long to, float blend, const void* position, const void* axes, long force)
{
    Log('e'); CHECKV(self == g_manager && from == 11 && to == 22 && blend == 0.375f && position == g_position && memcmp(axes, g_axes, 24) == 0 && (force & 0xFF) == (long)g_forced); return g_created;
}
#pragma comment(linker, "/alternatename:?CreateInterpolatedEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JJMABVC3DVector@@ABVCRightHandedSet@@_N@Z=@MakeEmitter@32")
extern "C" void* __fastcall Parameters(void* self, int, long from, long to, float blend, const void* axes) { Log('P'); CHECKV(self == g_block && from == 11 && to == 22 && blend == 0.375f && memcmp(axes, g_axes, 24) == 0); return self; }
#pragma comment(linker, "/alternatename:??0CParticleCreationParameters@CTCDParticleEmitter@@QAE@JJMABVCRightHandedSet@@@Z=@Parameters@24")
extern "C" void __fastcall KillThing(void* self, int, long flag) { Log('K'); CHECKV(self == g_thing && (flag & 0xFF) == 0); }
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@KillThing@12")
extern "C" void* __fastcall CreateOf(long from, long to, float blend, const void* position, long force);
#pragma comment(linker, "/alternatename:@CreateOf@20=?Create@CTCDParticleEmitter@@SIPAVCThing@@JJMABVC3DVector@@_N@Z")
static bool Run(bool force, const char* calls, void* result, long flagsAfter, long framesAfter)
{
    char want[sizeof(g_object)]; memset(g_object, 0x5A, sizeof(g_object)); At(g_object, 0x44) = 0x5A5A5A5C; memcpy(want, g_object, sizeof(want));
    if (g_map > 0) At(want, 0x10) = 0; At(want, 0x44) = 0x5A5A5A00 | flagsAfter; At(want, 0x38) = framesAfter; g_log[0] = 0; g_forced = force || g_loading;
    Dirty(); void* got = CreateOf(11, 22, 0.375f, g_position, 0x5A5A5A00 | (long)force); if (strcmp(g_log, calls) != 0) printf("calls %s, expected %s\n", g_log, calls);
    return strcmp(g_log, calls) == 0 && got == result && memcmp(want, g_object, sizeof(want)) == 0;
}
int main()
{
    memcpy((void*)&DEFAULT_RHSET, g_axes, sizeof(g_axes)); TestFPS = 100; const long same = 0x5A5A5A5A;
    g_worldTable[13] = (void*)WorldMapOf; g_mapTable[16] = (void*)MapNumber; g_physicsTable[3] = (void*)Construct; g_component[9] = (long)&g_world; g_things[10] = (long)&g_managerMap;
    g_thing[0x28 / 4] = 0x800; g_thing[0x5C / 4] = (long)g_object; g_thing[0x60 / 4] = (long)&g_physics;
    g_map = 0; CHECK2(Run(false, "wla", 0, 0x5C, same)); g_map = -1; CHECK2(Run(true, "a", 0, 0x5C, same)); g_map = 7;             // no map there: nothing is made; a forced load does not ask for maps that load
    g_created = g_emitter; CHECK2(Run(false, "wla(dg)t[C]AmeS", g_thing, 0x58, same)); CHECK2(Run(true, "a(dg)t[C]AmeS", g_thing, 0x5A, same));      // made; bit 1 = force to load, bit 2 = independent object
    g_loading = true; CHECK2(Run(false, "wla(dg)t[C]AmeS", g_thing, 0x5A, same)); g_created = 0; CHECK2(Run(false, "wla(dg)t[C]AmeK", 0, 0x5A, same));   // a map loads: the load is forced
    g_loading = false; CHECK2(Run(true, "a(dg)t[C]AmeK", 0, 0x5A, same));                                                          // forced and not made: the thing goes
    CHECK2(Run(false, "wla(dg)t[C]AmenPR", g_thing, 0x59, 89)); TestFPS = 30; CHECK2(Run(false, "wla(dg)t[C]AmenPR", g_thing, 0x59, 26));            // not made: bit 0 = waiting, 100 * 0.9f is a little less than 90
    g_noMemory = true; CHECK2(Run(false, "wla(dg)t[C]AmenR", g_thing, 0x59, 26));                                                  // no memory: the pointer is reset to 0
    puts("006e11f0_TEST PASS"); return 0;
}
