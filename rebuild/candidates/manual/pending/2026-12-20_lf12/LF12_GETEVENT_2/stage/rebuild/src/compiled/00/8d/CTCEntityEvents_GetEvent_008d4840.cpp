// CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, CFilter_Bind3<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn,
// NEntityEvents::CIsHitEventHitByThingWithScriptName> >(CEventHitBy** out, const CFilter_Bind3<..>& filter) const -- the newest CEventHitBy event
// (type 0x1) created after the frame, created on or before the frame, whose hitting thing has the held script name (0x00811100)
// Leaf: ??$GetEvent@VCEventHitBy@NEntityEvents@@V?$CFilter_Bind3@VCIsEventCreatedAfter@NEntityEvents@@VCIsEventCreatedBeforeOrOn@2@VCIsHitEventHitByThingWithScriptName@2@@@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABV?$CFilter_Bind3@VCIsEventCreatedAfter@NEntityEvents@@VCIsEventCreatedBeforeOrOn@2@VCIsHitEventHitByThingWithScriptName@2@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D4840, 166 bytes (+ int3 padding to 176) (`ret 8`, bool in al).
// Name: Ego_r.pdb 0x0090B540 + FableWin.pdb 0x02B06F80 (this instance of the member template); the caller 0x008D0FB0 MsgIsHitBy binds it.
// Callees: GetType (vtable slot 1), CIsHitEventHitByThingWithScriptName::operator() 0x00811100, the count block DeleteFunc, operator delete
//   0x00BFE9BC; both frame filters inline.
// Link-first (kit LF12_GETEVENT_2): moved off the made-up derived class CTCEntityEventsMethods (and its local CEventBase / CEventHitBase /
//   list / filter models) onto engine/CTCEntityEvents.h's member-template body FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY (NF67, as
//   0x00915760) with its nested GETEVENT_BODY_TYPED (the filter called on E*: FableWin.pdb
//   ??$?RPAVCEventHitBy@..@?$CFilter_Bind3@..@@QBE_NABQAVCEventHitBy@..@Z 0x02B098E0), the PDB filter classes of
//   engine/NEntityEvents_EventFilters.h (FRAME_FILTERS, SCRIPTNAME_FILTER on fable_string.h's CCharString, FRAME_FILTERS_INLINE),
//   engine/CFilter_Bind3.h, and the canonical CEventBase through NEntityEvents_CEventHitBase.h's CANONICAL_BASE. The caller 0x008D0FB0 sets the same
//   macros and headers, so its pick-any copy of this instance compiles from this text (comdat identical).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY_TYPED
#define FABLE_RETAIL_CEVENTHITBASE_CANONICAL_BASE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#define FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS_INLINE
#define FABLE_RETAIL_CTHING
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CTCEntityEvents.h"


template bool CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, CFilter_Bind3<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsHitEventHitByThingWithScriptName> >(NEntityEvents::CEventHitBy**, const CFilter_Bind3<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsHitEventHitByThingWithScriptName>&) const;
