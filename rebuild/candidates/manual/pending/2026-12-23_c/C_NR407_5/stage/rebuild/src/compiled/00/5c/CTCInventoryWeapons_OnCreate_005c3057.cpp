// CTCInventoryWeapons::OnCreate() -- registers the weapons screen with the hero-information screen manager, points the inventory at the owner's CCreatureDef WeaponsInventory def and runs the base OnCreate
// Leaf: ?OnCreate@CTCInventoryWeapons@@UAEXXZ
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C3057, length 124 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: CPlayerGui::GetPHeroInfoScreensManager() const @ 0x00437CD0 (manifest "CWorld::DrawGetEnvironment", propagated;
// the body reads +0x32C), NHeroInformationScreens::CManager::RegisterScreen(const CBase*) @ 0x0066EB11,
// CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x00485815, CTCInventoryBase::SetPDef(long) @ 0x005BDB4D,
// CTCInventoryBase::OnCreate() @ 0x005C0121, the defs' slot 1 on release. Globals: the player GUI @ 0x013B8790.
// Shape: the screen argument is the null-safe conversion to the NHeroInformationScreens::CBase secondary base at +0x130, pushed before the
// manager getter runs. The owner's def is held by the temporary CDefPointer of GetPBaseDef() round GetSubDef (add-ref and release both
// null-tested), the sub-def by a CDefPointer local that is released at the end.
// Layout: CThing PDef +0x70; retail CTCInventoryBase 0x130 bytes, ParentThing +0x04; CCreatureDef::WeaponsInventory at
// +0x80 (retail offset).
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER_REFERENCE   // the PDB reference form (0x0066EB11)
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_WEAPONS_LIFETIME_PASS33
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CPlayerGui.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

void CTCInventoryWeapons::OnCreate()
{
    CPlayerGui::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefPointer<const CCreatureDef> creature_def;
    GetParentThing().GetPBaseDef()->GetSubDef(&creature_def);
    SetPDef(creature_def->WeaponsInventory);
    NInventory::CTCInventoryBase::OnCreate();
}
