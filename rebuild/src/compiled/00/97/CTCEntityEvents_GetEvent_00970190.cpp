// CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, NEntityEvents::CIsHitEventHitAndKnockedDownBy>(CEventHitBy** out, const CIsHitEventHitAndKnockedDownBy& filter) const
// -- the newest "hit by" event (type 1) of the thing that the filter holds and that knocked the owner down
// Leaf: ??$GetEvent@VCEventHitBy@NEntityEvents@@VCIsHitEventHitAndKnockedDownBy@2@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABVCIsHitEventHitAndKnockedDownBy@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00970190, 152 bytes (`ret 8`, bool in al).
// Name: FableWin.pdb, Ego_r.pdb and Ego_d.pdb; the only caller is CAIStateGroup_SummonerLightningAttack::IsRunnable 0x0096F770 (FableWin.exe 0x02C6D4C0 calls this instance).
// Callees: GetType (class table slot 1), CEventHitBase::GetPHitBy 0x00810FC0, CEventHitBase::IsKnockDown 0x00810F00, the DeleteFunc of the count block, operator delete 0x00BFE9BC.
// The body is the member template of engine/CTCEntityEvents.h, the filter the one of engine/NEntityEvents_EventFilters.h; 0x0096F770 sets the same switches.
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
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_HITFLAGS
#define FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITANDKNOCKEDDOWNBY
#define FABLE_RETAIL_CTHING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CTCEntityEvents.h"

template bool CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, NEntityEvents::CIsHitEventHitAndKnockedDownBy>(NEntityEvents::CEventHitBy**, const NEntityEvents::CIsHitEventHitAndKnockedDownBy&) const;
