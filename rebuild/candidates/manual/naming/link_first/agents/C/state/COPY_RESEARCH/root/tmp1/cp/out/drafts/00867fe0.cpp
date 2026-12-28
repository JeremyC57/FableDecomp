// CAnimationEntry::GetComponent(const CAnimComponentFollowingOnAnim** ppComponent) const -- the entry's own following-on-anim component (EAnimComponent 8) from its component map, else the shared default map's one, written through the out pointer
// Leaf: ??$GetComponent@VCAnimComponentFollowingOnAnim@@@CAnimationEntry@@QBEXPAPBVCAnimComponentFollowingOnAnim@@@Z
// Grade: RELOCATION_MATCH (agent902) -- a port of the landed F88 twin 0x005E0380 (GetComponent<CAnimComponentFlags>, masked
//   Hamming distance 3: the type immediate): Ego_r.pdb ??$GetComponent@VCAnimComponentFollowingOnAnim@@@CAnimationEntry@@QBEXPAPBVCAnimComponentFollowingOnAnim@@@Z.
// Retail 0x00867FE0, 0x7D bytes, thiscall `ret 4`. Manifest label "CTCBase_GetInterfaceAbility" is a descriptive auto label.
//   The byte-identical twin at 0x00867F60 is the type 0x0B (CAnimComponentFollowingOnAnimFilter) instantiation.
// Callee: CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::LowerBound @ 0x005DFA50 (twice); default
//   component map @ 0x013B8C30 (Map +8). Caller: CCombatAction_GenericStrikeResponseKnockdownRecoverBase::Initialise 0x00865EB0.
// Shape: the shared template body (engine/CAnimationEntry.h FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY): the entry's own map's Find,
//   else RegisteredComponentDefaults' (0x013B8C38), then the component through the out pointer. The copy of
//   CVectorMap<..>::LowerBound is the header's, the text of its home 0x005DFA50 (was a local stand-in with a const spelling).
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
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
#include "engine/CAnimComponentFollowingOnAnim.h"

template void CAnimationEntry::GetComponent<CAnimComponentFollowingOnAnim>(const CAnimComponentFollowingOnAnim** pp_component) const;
