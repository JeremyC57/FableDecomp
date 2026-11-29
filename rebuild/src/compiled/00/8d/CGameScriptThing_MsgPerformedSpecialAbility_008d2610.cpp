// CGameScriptThing::MsgPerformedSpecialAbility -- scan entity events in (last,current] script frames
// Leaf: ?MsgPerformedSpecialAbility@CGameScriptThing@@UBE_NW4EHeroAbility@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x008d2610. Native component lookup 004365B0, intelligent pointer 00A01B50, quest global013B89FC.
// Name fix (agentNF7 2026-11-10): 0x013B89FC bound as the PDB's CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass through the shared engine/CTBaseSingletonNoDefaultAlloc.h (was a private stand-in global).
#include "fable_compiler.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CQuestManager.h"
#include "engine/CSpawnedFuncBase.h"
#define CThing CThingDonorLayout
#include "engine/_quarantine/CThing.h"
#undef CThing
struct ComponentEntry{long Type;void* Component;};
class CTCBase;
// Naming (NF437, 2026-11-25): the LowerBound split -- the row-local map stand-in ComponentMap (?LowerBound@ComponentMap@@QBEPAUComponentEntry@@ABJ@Z) replaced by the shared
//   CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<..> > typedef of engine/CVectorMap.h that the landed AI rows use (0x00929F10): CThing::Components at +0x44 (0x10 bytes),
//   so the call binds the established ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@...@@QBE spelling at 0x004365B0.
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap;
// Quarantined CThing donor has Components+48, retail has+44; lifecycle+91 confirmed by native.
struct CThingNative{void* VTable;unsigned char Base[0x1c];unsigned int UsingComponents[9];ComponentMap Components;unsigned char Metadata[0x3D];unsigned char LifeFlags;};
struct IntelligentInfo{CThingNative* Object;long References;};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct PointerView{void*VTable;IntelligentInfo* Info;}; //00A01B50
// Retail CQuestManager+88 PQuestCurrentlyRunning and CScriptBase+2c PActiveThread differ from donor STL container sizes.
typedef CSpawnedFuncBase SpawnedFunc;
struct ScriptBaseNative{unsigned char Containers[0x2c];SpawnedFunc* PActiveThread;};
struct ActiveQuest{unsigned char State[8];ScriptBaseNative* Script;};
struct QuestManagerNative{unsigned char State[0x88];ActiveQuest* PQuestCurrentlyRunning;};
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
// 0x013B89FC = CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (private static; reached through the public inline Get())
FABLE_FORCEINLINE long LastFrame(ActiveQuest* q){return q&&q->Script?q->Script->PActiveThread->LastScriptFrame:0;}
FABLE_FORCEINLINE long CurrentFrame(ActiveQuest* q){return q&&q->Script?q->Script->PActiveThread->CurrentScriptFrame:0;}
// Event classes have no generated headers. PDB CEventBase is vptr+WorldFrame;
// event virtual slot0 is its deleting destructor, slot1 GetType (retail VTs audited).
struct EventBase{virtual ~EventBase();virtual int GetType()const=0;long WorldFrame;};
struct ExpressionEvent:EventBase{unsigned char PerformedBy[8];void* PExpressionDef;long DurationInFrames;};
struct MoneyEvent:EventBase{unsigned char ThingGivingItem[8];long Amount;};
struct AbilityEvent:EventBase{int Ability;bool Aggressive;};
struct EventNode{EventNode*Next;EventNode*Previous;EventBase*Data;void*Info;};
struct EventList{EventNode*Head;};
FABLE_FORCEINLINE EventList& Events(CTCEntityEvents*tc){return *reinterpret_cast<EventList*>(tc->Events);}
// HP12 (RHP10-2, HP11 generator port_cgst12.py): the stand-in CGameScriptThing (flat CGameScriptThing) replaced by engine/CGameScriptThing.h's retail branch with the override list.
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptThing.h"
bool CGameScriptThing::MsgPerformedSpecialAbility(EHeroAbility ability)const{
 const PointerView*p=reinterpret_cast<const PointerView*>(&PThing);if(((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem())&&!(((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem())->LifeFlags&1)){
 long last=LastFrame(reinterpret_cast<QuestManagerNative*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->PQuestCurrentlyRunning);long current=CurrentFrame(reinterpret_cast<QuestManagerNative*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->PQuestCurrentlyRunning);
 CThingNative*thing=((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem());if(thing->UsingComponents[2]&4){CTCEntityEvents*events;{ETCInterfaceType key=(ETCInterfaceType)66;const ComponentMap* map=&thing->Components;const ComponentMap::value_type* it=map->LowerBound(key);const ComponentMap::value_type* end=map->end();events=(CTCEntityEvents*)(it==end||it->first>66?end:it)->second;}
 for(EventNode*it=Events(events).Head->Next;it!=Events(events).Head;it=it->Next){EventBase*event=it->Data;if(event->GetType()==26 && event->WorldFrame>last && event->WorldFrame<=current){return static_cast<AbilityEvent*>(event)->Ability==ability;}}}}
 return false;
}