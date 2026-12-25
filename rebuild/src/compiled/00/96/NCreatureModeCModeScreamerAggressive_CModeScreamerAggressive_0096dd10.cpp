// NCreatureMode::CModeScreamerAggressive::CModeScreamerAggressive(CThing* thing, CThing* target) -- CModeStandBase(thing), own vtable, the "SCREAMER_AGGRESSIVE" filter (CRC through the out-of-line 0x00404310), null effect, PTarget = target
// Leaf: ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@0@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CModeScreamerAggressive@NCreatureMode@@QAE@PAVCThing@@0@Z respelled to the PDB spelling ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@0@Z (the one the
//   table binds here; no engine header declares the two-argument ctor). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0096DD10 (`ret 8`). Vtable 0x012681EC = NCreatureMode::CModeScreamerAggressive (rtti-vtables.tsv).
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated;
// 0x008621A0 CModeStandBase::OnActivate sits beside it), CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC of a CCharString @ 0x00404310 (here NOT inlined: the 0x0096xxxx module calls the out-of-line copy), CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
// Shape: the filter (vtable 0x01267568) is built from an implicit CCharString conversion of the literal (temporary
// re-addressed with lea, destroyed after the filter); its CRC is ONE `p ? .. : ..` pair of guards that VC folds into a
// single null test; then the remaining init-list members in declaration order.
// Layout (retail): CModeStandBase 0x68, Filter +0x68 (CAnimFilterOfGroup 0xc), members after it as declared below
// (PDB order and sizes; CIntelligentPointer<CThing> is 8 bytes, vptr 0x01238C6C + item).
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeScreamerAggressive.h in place of the local copies; the class table 0x012681ec has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR_CALLS_GETCRC
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_VTABLE
#define FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_TARGET_CTOR
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeScreamerAggressive.h"
namespace NCreatureMode {
CModeScreamerAggressive::CModeScreamerAggressive(CThing& thing, CThing& target)
    : CModeStandBase(thing), Filter("SCREAMER_AGGRESSIVE"), PTarget(&target)
{
}
}
