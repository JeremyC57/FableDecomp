// CTCInventoryMagic::OnCreate() -- fetches the magic-inventory sub-def from the owner's def, points the inventory at its inventory def, runs the base OnCreate and empties the screen's entry vector
// Leaf: ?OnCreate@CTCInventoryMagic@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072DC70, length 108 bytes (+ int3). Vtable 0x012668EC slot 4 (the catalog's
// "vfunc_4"; slot 4 of the CTCBase vtable is OnCreate).
// Callees: CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x00485815 (manifest names a propagated CAbilityDef
// instantiation), CTCInventoryBase::SetPDef(long) @ 0x005BDB4D, CTCInventoryBase::OnCreate() @ 0x005C0121, the one-argument
// vector::resize(n) @ 0x00443F90 on the NHeroInformationScreens::CBase subobject's vector (manifest "AddPrimitive", propagated),
// the defs' slot 1 on release.
// Shape: the owner's def is held by the temporary CDefPointer of GetPBaseDef() round GetSubDef (add-ref and release both null-tested), the
// sub-def by a CDefPointer local released at the end.
// Layout: CThing PDef +0x70; retail CTCInventoryBase 0x130 bytes, ParentThing +0x04; the CBase subobject at +0x130 (vptr) with
// its 8-byte-element vector at +0x134; the magic def's inventory-def index at +0x94 (retail offset).
// NF56 (round 7, queue q10427): the handle vector is STLport 4.6.2 std::vector<CEnginePrimitiveHandle> (stlport/fable_containers.h,
//   FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; engine/CEnginePrimitiveHandle.h), so the call binds 0x00443F90 as
//   ?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z (the self row's STLport spelling, as
//   0x00602E30 / 0x0064F659).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER_REFERENCE   // the PDB reference form (0x0066EB11)
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE
#define FABLE_RETAIL_CTCINVENTORYBASE_ONCREATE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CTCInventoryMagic.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CPlayerGui.h"

void CTCInventoryMagic::OnCreate()
{
    CDefPointer<const CCreatureDef> creature_def;
    GetParentThing().GetPBaseDef()->GetSubDef(&creature_def);
    SetPDef(creature_def->MagicScreenInventory);
    NInventory::CTCInventoryBase::OnCreate();
    InventoryMagicPrimitiveHandles.resize(0);
}
