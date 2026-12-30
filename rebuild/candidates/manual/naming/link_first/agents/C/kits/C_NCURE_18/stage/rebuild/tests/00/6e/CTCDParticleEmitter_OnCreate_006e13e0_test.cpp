// Behaviour test for 0x006E13E0 CTCDParticleEmitter::OnCreate(), one file with the row's own text (it names a variable of the unnamed namespace of its file): the thing of an emitter that is not independent leaves the scans, the attachments go, and the emitter is made with the default axes; without an emitter the component waits FPS * 0.9 frames and keeps the creation parameters.
// The row's own code, optimised as in the row (optimize("gty")) while the test is not. Its headers are read first: some end with optimize("", on).
#define FABLE_RETAIL_CTHING_SETTHINGSCANINCLUSION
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
#define FABLE_RETAIL_CTHING_CREATE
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
#include "../src/compiled/00/6e/CTCDParticleEmitter_OnCreate_006e13e0.cpp"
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
bool g_bParticlesEnabled;
static char g_parent[4];
extern "C" void __fastcall ScanInclusion(void* self, int, long value) { Log('i'); CHECKV(self == g_parent && (value & 0xFF) == 0); }
#pragma comment(linker, "/alternatename:?SetThingScanInclusion@CThing@@QAEX_N@Z=@ScanInclusion@12")
extern "C" void __fastcall ClearAll(void* self) { Log('c'); CHECKV(self == g_object); }
#pragma comment(linker, "/alternatename:?ClearAttachments@CTCDParticleEmitter@@IAEXXZ=@ClearAll@4")
extern "C" void* __fastcall Position(void* self) { Log('p'); CHECKV(self == g_parent); return g_position; }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Position@4")
static long g_force;
extern "C" void* __fastcall MakeEmitter(void* self, int, long id, const void* position, long force, const float* axes)
{
    Log('e'); CHECKV(self == g_manager && id == 77 && position == g_position && (force & 0xFF) == g_force);
    CHECKV(axes[0] == 0 && axes[1] == 0 && axes[2] == 1 && axes[3] == 0 && axes[4] == 1 && axes[5] == 0); return g_created;          // up is z, forward is y
}
#pragma comment(linker, "/alternatename:?CreateEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JABVC3DVector@@_NABVCRightHandedSet@@@Z=@MakeEmitter@24")
extern "C" void* __fastcall Parameters(void* self, int, long id, const void* axes) { Log('P'); CHECKV(self == g_block && id == 77 && axes == &DEFAULT_RHSET); return self; }
#pragma comment(linker, "/alternatename:??0CParticleCreationParameters@CTCDParticleEmitter@@QAE@JABVCRightHandedSet@@@Z=@Parameters@16")
extern "C" void __fastcall OnCreateOf(void* self);
#pragma comment(linker, "/alternatename:@OnCreateOf@4=?OnCreate@CTCDParticleEmitter@@UAEXXZ")
static bool Run(long flags, long id, const char* calls, long flagsAfter, long framesAfter)
{
    char want[sizeof(g_object)]; memset(g_object, 0x5A, sizeof(g_object)); At(g_object, 4) = (long)g_parent; At(g_object, 0x10) = id; At(g_object, 0x44) = 0x5A5A5A00 | flags;
    memcpy(want, g_object, sizeof(want)); At(want, 0x44) = 0x5A5A5A00 | flagsAfter; At(want, 0x38) = framesAfter; g_log[0] = 0; g_force = flags >> 1 & 1;
    Dirty(); OnCreateOf(g_object); if (strcmp(g_log, calls) != 0) printf("calls %s, expected %s\n", g_log, calls);
    return strcmp(g_log, calls) == 0 && memcmp(want, g_object, sizeof(want)) == 0;
}
int main()
{
    memcpy((void*)&DEFAULT_RHSET, g_axes, sizeof(g_axes)); TestFPS = 100; const long same = 0x5A5A5A5A;
    g_bParticlesEnabled = false; CHECK2(Run(0x50, 77, "ic", 0x50, same)); CHECK2(Run(0x54, 77, "c", 0x54, same));           // particles off: only the scans and the attachments; bit 2 = independent object
    g_bParticlesEnabled = true; CHECK2(Run(0x50, 0, "ic", 0x50, same));                                                      // no type
    g_created = g_emitter; CHECK2(Run(0x50, 77, "icpmeS", 0x50, same)); CHECK2(Run(0x56, 77, "cpmeS", 0x56, same));          // made; bit 1 = force to load
    g_created = 0; CHECK2(Run(0x50, 77, "icpmenPR", 0x51, 89)); CHECK2(Run(0x52, 77, "icpmenPR", 0x53, 89));                 // not made: bit 0 = waiting, 100 * 0.9f is a little less than 90
    TestFPS = 30; CHECK2(Run(0x50, 77, "icpmenPR", 0x51, 26)); TestFPS = 25; CHECK2(Run(0x50, 77, "icpmenPR", 0x51, 22));
    g_noMemory = true; CHECK2(Run(0x50, 77, "icpmenR", 0x51, 22));                                                           // no memory: the pointer is reset to 0
    puts("006e13e0_TEST PASS"); return 0;
}
