// CTCInventoryBase::AddCategory(CTCInventoryBase* inventory, long defIndex, CThing* owner) -- looks up the category def and, when present, appends a CCategory built from it and hands the new back() its owner
// Leaf: ?AddCategory@CTCInventoryBase@NInventory@@IAEXPAV12@JPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C024A, length 119 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: CGameDefinitionManager::Get() @ 0x0044C6B0, CDefinitionManager::GetDef<CInventoryCategoryDef>(long,
// CDefPointer*) @ 0x005C0C99 (manifest "GetDef<CSpecialAbilitiesDrunkennessDef>", byte twin), NInventory::CCategory::CCategory(
// CDefPointer<const CInventoryCategoryDef>, CTCInventoryBase*, long) @ 0x005BFCD9, vector<CCategory>::push_back @ 0x005C2D32,
// ~CCategory @ 0x005C2739 (manifest "~CCreatureAction_FireMissileWeapon", byte twin), CCategory owner setter (builds a
// CIntelligentPointer<CThing>) @ 0x005BD183 (manifest "swap<CTCBase::CRegisteredTCInfo>", byte twin).
// Shape: the original statements over the shared headers; GetDef is a visible body kept out of line, so the def is read once after the call.
// Layout: retail CTCInventoryBase Categories {first,last,end} at +0x20.
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_FORCEINLINE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY  // GetDef<CInventoryCategoryDef> 0x005C0C99: visible body, called
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE         // vector<NInventory::CCategory>::push_back 0x005C2D32
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ADDCATEGORY
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ITEMQUERIES
#define FABLE_RETAIL_CCATEGORY_CTOR_DTOR_DECL
#define FABLE_RETAIL_CINVENTORYCATEGORYDEF_PARENTDEF
#include "fable_string.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/_quarantine/CInventoryCategoryDef.h"

void NInventory::CTCInventoryBase::AddCategory(CTCInventoryBase* inventory, long def_index, CThing* owner)
{
    CDefPointer<const CInventoryCategoryDef> def;
    if (CGameDefinitionManager::Get().GetDef(def_index, &def)) {
        Categories.push_back(CCategory(def, inventory, def_index));
        Categories.back().SetCategoryThingAssociation(owner);
    }
}
