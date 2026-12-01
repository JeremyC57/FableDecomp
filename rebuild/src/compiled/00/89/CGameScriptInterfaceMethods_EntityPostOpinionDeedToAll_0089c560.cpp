// CGameScriptInterface::EntityPostOpinionDeedToAll -- post a hero deed or timed opinion-source deed
// Leaf: ?EntityPostOpinionDeedToAll@CGameScriptInterface@@UBEXABVCScriptThing@@W4EOpinionDeedType@@@Z
// HP34 (2026-12-01, F560-3 / F562-1): onto engine/CGameScriptInterface.h + engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT; NF558 B3 / NF560 C1
//   recipe, NF560 draft q2) with engine/CTCOpinionSource.h and HP34's FABLE_RETAIL_CTCOPINIONSOURCE_POSTVIRTUALDEED: the timed deed goes to
//   Ego_r.pdb + FableWin.pdb ?PostVirtualDeed@CTCOpinionSource@@QAEXW4EOpinionDeedType@@M@Z (0x007712F0, respelled in the same unit). Self
//   Ego_r.pdb / FableWin.pdb ?EntityPostOpinionDeedToAll@CGameScriptInterface@@UBEXABVCScriptThing@@W4EOpinionDeedType@@@Z. HEAD's row-local
//   CThing view, CThingNative and CTCHeroOpinionDeedLog are kept (NF557-3 / RHP33-2). Was the stand-in self
//   ?EntityPostOpinionDeedToAll@CGameScriptInterfaceMethods@@QBEXABUScriptMethods@@J@Z (row-local ScriptMethods) and the callee
//   ?PostDeed@OpinionSourceMethods@@QAEXJM@Z.
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail0089C560,269 bytes. Native123B61C narrow literal CTCOpinionSource; source duration5.0.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
class CTCBase;
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish,*Capacity;ComponentEntry* LowerBound(const ETCInterfaceType& key);};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap; //0040F020 lower_bound
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C9D60 ?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z (was ?AddTC@CThingNative@@QAEPAVCTCBase@@ABVCCharString@@_NPAVCTCParamsBase@@@Z)
class CTCParamsBase;
class CThing { public: const C3DVector& GetPos() const;  public: CTCBase* AddTC(CCharString const&, bool, CTCParamsBase const*); };
struct CThingNative : public CThing { public: void* VTable; unsigned char Base[0x1c]; unsigned int UsingComponents[9]; ComponentMap Components; unsigned char Rest[0x41]; unsigned char DeletedFlags; class CTCBase* AddTC(const CCharString&,bool,class CTCParamsBase*); }; //004C7E50 //004C73D0,004C7E50



#include "engine/CTCBase.h"
class CFaction;class CThing;class CThingAICreature;
#include "engine/EOpinionDeedType.h"
enum EOpinionPostDeedType { };   // Ego_r.pdb enum (values used here by number)
class CTCHeroOpinionDeedLog:public CTCBase{public:long PostDeed(EOpinionDeedType,const C3DVector&,const CThing*,CThingAICreature*,EOpinionPostDeedType,bool,bool,const CFaction*,bool,long);}; //006C6990 Ego_r.pdb / FableWin.pdb (was the stand-in HeroDeedLogMethods)
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CTCOPINIONSOURCE_POSTVIRTUALDEED
#include "engine/CTCOpinionSource.h"
void CGameScriptInterface::EntityPostOpinionDeedToAll(const CScriptThing& script,EOpinionDeedType deed)const{
 CThingNative* thing=static_cast<CThingNative*>(script.GetPThing());if(thing){
 if(thing->UsingComponents[2]&0x20000){ComponentMap* map=&thing->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)81);ComponentEntry* end=map->Finish;CTCHeroOpinionDeedLog* log=static_cast<CTCHeroOpinionDeedLog*>(((void*)(it==end||it->first>81?end:it)->second));bool positive=deed>=3&&deed<=10;log->PostDeed((EOpinionDeedType)deed,thing->GetPos(),0,0,(EOpinionPostDeedType)7,positive,false,0,false,0);}
 else{CTCOpinionSource* source;if(thing->UsingComponents[2]&0x10000){ComponentMap* map=&thing->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)80);ComponentEntry* end=map->Finish;source=static_cast<CTCOpinionSource*>(((void*)(it==end||it->first>80?end:it)->second));}else{CCharString componentName("CTCOpinionSource",-1);source=static_cast<CTCOpinionSource*>(reinterpret_cast<CThing*>(thing)->AddTC(componentName,false,reinterpret_cast<CTCParamsBase const*>(0)));}source->PostVirtualDeed((EOpinionDeedType)deed,5.0f);}
 }
}