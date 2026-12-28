// CCreatureAction_TrollGroundPound::Initialise -- apply health-dependent action speed.
// Grade: MASKED_MATCH(268v268); relocation audit and exact-body tests accompany this source.
// CompilerFlags: /d2inlS20
// Inline-budget: /d2inlS20 -- STLport's _Construct inside _Rb_tree<void*, pair<void* const, float>, ..>::_M_create_node 0x00580428: Fable.exe expands it
//   (the flag of that home row; without it the copy calls _Construct). This row's own code is SPEED and does not change.
// Retail: 008c7280,268 bytes,virtual thiscall.
// Leaf: ?Initialise@CCreatureAction_TrollGroundPound@@UAEXXZ
// Complete STLport tree insertion is visible, preserving the native temporary lifetime.
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY                      // 0x00410DE0
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER                // 0x0040F020
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0
#include "rebuild_abi.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHASTE
#define FABLE_RETAIL_CTCHASTE_MAKE_PAIR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTrollBattleDef.h"
#include "engine/CTCHaste.h"
#include "engine/CCreatureAction_TrollGroundPound.h"
inline const CThingBaseDef& CThing::PeekBaseDef()const{return *PBaseDef;}
// The three members below are SPEED in Fable.exe, so they are specializations (the end of this file is in size mode for the map copies).
template<> inline void CDefPointer<const CTrollBattleDef>::Release(){                                             // 0x008C7780
 if(Object){
  CDefPointeeBase* object=Object;
  if(--object->IVRefCount==0) object->Delete();
  Object=0;
 }
}
template<> inline CDefPointer<const CTrollBattleDef>::~CDefPointer(){ Release(); }                               // 0x008C77F0
template<> inline bool CDefClassBase::GetSubDef<CTrollBattleDef>(CDefPointer<const CTrollBattleDef>* out)const { // 0x008C78F0
 const CSubDefInfo* info=GetPSubDefInfo(CTrollBattleDef::StatGetTypeName());
 if(info){
  CDefPointer<const CDefClassBase> def=PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
  out->SetDynamicCast(def);
  return true;
 }
 return false;
}
void CCreatureAction_TrollGroundPound::Initialise(){
 CCombatActionBase::Initialise();
 CDefPointer<const CTrollBattleDef> ptroll_battle_def;
 if(PCreature->PeekBaseDef().GetSubDef(&ptroll_battle_def)){
  CTCHaste* ptc_haste;
  if(!PCreature->GetTC(&ptc_haste)){
   ptc_haste=static_cast<CTCHaste*>(PCreature->AddTC("CTCHaste",false,0));
  }
  if(ptc_haste){
   float speed_multiplier=ptroll_battle_def->GroundPoundSpeedMultiplierEnd-ptroll_battle_def->GroundPoundSpeedMultiplierStart;
   ptc_haste->SetActionSpeedMultiplier(this,ptroll_battle_def->GroundPoundSpeedMultiplierStart+speed_multiplier*(1.0f-PCreature->GetHealthPercentage()));
  }
 }
}
#ifdef _MSC_VER
#pragma optimize("s", on)      // the map<void*, float> insertion copies of this unit are the size form in Fable.exe (0x005808A0, 0x00580D21, 0x00580428); VC7.1 gives template copies the mode at the end of the file
#endif
