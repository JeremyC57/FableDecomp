// NCreatureMode::CModeDragonHover::CModeDragonHover(CThing& thing, CThing& target) -- CModeStandBase(thing), own vtable, the "HOVER" filter, PTarget = target, UseHeadTurning = true
// Leaf: ??0CModeDragonHover@NCreatureMode@@QAE@AAVCThing@@0@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// NF123 (2026-11-20, q6398): in-place respell of this row's own model: both things by reference, FableWin.pdb
//   ??0CModeDragonHover@NCreatureMode@@QAE@AAVCThing@@0@Z (UpdateHover passes the creature and *PEnemy); was PAV/PAV. The base
//   CModeStandBase 0x00861E00 keeps its landed CThing* binding (&thing).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D8580 (`ret 8`). Vtable 0x0126845C = NCreatureMode::CModeDragonHover (rtti-vtables.tsv).
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated;
// 0x008621A0 CModeStandBase::OnActivate sits beside it), CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC @ 0x004014A0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
// Shape: the filter (vtable 0x01267568) is built from an implicit CCharString conversion of the literal (temporary
// re-addressed with lea, destroyed after the filter); its CRC is ONE `p ? .. : ..` pair of guards that VC folds into a
// single null test; then the remaining init-list members in declaration order.
// Layout (retail): CModeStandBase 0x68, Filter +0x68 (CAnimFilterOfGroup 0xc), members after it as declared below
// (PDB order and sizes; CIntelligentPointer<CThing> is 8 bytes, vptr 0x01238C6C + item).
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeDragonHover.h in place of the local copies; the class table 0x0126845c has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeDragonHover.h"
namespace NCreatureMode {
CModeDragonHover::CModeDragonHover(CThing& thing, CThing& target)
    : CModeStandBase(thing), Filter("HOVER"), PTarget(&target), UseHeadTurning(true)
{
}
}
