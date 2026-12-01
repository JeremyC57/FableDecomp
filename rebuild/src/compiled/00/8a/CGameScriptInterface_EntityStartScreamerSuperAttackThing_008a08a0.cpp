// CGameScriptInterface::EntityStartScreamerSuperAttackThing(const CScriptThing&,const CScriptThing&) -- submit a counted super attack mode
// Leaf: ?EntityStartScreamerSuperAttackThing@CGameScriptInterface@@UBEXABVCScriptThing@@0@Z
// NF560 (2026-11-30, virtual class move on NF558 B3's recipe; NF558-4): the self was ?EntityStartScreamerSuperAttackThing@CGameScriptInterfaceMethods@@QBEXABUScriptMethods@@0@Z
//   (a non-virtual member of a stand-in derived class over a stand-in script-thing class); it is the CGameScriptInterface virtual of slot 542
//   (engine/CGameScriptInterface.h, vtable 0x01260F0C; Ego_r / FableWin ?EntityStartScreamerSuperAttackThing@CGameScriptInterface@@UBEXABVCScriptThing@@0@Z;
//   retail `ret 8` = the label's two references, NF554-1). Defined on the engine class (FABLE_RETAIL_NSCRIPT) with the engine CScriptThing
//   (slots 11 GetPThing +0x2C and 75 IsAlive +0x12C, the only CScriptThing calls); the CThing view, its component map and LowerBound 0x0040F020
//   stay HEAD's row-local model (F557-6 (b) does not apply). Callees unchanged (NF147's PDB spellings).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail008A08A0,169 bytes. Mode ctor008AC3F0; counted pointer ctor00718A00; AddMode0073ACC0. PDB CModeScreamerSuperAttack size132; mode class on engine/NCreatureMode_CModeScreamerSuperAttack.h.
// Naming (NF147, 2026-11-20; q6408): the local CModeScreamerSuperAttack / CountedMode / CreatureModeManagerMethods / CCPPointerInfo models replaced by
//   engine/NCreatureMode_CModeScreamerSuperAttack.h (PDB ctor (CThing&, const CThing&), declared there), engine/CTCCreatureModeManager.h
//   (ADDMODEPOINTER) and engine/CCountedPointer.h (CALLED_CTOR); 0x0073ACC0 binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z, 0x00718A00 the FableWin.pdb CCountedPointer<CModeBase>
//   ctor, 0x008AC3F0 the Ego_r / FableWin ??0CModeScreamerSuperAttack@NCreatureMode@@QAE@AAVCThing@@ABV2@@Z.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#define CThing CThingDonor
#include "engine/_quarantine/CThing.h"
#undef CThing
// Native bitset has9words/map44/life91 versus donor10words/map48/lifeA1; retain named native view below.
#include "fable_string.h"
#include "engine/C3DVector.h"
class CTCBase;
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:ComponentEntry *Start,*Finish;ComponentEntry* LowerBound(const ETCInterfaceType& key);};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap; //0040F020
class CThing { public: const C3DVector& GetPos() const; };
struct CThingNative : public CThing { public: void* VTable; unsigned char Base[0x1c]; unsigned int UsingComponents[9]; ComponentMap Components; unsigned char AfterComponents[0x45]; unsigned char Dead:1; unsigned char OtherLifeFlags:7; }; //004C73D0
class CBaseObject;
#include "engine/NCreatureMode_CModeScreamerSuperAttack.h"
void CGameScriptInterface::EntityStartScreamerSuperAttackThing(const CScriptThing& attacker,const CScriptThing& target)const{
 if(attacker.IsAlive()&&target.IsAlive()){
 CThingNative* owner=static_cast<CThingNative*>(attacker.GetPThing());
 if(owner->UsingComponents[1]&0x20000){ComponentMap* map=&owner->Components;ComponentEntry* it=map->LowerBound((ETCInterfaceType)49);ComponentEntry* end=map->Finish;CTCCreatureModeManager* modes=static_cast<CTCCreatureModeManager*>(((void*)(it==end||it->first>49?end:it)->second));
 modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeScreamerSuperAttack(*owner,*target.GetPThing())));
 }}}