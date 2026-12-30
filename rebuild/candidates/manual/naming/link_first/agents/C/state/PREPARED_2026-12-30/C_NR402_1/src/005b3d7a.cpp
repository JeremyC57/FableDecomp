// CTCInventoryClothing::SetThingAsWearingClothingSuit(CThing& thing, long suit_def_index) -- strips the thing's clothing appearance modifiers and dresses it in every part of the hero suit `suit_def_index` that the inventory actually holds, then refreshes the modifiers
// Leaf: ?SetThingAsWearingClothingSuit@CTCInventoryClothing@@AAEXAAVCThing@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B3D7A, length 212 bytes (`ret 8`). Frame-pointer size TU: optimize("s", on).
// Callees: std::bitset::test @ 0x00410DE0 and CVectorMap::LowerBound @ 0x0040F020 (the inline GetTC for type 0x5E),
// CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(EHeroAttachableAppearanceModifierType) @ 0x00706640, AddAppearanceModifierWithReplace(long)
// @ 0x00706950 and UploadChangesToGraphics() @ 0x00707930, CTCBase::GetDefinitionManager() const @ 0x006869D0,
// CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const @ 0x0042AF3C, CDefClassBase::GetSubDef<CHeroSuitDef>
// const @ 0x005935C4 (landed), NInventory::CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long) const @ 0x005BDF08, the tree step
// std::_Rb_global<bool>::_M_increment @ 0x004292C0 (`__cdecl`), the defs' virtual slot 1 on release.
// Layout: CThing presence bits +0x20, interface map +0x44; CHeroSuitDef::SuitParts (map<EClothingSuitPart,long>) at +0x28
// (PDB +0x28; node: part +0x10, item def index +0x14).
// Shape: the GetTC key lives in the dead `thing` slot ([ebp+8]), which then becomes the zeroed home of the suit's def out
// pointer (`and [ebp+8],0`); the sub-def out pointer takes the dead `suit_def_index` slot ([ebp+0Ch]); the suit def is read into
// a register (edi) and released by its CDefPointer destructor without a null test (already read through), the owning def through
// the slot with one. The map walk re-reads end() every pass; `this` is spilled to [ebp-4] and 0x5E to edi (`push 5Eh ; pop edi`).
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// The two def lookups are the shared templates of engine/CDefinitionManager.h in their size bodies (0x0042AF3C, 0x005935C4), not stand-ins.
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // 0x0042AF3C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_COVERS
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_UPLOADCHANGES
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ADDWITHREPLACE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVEALL
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SETTHINGASWEARINGCLOTHINGSUIT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CTCInventoryClothing.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: the headers of the speed-built functions end with optimize("", on)
#endif
void CTCInventoryClothing::SetThingAsWearingClothingSuit(CThing& thing, long suit_def_index)
{
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (thing.GetTC(&modifiers)) {
        modifiers->RemoveAllAppearanceModifiers(APPEARANCE_CLOTHING);
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(suit_def_index, &def);
        CDefPointer<const CHeroSuitDef> suit;
        def->GetSubDef(&suit);
        for (std::map<EClothingSuitPart, long>::const_iterator it = suit->SuitParts.begin(); it != suit->SuitParts.end(); ++it) {
            if (GetNumberOfItemsOfTypeInInventory((*it).second) > 0)
                modifiers->AddAppearanceModifierWithReplace((*it).second);
        }
        modifiers->UploadChangesToGraphics();
    }
}
