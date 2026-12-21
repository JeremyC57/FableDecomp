// CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType>(const CMessageEventFilter_IsOfType& filter) -- the first event of the message list (+4, newest first) accepted by the filter (operator() @ 0x006AF1C0), null when none
// Leaf: ??$FindMostRecentMessage@VCMessageEventFilter_IsOfType@@@CMessageEventManager@@QBEPBVCMessageEvent@@ABVCMessageEventFilter_IsOfType@@@Z
// Name fix (PB1, kit PB1_HDRHOME_1): self respelt from the non-const
//   ??$FindMostRecentMessage@..@CMessageEventManager@@QAEPAVCMessageEvent@@..@Z to the Ego_r.pdb / FableWin.pdb const spelling
//   ??$FindMostRecentMessage@VCMessageEventFilter_IsOfType@@@CMessageEventManager@@QBEPBVCMessageEvent@@ABVCMessageEventFilter_IsOfType@@@Z
//   that eight landed callers (0x004A3740, 0x006D0830, 0x006DEEE0, 0x0072A090, 0x007DF770, 0x007E2A60, 0x007EC710, 0x00957C30) already bind.
//   The body is engine/CMessageEventManager.h's member template (FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT; Ego_r line records:
//   message_event_manager.hpp), explicitly instantiated here (pick-any COMDAT, not a rule-3 home); the copy in the landed 0x006D0830 object
//   is comdat_cmp IDENTICAL. Binders on other made-up spellings (non-template ?FindMostRecentMessage@CMessageEventManager@@QAE.., unresolved
//   at HEAD) are unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AB8B0, length 57 bytes.
// Callees: CMessageEventFilter_IsOfType::operator()(CMessageEvent*) @ 0x006AF1C0 (the label CMessageEventFilter_HasExtraData is propagated over the byte-identical body). PDB: CMessageEventManager = { CWorld* World; list<CMessageEvent> Messages (+4) }. Shape: the manager in ebx, the filter in ebp, the node in esi and the event (node + 8) in edi, the sentinel re-read for every pass (the filter may alias), `ret 4`.
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENT
#include "engine/CThingBuilding.h"
#include "engine/CMessageEventManager.h"
#include "engine/CMessageEventFilters.h"

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x004AB8B0 is.
template const CMessageEvent* CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType>(const CMessageEventFilter_IsOfType&) const;