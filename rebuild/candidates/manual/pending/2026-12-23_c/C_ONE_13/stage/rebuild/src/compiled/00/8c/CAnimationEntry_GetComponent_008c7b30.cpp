// CAnimationEntry::GetComponent(CAnimComponentCombatHandedness** ppComponent) -- the entry's CombatHandedness component (EAnimComponent 3) from its own component map, else the shared default map's one, written through the out pointer
// Leaf: ??$GetComponent@VCAnimComponentCombatHandedness@@@CAnimationEntry@@QAEXPAPAVCAnimComponentCombatHandedness@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C7B30, 128 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: GetComponent<CAnimComponentCombatHandedness> (non-const, QAE) -- the type immediate 3 is CAnimComponentCombatHandedness's GetType
//   (vtable 0x012556C0 slot 2 returns 3); Ego_r / FableWin.pdb name set `??$GetComponent@VCAnimComponentCombatHandedness@@@CAnimationEntry@@QAEXPAPAVCAnimComponentCombatHandedness@@@Z`. Caller: CCreatureAction_IceTrollIcicleAttack::PerformAction 0x008C6DB0. The second type-3 body: FableWin.pdb holds both the const (QBE) and the non-const (QAE) GetComponent<CAnimComponentCombatHandedness>; this one is taken as QAE (inferred, see 0x00669CB0).
//   Family G012 (10 bodies differing only in the type immediate; each its own COMDAT: retail has no ICF); the manifest
//   label "Combat::GetInterfaceType" is propagated/behavioural. Template twin of the landed GetComponent<CAnimComponentFlags> 0x005E0380.
// Callees: CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::LowerBound 0x005DFA50 (twice).
// Globals: the default component map 0x013B8C30 (its Map vector at +8 = 0x013B8C38, end at 0x013B8C3C).
// The body is the template of engine/CAnimationEntry.h.
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_EXPL_RESPONSE_PASS29
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentCombatHandedness.h"

template void CAnimationEntry::GetComponent(CAnimComponentCombatHandedness**);
