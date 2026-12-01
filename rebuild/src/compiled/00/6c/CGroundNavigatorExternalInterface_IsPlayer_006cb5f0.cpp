// CGroundNavigatorExternalInterface::IsPlayer() const -- true when the navigating creature's class type (+0x10) is 2 (the player)
// Leaf: ?IsPlayer@CGroundNavigatorExternalInterface@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CB5F0, 17 bytes, `ret`; reached only through vftable slot 20.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 20 of vftable 0x0125EC9C, RTTI .?AVCGroundNavigatorExternalInterface@@): onto
//   engine/CGroundNavigatorExternalInterface.h (FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL, slot 20 declaration, public virtual
//   const) with Creature +0x04; Ego_r.pdb 0x007010C0 / FableWin.pdb 0x02477510 ?IsPlayer@CGroundNavigatorExternalInterface@@UBE_NXZ. Second check
//   (NF542-2): Ego_r's vftable 0x01070D54 has retail's slot order (slots 18 / 19 GetMinPathCost / GetMaxPathCost and 0..3, 5, 6, 9 agree_pdb by
//   name, every slot the same ret N); FableWin's body compares Creature's CClass::GetType() with 2, which retail and Ego_r read in place
//   (CClass::Type +0x10, a byte). Was the row-local stand-in ?IsPlayer@C@@QAE_NXZ.
// Model: the creature is engine/CThingCreatureBase.h on its retail chain (CThingGameObject : CThingPhysical : CThing : CClass) in the
//   include recipe of the landed 0x006CE300; the body reads CClass::Type (+0x10) directly, as Ego_r does (`cmp byte ptr [eax+10h],2`;
//   FableWin's debug body calls the inline CClass::GetType, whose pick-any copy the direct read keeps out of the object).
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/CGroundNavigatorExternalInterface.h"

bool CGroundNavigatorExternalInterface::IsPlayer() const
{
    return Creature->Type == 2;
}
