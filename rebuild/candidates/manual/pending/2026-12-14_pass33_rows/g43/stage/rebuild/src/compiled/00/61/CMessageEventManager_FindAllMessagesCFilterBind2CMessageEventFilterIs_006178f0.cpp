// CMessageEventManager::FindAllMessages<CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_OccuredBetween> >(filter, list) const --
//   append to the list every recorded message event that passes both filters; returns the count found
// Leaf: ??$FindAllMessages@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_OccuredBetween@@@@@CMessageEventManager@@QBE?BJABV?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_OccuredBetween@@@@AAV?$list@PBVCMessageEvent@@V?$allocator@PBVCMessageEvent@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006178F0, 127 bytes. Identity: Ego_r.pdb 0x00667A50 / FableWin.pdb 0x020BEBC0
//   ??$FindAllMessages@V?$CFilter_Bind2@VCMessageEventFilter_IsOfType@@VCMessageEventFilter_OccuredBetween@@@@@CMessageEventManager@@QBE?BJ...
//   (the const member template returning `const long`, the list of `const CMessageEvent*`), the spelling Codex pass 33 row 0x00605CE0 calls.
// Pass 33 rows kit g43 (2026-12-14): respelt from the stand-in ...QAEJ...AAUCMessagePtrList@@@Z (row-local list / node / filter models) to
//   the PDB spelling on the shared headers: the explicit instantiation of engine/CMessageEventManager.h's template body (Codex pass 33
//   respell unit g09 text). That unit failed its landing check on 3 NEQ list<const CMessageEvent*> copies; the add-only
//   stlport/fable_message_event_list_size.h (included below) gives those copies the retail /Os bodies. Was: the row-local models (97 lines).
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ORIGINAL_GUARD
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_MESSAGE_EVENT_LIST_OWNERS_PASS32
#define FABLE_RETAIL_VISITED_REGIONS_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASS
#include "stlport/fable_containers.h"
#include "stlport/fable_message_event_list_size.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind2.h"
template const long CMessageEventManager::FindAllMessages<CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_OccuredBetween> >(const CFilter_Bind2<CMessageEventFilter_IsOfType,CMessageEventFilter_OccuredBetween>&,std::list<const CMessageEvent*>&) const;
