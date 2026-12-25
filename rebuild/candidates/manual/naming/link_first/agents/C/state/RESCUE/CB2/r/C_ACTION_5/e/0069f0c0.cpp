// CCreatureAction_SheatheItemToInventory_ForUnholyPower::CCreatureAction_SheatheItemToInventory_ForUnholyPower(CThingCreatureBase& creature, const CCharString& itemName, CCreatureActionBase* parentAction, long priority) -- construct the CCreatureAction_SheatheItemToInventory base with the same four arguments, then install this class's vtable
// Leaf: ??0CCreatureAction_SheatheItemToInventory_ForUnholyPower@@QAE@AAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069f0c0, 42 bytes, thiscall, returns this, `ret 10h`.
// Identity (proven): it stores vtable 0x0125CB9C (RTTI .?AVCCreatureAction_SheatheItemToInventory_ForUnholyPower@@, direct base CCreatureAction_SheatheItemToInventory) after calling the base constructor 0x0069EF80 with its four arguments; Ego_r.pdb ??0CCreatureAction_SheatheItemToInventory_ForUnholyPower@@QAE@AAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z; caller CTCSpecialAbilities::SetupUnholyPower 0x0072CE20.
// Callee: CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory 0x0069EF80.
// Shape (family L037): the four stack arguments re-pushed in reverse, base ctor call, `mov [esi], vtable`.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORUNHOLYPOWER_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_FORUNHOLYPOWER_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"
#include "engine/CCreatureAction_SheatheItemToInventory_ForUnholyPower.h"
CCreatureAction_SheatheItemToInventory_ForUnholyPower::CCreatureAction_SheatheItemToInventory_ForUnholyPower(CThingCreatureBase& creature, const CCharString& animation, CCreatureActionBase* followUp, long priority)
    : CCreatureAction_SheatheItemToInventory(creature, animation, followUp, priority)
{
}
