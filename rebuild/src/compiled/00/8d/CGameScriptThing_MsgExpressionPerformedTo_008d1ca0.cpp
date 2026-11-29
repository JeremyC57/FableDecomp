// CGameScriptThing::MsgExpressionPerformedTo -- query entity events within current script frame interval
// Leaf: ?MsgExpressionPerformedTo@CGameScriptThing@@UBE_NAAVCCharString@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Name fix (agentNF7 2026-11-10): 0x013B89FC bound as the PDB's CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass through the shared engine/CTBaseSingletonNoDefaultAlloc.h (was a private stand-in global).
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CIVCountedPointeeBase.h"
#define CDefClassBase CDefClassBaseDonor
#include "engine/CDefClassBase.h"
#undef CDefClassBase
#include "engine/_quarantine/CExpressionDef.h"
#include "engine/CBaseObject.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CQuestManager.h"
#include "engine/CSpawnedFuncBase.h"
#define CThing CThingDonorLayout
#include "engine/_quarantine/CThing.h"
#undef CThing
#define CParentDefClassBase CParentDefClassBaseDonor
#include "engine/CParentDefClassBase.h"
#undef CParentDefClassBase
// Actual donor parent is0x3D with InstantiationName+25; retail native parent0x3C also has name+25 (getter004303B0) and smaller native map. Native21-slot hierarchy below is independently RTTI verified at ExpressionDef VT01233D1C.
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish,*Capacity;const ComponentEntry* LowerBound(const ETCInterfaceType& key) const;};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap; //004365B0
// Quarantined CThing donor has Components+48, retail has+44; lifecycle+91 confirmed by native.
struct CThingNative{void* VTable;unsigned char Base[0x1c];unsigned int UsingComponents[9];ComponentMap Components;unsigned char Metadata[0x41];unsigned char LifeFlags;};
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
// Event kind3 ExpressionPerformedTo; virtual slot1 GetType.
// PDB ExpressionPerformedTo: WorldFrame+4, PerformedBy+8, expression definition+10h.
// Real event virtual order: destructor, GetType, OnAdd, GetLifeTime, IsReadyToDie.
// Native base0124F2C4 slots2=57A4FC(ret4),3=810E60,4=57A4FF(true).
namespace NEntityEvents {enum EEventType { HitThing=29,MoralityChanged=35,CutSceneAnimEvent=36 };}
struct EventBase { EventBase(); /* PDB01D93440 */ virtual ~EventBase(); virtual NEntityEvents::EEventType GetType()const=0; virtual void OnAdd(const CTCEntityEvents&); virtual long GetLifeTime()const; virtual bool IsReadyToDie()const; long WorldFrame; };
class CDefString { public: long TablePos; };
class CCharString;
class CDefClassBase { public: class CSubDefInfo; };
class CPersistContext;
class CParentDefClassBase { public:
 virtual ~CParentDefClassBase(); // slot0 virtual deleting destructor (native derived00458B81)
 virtual void Delete() const; // slot1 0042D930
 virtual bool UnloadResource(); // slot2 009ACE90
 virtual unsigned long GetUnloadableMemory() const; // slot3 009FBEF0
 virtual bool IsResourceLoaded() const; // slot4 0042D950
 virtual void OnResourceLoaded(); // slot5 0042D960
 virtual bool CanAbortResourceLoad(long) const; // slot6 0042D970
 virtual void OnResourceLoadAborted(); // slot7 0042D980
 virtual unsigned long GetDebugMemoryInUse() const; // slot8 009FBF00
 virtual void ResetDebugMemoryInUse(); // slot9 009FBF10
 virtual CDefString GetInstantiationName() const; // slot10 004303B0
 virtual void SetInstantiationName(CDefString); // slot11 004303C0
 virtual void AddSubDef(const CCharString&,long,long); // slot12 009B00D0
 virtual void RemoveSubDef(const CCharString&); // slot13 009B0170
 virtual CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&); // VC reverses overload order: native15 009AD510
 virtual const CDefClassBase::CSubDefInfo* GetPSubDefInfo(const CCharString&) const; // native14 009AD4A0
 virtual bool IsParentDef() const; // slot16 004303D0
 virtual void PostTransfer(); // slot17 0042DA80
 virtual void Transfer(CPersistContext&); // slot18 inherited override
 virtual void Copy(const CDefClassBase*); // slot19
 virtual unsigned long GetSizeofClass(); // slot20
 mutable unsigned long IVRefCount;unsigned char NativeBaseData[0x34];
 CParentDefClassBase(); // 0x00430370
};

// Flattened native virtual projection retains all real slots; quarantined expression donor uses larger containers.
struct ExpressionDefNative:CParentDefClassBase {};
class CDefStringTable { public:CCharString GetString(long)const;}; //009D49B0, PDB GetString@@QBE...J
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21) //013CA828
class CThingCreatureBase; class CExpressionDef; template<class T> class CDefPointer;
struct ExpressionEvent:EventBase {ExpressionEvent(CThingCreatureBase*,long,const CDefPointer<const CExpressionDef>&,long,long); /* PDB00526270 */ PointerView PerformedBy;const ExpressionDefNative* PExpressionDef; };
struct EventNode { EventNode* Next;EventNode* Previous;EventBase* Data;void* Info; };
struct EventList { EventNode* Head; };
// HP11 (RHP10-2): the stand-in CGameScriptThing (flat CGameScriptThing) replaced by engine/CGameScriptThing.h's retail branch with the override list.
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptThing.h"
bool CGameScriptThing::MsgExpressionPerformedTo(CCharString& name)const {
 const PointerView* p=reinterpret_cast<const PointerView*>(&PThing);
 if(p->Get()&&!(p->Get()->LifeFlags&1)) {
 long last=LastFrame(reinterpret_cast<QuestManagerNative*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->PQuestCurrentlyRunning);
 long current=CurrentFrame(reinterpret_cast<QuestManagerNative*>(&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get())->PQuestCurrentlyRunning);
 CThingNative* thing=p->Get();
 if(thing->UsingComponents[2]&4) {
 CTCEntityEvents* events;
 {ETCInterfaceType key = (ETCInterfaceType)(66);ComponentMap* map=&thing->Components;const ComponentEntry*it=map->LowerBound(key);const ComponentEntry*end=map->Finish;events=static_cast<CTCEntityEvents*>(((void*)(it==end||it->first>66?end:it)->second));}
 for(EventNode* n=reinterpret_cast<EventList*>(events->Events)->Head->Next;n!=reinterpret_cast<EventList*>(events->Events)->Head;n=n->Next) {
 EventBase* e=n->Data;
 if(e->GetType()==3&&e->WorldFrame>last&&e->WorldFrame<=current) {
 const ExpressionDefNative* def=static_cast<ExpressionEvent*>(e)->PExpressionDef;
 if(def)++def->IVRefCount;
 {CCharString text=GDefStringTable.GetString(def->GetInstantiationName().TablePos);name=text;}
 if(--def->IVRefCount==0)def->Delete();
 return true;
 }
 }
 }
 }
 return false;
}