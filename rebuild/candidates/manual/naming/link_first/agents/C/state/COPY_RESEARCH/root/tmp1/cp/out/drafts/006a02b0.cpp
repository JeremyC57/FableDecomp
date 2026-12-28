// CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::FinishAction() -- restore the haste contribution after unsheathing.
// Retail: 006a02b0, 240 bytes, thiscall
// Genuine STLport insertion bodies expose the original temporary lifetimes.
// Leaf: ?FinishAction@CCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@UAEXXZ
// CompilerFlags: /d2inlS20
// Inline-budget: /d2inlS20 -- STLport's _Construct inside _Rb_tree<void*, pair<void* const, float>, ..>::_M_create_node 0x00580428: Fable.exe expands it
//   (the flag of that home row; without it the copy calls _Construct). This row's own code is SPEED and does not change.
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY                      // 0x00410DE0
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER                // 0x0040F020
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0
#include "rebuild_abi.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEHASTE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_PRIVATE
#define FABLE_RETAIL_CTCHASTE_MAKE_PAIR
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBULLETTIME
#define FABLE_RETAIL_CTCHASTE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCBulletTime.h"
#include "engine/CTCHaste.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventoryWithHasteAction.h"
void CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::FinishAction()
{
 CCreatureAction_UnsheatheItemFromInventory::FinishAction();
 const CTCBulletTime* tctime=0;
 if(PCreature->PeekTC(&tctime)){
  CTCHaste* ptc_haste=0;
  if(!PCreature->GetTC(&ptc_haste))
   ptc_haste=GFDebugPDynamicCast(PCreature->AddTC("CTCHaste",true,0),(CTCHaste*)0);
  ptc_haste->SetActionSpeedMultiplier(HasteKey,tctime->GetTimeMultiplier());
 }
}
#ifdef _MSC_VER
#pragma optimize("s", on)      // the map<void*, float> insertion copies of this unit are the size form in Fable.exe (0x005808A0, 0x00580D21, 0x00580428); VC7.1 gives template copies the mode at the end of the file
#endif
