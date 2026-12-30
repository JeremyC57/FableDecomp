// CGameScriptThing::MsgIsHitByWithProjectileWeapon -- query entity events within current script frame interval
// Leaf: ?MsgIsHitByWithProjectileWeapon@CGameScriptThing@@UBE_NABVCCharString@@AAM@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Name fix (agentNF7 2026-11-10): 0x013B89FC bound as the PDB's CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass through the shared engine/CTBaseSingletonNoDefaultAlloc.h (was a private stand-in global).
#include "fable_compiler.h"
#include "engine/CBaseObject.h"
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL
#include "engine/CTCEntityEvents.h"
#include "engine/CQuestManager.h"
#include "engine/CSpawnedFuncBase.h"
#define CThing CThingDonorLayout
#include "engine/_quarantine/CThing.h"
#undef CThing
class CTCBase;
// The component map is the shared CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<..> > of engine/CVectorMap.h (0x10 bytes, as the
//   landed 0x008D16D0), in place of a local std::pair / CVectorMap stand-in that clashed with STLport (kit LF10_GETEVENT_1: the shared
//   NEntityEvents_EventFilters.h pulls stlport/fable_containers.h); the call still binds 0x004365B0.
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap;
// Quarantined CThing donor has Components+48, retail has+44; lifecycle+91 confirmed by native.
struct CThingNative{void* VTable;unsigned char Base[0x1c];unsigned int UsingComponents[9];ComponentMap Components;unsigned char Metadata[0x3D];unsigned char LifeFlags;};
struct IntelligentInfo{CThingNative* Object;long References;};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct PointerView:CBaseIntelligentPointer{CThingNative* Get()const{return reinterpret_cast<CThingNative*>(GetPItem());}};
// Retail CQuestManager+88 PQuestCurrentlyRunning and CScriptBase+2c PActiveThread differ from donor STL container sizes.
typedef CSpawnedFuncBase SpawnedFunc;
struct ScriptBaseNative{unsigned char Containers[0x2c];SpawnedFunc* PActiveThread;};
struct ActiveQuest{unsigned char State[8];ScriptBaseNative* Script;};
struct QuestManagerNative{unsigned char State[0x88];ActiveQuest* PQuestCurrentlyRunning;};
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
// 0x013B89FC = CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass (private static; reached through the public inline Get())
FABLE_FORCEINLINE long LastFrame(ActiveQuest* q){return q&&q->Script?q->Script->PActiveThread->LastScriptFrame:0;}
FABLE_FORCEINLINE long CurrentFrame(ActiveQuest* q){return q&&q->Script?q->Script->PActiveThread->CurrentScriptFrame:0;}
// Actual narrow header lacks the native out-of-line copy constructor. Include it as donor and expose the exact native signature below.
#define CCharString CCharStringDonor
#include "fable_string.h"
#undef CCharString
class CCharString { public:CCharStringData* storage_;CCharString();CCharString(const char*,long);CCharString(const CCharString&);~CCharString();}; //copy0099EC30, dtor0099EAE0
namespace NEntityEvents {enum EEventType { HitThing=29,MoralityChanged=35,CutSceneAnimEvent=36 };}
struct EventBase {EventBase();virtual ~EventBase();virtual NEntityEvents::EEventType GetType()const=0;virtual void OnAdd(const CTCEntityEvents&);virtual long GetLifeTime()const;virtual bool IsReadyToDie()const;long WorldFrame;};
class CHitParameters;
namespace NEntityEvents { struct CEventHitBase:EventBase {CEventHitBase(const CHitParameters&);virtual ~CEventHitBase();virtual long GetLifeTime()const;virtual bool IsFlourish()const;CHitParameters* HitParams;void*HitParamsInfo;CThingNative* GetPHitBy()const;float GetBuildupTime()const;}; } using NEntityEvents::CEventHitBase; // PDB008078C0 ctor,00807010 virtual IsFlourish; native00810F30 GetBuildupTime
struct HitByEvent:CEventHitBase {HitByEvent(const CHitParameters&);virtual ~HitByEvent();virtual NEntityEvents::EEventType GetType()const;}; // PDB00815E20 genuine const-reference ctor

// Caller retype (kit LF10_GETEVENT_1): the event query calls the PDB member template CTCEntityEvents::GetEvent<CEventHitBy,
//   CFilter_Bind4<CIsHitEventHitByShot, CIsHitEventHitByThingWithScriptName, CIsEventCreatedBeforeOrOn, CIsEventCreatedAfter> > (0x008D4CD0;
//   Ego_r.pdb 0x0090B9D0 / FableWin.pdb 0x02B07A80) through the header's GETEVENT_DECL opt-in, with the PDB filter classes (NEntityEvents)
//   and the shared engine/CFilter_Bind4.h / NEntityEvents_EventFilters.h (its FRAME_FILTERS + SCRIPTNAME_FILTER opt-ins), in place of the made-up EntityEventsMethods::GetEvent_008d4cd0 and its local Bind4 / filter names.
#include "engine/CFilter_Bind4.h"
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#define FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER                  // needs the complete CCharString above
#include "engine/NEntityEvents_EventFilters.h"
typedef CFilter_Bind4<NEntityEvents::CIsHitEventHitByShot, NEntityEvents::CIsHitEventHitByThingWithScriptName,
    NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsEventCreatedAfter> CShotByNameFilter;
// HP11 (RHP10-2): the stand-in CGameScriptThing (flat CGameScriptThing) replaced by engine/CGameScriptThing.h's retail branch with the override list.
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptThing.h"
bool CGameScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& name,float& buildup)const {
 const PointerView* p=reinterpret_cast<const PointerView*>(&PThing);
 if(p->Get()&&!(p->Get()->LifeFlags&1)) {
 long last=LastFrame(reinterpret_cast<QuestManagerNative*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->PQuestCurrentlyRunning);
 long current=CurrentFrame(reinterpret_cast<QuestManagerNative*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->PQuestCurrentlyRunning);
 CThingNative* thing=p->Get();
 if(thing->UsingComponents[2]&4) {
 const CTCEntityEvents* events;
 {ETCInterfaceType key = (ETCInterfaceType)(66);const ComponentMap* map=&thing->Components;const ComponentMap::value_type*it=map->LowerBound(key);const ComponentMap::value_type*end=map->end();events=static_cast<const CTCEntityEvents*>(((void*)(it==end||it->first>66?end:it)->second));}
 NEntityEvents::CEventHitBy* event;
 if(events->GetEvent(&event,CShotByNameFilter(NEntityEvents::CIsHitEventHitByShot(),NEntityEvents::CIsHitEventHitByThingWithScriptName(name),NEntityEvents::CIsEventCreatedBeforeOrOn(current),NEntityEvents::CIsEventCreatedAfter(last)))){buildup=reinterpret_cast<HitByEvent*>(event)->GetBuildupTime();return true;}
 }
 }
 return false;
}