// CTCInventoryClothing::SetThingAsWearingSelectedClothes(CThing& thing) -- strips the thing's clothing modifiers and re-applies every selected suit part's item
// Leaf: ?SetThingAsWearingSelectedClothes@CTCInventoryClothing@@AAEXAAVCThing@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B406D, length 121 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound @ 0x0040F020,
// CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(EHeroAttachableAppearanceModifierType) @ 0x00706640 and
// AddAppearanceModifierWithReplace(long) @ 0x00706950 (interface 0x5E), the STLport tree successor
// _Rb_global<bool>::_M_increment @ 0x004292C0 (__cdecl; manifest "CMemoryAllocatorVariableSize::GetNoAllocatedAreas", byte twin).
// Shape: the inline GetTC (map::find form: `found = (it == last || key < it->type) ? last : it`) keeps 0x5E in edi (`push 5Eh ; pop edi`) and the key in the dead `thing` slot; the map walk
// re-reads end() (the header pointer) every pass and only positive item indices are applied.
// Layout: engine/CTCInventoryClothing.h: std::map<EClothingSuitPart, long> CurrentClothingSelected at +0x140.
// Model: the shared headers with the define set of the landed caller 0x005B48A2 (OnItemSelected).
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?_M_increment@@YAPAUSNode@@PAU1@@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33            // GetTC calls bitset<274>::test 0x00410DE0
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTION
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SELECT
#define FABLE_RETAIL_CLOTHING_LIFETIME_PASS33
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVEALL
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ADDWITHREPLACE
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#pragma optimize("s", on)

void CTCInventoryClothing::SetThingAsWearingSelectedClothes(CThing& thing)
{
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (thing.GetTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &modifiers)) {
        modifiers->RemoveAllAppearanceModifiers(APPEARANCE_CLOTHING);
        for (std::map<EClothingSuitPart, long>::iterator it = CurrentClothingSelected.begin(); it != CurrentClothingSelected.end(); ++it) {
            if (it->second > 0)
                modifiers->AddAppearanceModifierWithReplace(it->second);
        }
    }
}
