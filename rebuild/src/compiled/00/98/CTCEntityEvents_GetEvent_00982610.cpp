// Leaf: ??$GetEvent@VCEventVillagerInteraction@NEntityEvents@@VCIsEventOfType@2@@CTCEntityEvents@@QBE_NPAPAVCEventVillagerInteraction@NEntityEvents@@ABVCIsEventOfType@2@@Z
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#include "engine/EMovementType.h"
#include "engine/CThingAICreature.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CVillagerInteractionsDef.h"
#include "engine/NEntityEvents_CEventVillagerInteraction.h"
#include "engine/CTCEntityEvents_GetEvent.inl"
using namespace NEntityEvents;
template bool CTCEntityEvents::GetEvent<CEventVillagerInteraction, CIsEventOfType>(
    CEventVillagerInteraction**, const CIsEventOfType&) const;
