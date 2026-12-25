// NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CModeIceTrollGroundSmashIcicleAssault(CThing* thing, CThing* target) -- as 0x00743BE0 with PTarget = target
// Leaf: ??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@0@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C7C00, 184 bytes (`ret 8`). Vtable 0x01268774 (NCreatureMode::CModeIceTrollGroundSmashIcicleAssault).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90;
// CCharString(const char*, long) 0x0099EBF0, CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0.
// Layout (PDB 0xA4; retail 0x9C, the two STLport vectors are 12 bytes): PTarget +0x68 (CIntelligentPointer<CThing>,
// vtable 0x01238C6C), Filter +0x70 (CAnimFilterOfGroup, vtable 0x01267568), Timer +0x7c, PDef +0x80
// (CDefPointer<const CSnowTrollDef>), Icicles +0x84 (vector<CIcicleData>), ViablePoints +0x90 (vector<C3DVector>).
// Shape: init list in declaration order; Timer is left uninitialised (no store to +0x7c); the def pointer and
// both _Vector_base + _STLP_alloc_proxy vectors share the zero register edi (seven zero words).
// Respell (agent BEH2 namefix2 run, NAME_FIXES 2026-12-06): was ??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@PAVCThing@@0@Z; now (CThing&, CThing&),
//   the Ego_r.pdb (0x008FF2E0) + FableWin.pdb (0x02A2C210) spelling ??0CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@AAVCThing@@0@Z. Rename inside the
//   row-local model only (R522-7): parameter qualifiers, no member, vfptr or layout change. Its binder 0x008C7600 moves in the same unit.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h in place of the local copies; the class table 0x01268774 has retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_ICICLE_ASSAULT_DEACTIVATE
#define FABLE_RETAIL_ICICLE_ASSAULT_ALLOC_DECLS
#define FABLE_RETAIL_ICICLE_ASSAULT_VTABLE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h"
namespace NCreatureMode {
CModeIceTrollGroundSmashIcicleAssault::CModeIceTrollGroundSmashIcicleAssault(CThing& thing, CThing& target)
    : CModeStandBase(thing), PTarget(&target), Filter("ICICLE_ASSUALT")
{
}
}
