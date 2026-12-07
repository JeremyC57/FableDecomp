// NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::Alloc(CThing& thing) -- the creature-mode factory: a new CModeIceTrollGroundSmashIcicleAssault(thing)
//   (operator new(0x9C) 0x00BFEA1A, null-checked, the out-of-line constructor 0x00743BE0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743F90, 34 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound).
//   Ctor ??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; the landed row's self after run rM4).
// Model: the shared header engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h (PASS30 class, sizeof 0x9C asserted = the operator new size),
//   with the add-only opt-in FABLE_RETAIL_ICICLE_ASSAULT_ALLOC_DECLS (ctor, GetType, Alloc declarations; agent BEH58).
// Preamble: the landed includer 0x008E2E00 (CIcicleData ctor), less its copy-ctor macro.
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_ICICLE_ASSAULT_ALLOC_DECLS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* FABLE_FASTCALL CModeIceTrollGroundSmashIcicleAssault::Alloc(CThing& thing)
{
    return new CModeIceTrollGroundSmashIcicleAssault(thing);
}
}