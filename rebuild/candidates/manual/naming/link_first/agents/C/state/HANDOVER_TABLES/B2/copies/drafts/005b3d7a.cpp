// CTCInventoryClothing::SetThingAsWearingClothingSuit(CThing& thing, long suitDefIndex) -- strips the thing's clothing appearance modifiers and dresses it in every part of the hero suit `suitDefIndex` that the inventory actually holds, then refreshes the modifiers
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B3D7A, length 212 bytes (`ret 8`). Frame-pointer size TU: optimize("s", on).
// Callees: std::bitset::test @ 0x00410DE0 and CVectorMap::LowerBound @ 0x0040F020 (the inline GetInterface for type 0x5E),
// CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(long) @ 0x00706640, AddAppearanceModifierWithReplace(long)
// @ 0x00706950 and UploadChangesToGraphics() @ 0x00707930, CTCBase::GetDefinitionManager() const @ 0x006869D0,
// CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const @ 0x0042AF3C, CDefClassBase::GetSubDef<CHeroSuitDef>
// const @ 0x005935C4 (landed), NInventory::CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long) const @ 0x005BDF08, the STLport tree successor
// _Rb_global<bool>::_M_increment @ 0x004292C0 (`__cdecl`), the defs' virtual slot 1 on release.
// Layout: CThing presence bits +0x20, interface map +0x44; CHeroSuitDef::SuitParts (map<EClothingSuitPart,long>) at +0x28
// (PDB +0x28; node: part +0x10, item def index +0x14).
// Shape: the GetInterface key lives in the dead `thing` slot ([ebp+8]), which then becomes the zeroed home of the suit's def out
// pointer (`and [ebp+8],0`); the sub-def out pointer takes the dead `suitDefIndex` slot ([ebp+0Ch]); the suit def is read into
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
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CGameDefinitionManager.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: the headers of the speed-built functions end with optimize("", on)
#endif
enum { APPEARANCE_MODIFIER_CLOTHING = 2 };
class CTCHeroAttachableAppearanceModifiers { public:        // interface type 0x5E
    void RemoveAllAppearanceModifiers(long type);    // 0x00706640
    void AddAppearanceModifierWithReplace(long defIndex);   // 0x00706950
    void UploadChangesToGraphics();                  // 0x00707930 (Ego_r.pdb QAEXXZ)
};
namespace NInventory {
class CTCInventoryBase : public CTCBase { public:
    unsigned char _pad0C[0x130 - 0xC];
    long GetNumberOfItemsOfTypeInInventory(long itemType) const;   // 0x005BDF08 (Ego_r.pdb QBE)
};
}
class CTCInventoryClothing : public NInventory::CTCInventoryBase {
private:
    void SetThingAsWearingClothingSuit(CThing& thing, long suitDefIndex);   // Ego_r.pdb ?SetThingAsWearingClothingSuit@CTCInventoryClothing@@AAEXAAVCThing@@J@Z
};
void CTCInventoryClothing::SetThingAsWearingClothingSuit(CThing& thing, long suitDefIndex)
{
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (thing.GetTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &modifiers)) {
        modifiers->RemoveAllAppearanceModifiers(APPEARANCE_MODIFIER_CLOTHING);
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(suitDefIndex, &def);
        CDefPointer<const CHeroSuitDef> suit;
        def->GetSubDef(&suit);
        for (std::map<EClothingSuitPart, long>::const_iterator it = suit->SuitParts.begin(); it != suit->SuitParts.end(); ++it) {
            if (GetNumberOfItemsOfTypeInInventory((*it).second) > 0)
                modifiers->AddAppearanceModifierWithReplace((*it).second);
        }
        modifiers->UploadChangesToGraphics();
    }
}
