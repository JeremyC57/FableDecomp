// CAnimationEntry::GetComponent(CAnimComponentStrikeSpeedMultiplier** ppComponent) -- the entry's StrikeSpeedMultiplier component (EAnimComponent 9) from its own component map, else the shared default map's one, written through the out pointer
// Leaf: ??$GetComponent@VCAnimComponentStrikeSpeedMultiplier@@@CAnimationEntry@@QAEXPAPAVCAnimComponentStrikeSpeedMultiplier@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085AD30, 128 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: GetComponent<CAnimComponentStrikeSpeedMultiplier> (non-const, QAE) -- the type immediate 9 is CAnimComponentStrikeSpeedMultiplier's GetType
//   (vtable 0x01255800 slot 2 returns 9); Ego_r / FableWin.pdb name set `??$GetComponent@VCAnimComponentStrikeSpeedMultiplier@@@CAnimationEntry@@QAEXPAPAVCAnimComponentStrikeSpeedMultiplier@@@Z`. Caller: the landed CCombatActionBase::GetFrameUpdateTime 0x008571C0 (strike speed multiplier); the name sets hold only the non-const (QAE) instantiation.
//   Family G012 (10 bodies differing only in the type immediate; each its own COMDAT: retail has no ICF); the manifest
//   label "CThingCreatureBase_GetCombatActionFrameTime" is propagated/behavioural. Template twin of the landed GetComponent<CAnimComponentFlags> 0x005E0380.
// Callees: CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::LowerBound 0x005DFA50 (twice).
// Shape: the shared template body (engine/CAnimationEntry.h FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY): the entry's own map's Find,
//   else RegisteredComponentDefaults' (0x013B8C38), then the component through the out pointer. The copy of
//   CVectorMap<..>::LowerBound is the header's, the text of its home 0x005DFA50 (was a local stand-in with a const spelling).
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_EXPL_RESPONSE_PASS29      // the non-const GetComponent<T>(T**)
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#include "engine/CAnimComponentBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CVectorMap.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"

template void CAnimationEntry::GetComponent<CAnimComponentStrikeSpeedMultiplier>(CAnimComponentStrikeSpeedMultiplier** pp_component);
