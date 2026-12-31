// CAnimationEntry::GetComponent(const CAnimComponentDelayTime** ppComponent) const -- the entry's DelayTime component (EAnimComponent 2) from its own component map, else the shared default map's one, written through the out pointer
// Leaf: ??$GetComponent@VCAnimComponentDelayTime@@@CAnimationEntry@@QBEXPAPBVCAnimComponentDelayTime@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0300, 128 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: GetComponent<CAnimComponentDelayTime> (const, QBE) -- the type immediate 2 is CAnimComponentDelayTime's GetType
//   (vtable 0x01255698 slot 2 returns 2); Ego_r / FableWin.pdb name set `??$GetComponent@VCAnimComponentDelayTime@@@CAnimationEntry@@QBEXPAPBVCAnimComponentDelayTime@@@Z`. Caller: the landed CAnimationEntry::GetDelayTime 0x005DC1F0.
//   Family G012 (10 bodies differing only in the type immediate; each its own COMDAT: retail has no ICF); the manifest
//   label "CTCBase_FindByInterfaceType" is propagated/behavioural. Template twin of the landed GetComponent<CAnimComponentFlags> 0x005E0380.
// Callees: CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >::LowerBound 0x005DFA50 (twice).
// Globals: the default component map 0x013B8C30 (its Map vector at +8 = 0x013B8C38, end at 0x013B8C3C).
// The body is the template of engine/CAnimationEntry.h.
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentDelayTime.h"

template void CAnimationEntry::GetComponent(const CAnimComponentDelayTime**) const;
