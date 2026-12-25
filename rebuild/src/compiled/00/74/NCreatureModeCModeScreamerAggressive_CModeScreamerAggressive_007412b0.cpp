// NCreatureMode::CModeScreamerAggressive::CModeScreamerAggressive(CThing* thing) -- CModeStandBase(thing), own vtable, the "SCREAMER_AGGRESSIVE" filter, null effect and target pointers
// Leaf: ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CModeScreamerAggressive@NCreatureMode@@QAE@PAVCThing@@@Z respelled to the PDB spelling ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@@Z (the one the
//   table binds here; engine/NCreatureMode_CModeScreamerAggressive.h declares it so). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// NF542 (2026-11-30; item 1, F539-7, unit 007412b0): the landed 0x00741390 (the implicit destructor row, now on retail's body) also defines this self (retail's own body, EQ) for its vtable; both
//   copies become pick-any (NF535-1 / NF537-3 form): the definition is row-carried `inline` with an anonymous-namespace inline_depth(0)
//   use below, so this object emits the self pick-any (leaf raw-equal) and the unit link removes HEAD's strong duplicate.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007412B0 (`ret 4`). Vtable 0x012681EC = NCreatureMode::CModeScreamerAggressive (rtti-vtables.tsv); manifest label CModeJackOfBladesFloat is propagated; vtable 0x012681EC = NCreatureMode::CModeScreamerAggressive.
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated;
// 0x008621A0 CModeStandBase::OnActivate sits beside it), CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC @ 0x004014A0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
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
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_VTABLE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeScreamerAggressive.h"
#include <new>                                         // placement new (the scaffolding use below)
namespace NCreatureMode {
inline CModeScreamerAggressive::CModeScreamerAggressive(CThing& thing)
    : CModeStandBase(thing), Filter("SCREAMER_AGGRESSIVE")
{
}
}
namespace {
// Fidelity: scaffolding, not retail (NF542; the NF535-1 / NF537-3 / NF540 W3 form, as 0x00550A70): this internal, never-called use makes
//   VC7.1 emit the constructor as a pick-any COMDAT, so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).
#pragma inline_depth(0)
void EmitCModeScreamerAggressiveConstructor(void* where, CThing& thing)
{
    new (where) NCreatureMode::CModeScreamerAggressive(thing);
}
#pragma inline_depth()
}
