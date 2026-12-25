// NCreatureMode::CModeScorpionKingTailPlunge::CModeScorpionKingTailPlunge(CThing*) -- CModeStandBase(thing), the "TAIL_PLUNGE" group filter, empty target / tail / dust-trail pointers, PCreature = the owner
// Leaf: ??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH58 rM4, 2026-12-07; R56-3): the constructor self respelt from the made-up `CThing*` form to the PDB ??0CModeScorpionKingTailPlunge@NCreatureMode@@QAE@AAVCThing@@@Z
//   (Ego_r + FableWin); signature only (R37-2 / R51-C), the same pointer passed on. Bytes unchanged.
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D81F0, 180 bytes (`ret 4`). Vtable 0x01285860 = NCreatureMode::CModeScorpionKingTailPlunge
// (rtti-vtables.tsv; the manifest's "CModeJackOfBladesFlash" label is propagated from the 0x8D7E60 twin).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Layout (PDB 0xBC, byte-packed: the class is compiled under pack(1), so the pointers sit at odd offsets
// +0xa1/+0xa9/+0xb1 exactly as the retail stores show): RecoveryCount +0x68, DustEffectCounter +0x6c, SpikeTime +0x70,
// SpikeDecisionTime +0x74, Filter +0x78, PCreature +0x84, bRecovering +0x88, TargetPos +0x89, TailPos +0x95,
// PTarget +0xa1 (CIntelligentPointer<CThingCreatureBase>), PTailEmitter +0xa9, PDustTrailEmitter +0xb1.
// Shape: as the Jack-of-Blades flash mode: PCreature is the ctor-body assignment stored last from ebx.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeScorpionKingTailPlunge.h in place of the local copies; the class table 0x01285860 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeScorpionKingTailPlunge.h"
namespace NCreatureMode {
CModeScorpionKingTailPlunge::CModeScorpionKingTailPlunge(CThing& thing)
    : CModeStandBase(thing), Filter("TAIL_PLUNGE")
{
    PCreature = (CThingCreatureBase*)&thing;
}
}
