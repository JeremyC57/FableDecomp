// CTCInventoryMap::OnCreate() -- registers the map screen with the hero-information screen manager, points the inventory at the owner's CCreatureDef MapScreenInventory def, runs the base OnCreate, then sizes/clears the map-screen primitive handle vectors and caches the last region number
// Retail 0x00602E30, 244 bytes (+ int3), esp frame (speed TU: `push ecx`, the null-safe base conversion as
// `test ; je ; lea ; jmp ; xor`). Catalogued as "CTCInventoryMap::vfunc_4": slot 4 of the CTCInventoryMap vtable
// 0x01257A9C (rtti-vtables.tsv) = OnCreate, and it calls CTCInventoryBase::OnCreate 0x005C0121.
// Callees: CPlayerGui::GetPHeroInfoScreensManager() const 0x00437CD0 (global player GUI 0x013B8790),
// NHeroInformationScreens::CManager::RegisterScreen(const CBase*) 0x0066EB11, CDefClassBase::GetSubDef<T>
// 0x00485815, CTCInventoryBase::SetPDef(long) 0x005BDB4D, CTCInventoryBase::OnCreate 0x005C0121,
// vector<CEnginePrimitiveHandle>::Resize(long) 0x00443F90 and erase(first, last) 0x00440D70, CTCBase::PeekWorld
// 0x00686A80, CWorld slot 13 (+0x34, PeekWorldMap), CWorldMap::GetRegionCount 0x004FB470 (advisor kit t09:
// was GetNoMaps; retail 0x004FB470 is (end - begin) / 0x58 over +0x2C/+0x30, sizeof(CRegion) = 0x58, the stride GetRegion 0x004FC180
// indexes, as engine/CWorldMap.h declares; the result minus one is the last region index), the defs' slot 1 on release.
// Shape: as CTCInventoryWeapons::OnCreate 0x005C3057: the owner's def is held by the temporary CDefPointer of GetPBaseDef() round
// GetSubDef, the sub-def by a CDefPointer local released at the end; the handle vectors are cleared with clear().
// Layout (retail, 12-byte STLport vectors; Ego_r.pdb names): the NHeroInformationScreens::CBase secondary base +0x130,
// MapScreenPrimitiveHandles +0x1AC, MapScreenQuestPrimitiveHandles +0x1B8, MapScreenTeleportPrimitiveHandles +0x1C4,
// MapScreenHousePrimitiveHandles +0x1D0, NumRegions +0x23C; CCreatureDef::MapScreenInventory at +0x8C.
// Leaf: ?OnCreate@CTCInventoryMap@@UAEXXZ
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// NF48 (round 7): the CPrimitiveHandleVector stand-in is STLport 4.6.2 std::vector<CEnginePrimitiveHandle> from the shared stlport/fable_containers.h;
// FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE + FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL keeps erase(iterator, iterator) 0x00440D70 and resize(size_type) 0x00443F90 out of line as retail calls it.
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
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_REGIONCOUNT
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CTCINVENTORYMAP_LOGBOOK
#define FABLE_RETAIL_CTCINVENTORYMAP_MAPMEMBERS
#define FABLE_RETAIL_VT_CTCINVENTORYMAP
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CRegion.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CTCInventoryMap.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CPlayerGui.h"

void CTCInventoryMap::OnCreate()
{
    CPlayerGui::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefPointer<const CCreatureDef> creature_def;
    GetParentThing().GetPBaseDef()->GetSubDef(&creature_def);
    SetPDef(creature_def->MapScreenInventory);
    NInventory::CTCInventoryBase::OnCreate();
    MapScreenPrimitiveHandles.resize(2);
    MapScreenQuestPrimitiveHandles.clear();
    MapScreenTeleportPrimitiveHandles.clear();
    MapScreenHousePrimitiveHandles.clear();
    NumRegions = PeekWorld().PeekWorldMap().GetRegionCount() - 1;
}
