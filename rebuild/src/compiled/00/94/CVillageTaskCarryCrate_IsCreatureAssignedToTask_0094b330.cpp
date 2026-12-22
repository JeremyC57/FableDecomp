// operator==(const CBaseObject* item, const CIntelligentPointer<CThingBuilding>& pointer) -- true when the pointer holds that object
// Leaf: ??$?8VCThingBuilding@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingBuilding@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094B330, 21 bytes, __fastcall (item in ecx, pointer in edx), plain `ret`.
// Identity: PLACED. FableWin.pdb ai_state_group_go_to_pub.obj holds this template instance beside CAIStateGroup_GoToPub::IsStaffed, which calls it in the debug
//   build; in retail the row stands among the same object's functions, and IsStaffed 0x00947FB0 expands the comparison in line, so nothing calls this copy.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50.
// Body: engine/CIntelligentPointer.h's raw-item-first comparison opt-in (the body of the CThingPlayerCreature instance 0x00933250), explicitly instantiated.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in @Is_94b330@8.
#include "rebuild_abi.h"
class CBaseObject;
class CThingBuilding;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
#include "engine/CIntelligentPointer.h"

template bool FABLE_FASTCALL operator==<CThingBuilding>(const CBaseObject* item, const CIntelligentPointer<CThingBuilding>& pointer);
