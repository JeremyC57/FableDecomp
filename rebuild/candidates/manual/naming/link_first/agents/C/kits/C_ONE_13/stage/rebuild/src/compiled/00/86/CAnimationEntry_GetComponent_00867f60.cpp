// CAnimationEntry::GetComponent(CAnimComponentFollowingOnAnimFilter** ppComponent) -- the entry's FollowingOnAnimFilter component (EAnimComponent 11) from its own component map, else the shared default map's one, written through the out pointer
// Leaf: ??$GetComponent@VCAnimComponentFollowingOnAnimFilter@@@CAnimationEntry@@QAEXPAPAVCAnimComponentFollowingOnAnimFilter@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00867F60, 128 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: GetComponent<CAnimComponentFollowingOnAnimFilter> (non-const, QAE) -- the type immediate 11 is CAnimComponentFollowingOnAnimFilter's GetType
//   (vtable 0x012557D8 slot 2 returns 11); Ego_r / FableWin.pdb name set `??$GetComponent@VCAnimComponentFollowingOnAnimFilter@@@CAnimationEntry@@QAEXPAPAVCAnimComponentFollowingOnAnimFilter@@@Z`. Callers: the Initialise of CCombatAction_GenericStrikeResponseKnockdown 0x008664F0 / GenericResponseToDecapitation 0x00867010 / GenericResponseToExplosion 0x00867200; the landed twin 0x00867FE0 already names this one the type 0x0B instantiation; the name sets hold only QAE.
//   Family G012 (10 bodies differing only in the type immediate; each its own COMDAT: retail has no ICF); the manifest
//   label "CVectorMap_FindInterface" is propagated/behavioural. Template twin of the landed GetComponent<CAnimComponentFlags> 0x005E0380.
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
#include "engine/CAnimComponentFollowingOnAnimFilter.h"

template void CAnimationEntry::GetComponent(CAnimComponentFollowingOnAnimFilter**);
