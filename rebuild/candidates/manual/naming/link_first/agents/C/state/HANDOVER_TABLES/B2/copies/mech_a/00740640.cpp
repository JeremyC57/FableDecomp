// NCreatureMode::CModeThunderLightningStorm::CModeThunderLightningStorm(CThing&) -- CModeStandBase(thing), the "LIGHTNING_STORM" group filter, two empty beam-emitter vectors, three empty effect pointers, null def, empty hit list
// Leaf: ??0CModeThunderLightningStorm@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (PLAN7 Q2, 2026-12-18): port onto the shared header engine/NCreatureMode_CModeThunderLightningStorm.h (the SummonerSummon 0x008CC0B0 /
//   ScreamerSuperAttack 0x008AC3F0 recipe), whose declaration gives the self its PDB spelling
//   ??0CModeThunderLightningStorm@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; symbol map P1 cf,cdxr). Was the pointer form
//   ...@@QAE@PAVCThing@@@Z on the row-local CCharString / CCRC / CAnimFilterOfGroup / CIntelligentPointer / STLport vector / CModeStandBase /
//   CDefPointer models, which go.
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00740640, 224 bytes (`ret 4`). Vtable 0x01267DF4 (NCreatureMode::CModeThunderLightningStorm).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Layout (PDB 0xD4; retail shifts by 4 per STLport vector, 12 bytes not 16): Filter +0x68,
// LightningBeamParticleEmitters +0x74, LightningBeamEndParticleEmitters +0x80, PSkyBeam +0x8c, PCreatorEffect +0x94,
// PHandGlow +0x9c, PLightningStormDef +0xa4, HitThings +0xa8; MainBeamsCreated/Timer/StormRotation/StormRadius/
// LoopingSound follow and are left for OnActivate.
// Shape: every zero word comes from the edi the CRC null test zeroed; the effect pointers are default-built
// CIntelligentPointer<CThing> (base ctor + vptr) addressed through ebx.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // 0x0041CCE4 as in Fable.exe
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeThunderLightningStorm.h"

namespace NCreatureMode {
CModeThunderLightningStorm::CModeThunderLightningStorm(CThing& thing)
    : CModeStandBase(thing)
    , Filter("LIGHTNING_STORM")
{
}
}
