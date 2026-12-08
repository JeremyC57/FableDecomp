// CTCInventoryClothing::SetThingAsWearingSelectedClothes(CThing* thing) -- strips the thing's clothing modifiers and re-applies every selected suit part's item
// Leaf: ?SetThingAsWearingSelectedClothes@CTCInventoryClothing_Retail@@QAEXPAVCThing@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B406D, length 121 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound @ 0x0040F020,
// CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(type) @ 0x00706640 and
// AddAppearanceModifierWithReplace(long) @ 0x00706950 (interface 0x5E), the STLport tree successor
// _Rb_global<bool>::_M_increment @ 0x004292C0 (__cdecl; manifest "CMemoryAllocatorVariableSize::GetNoAllocatedAreas", byte twin).
// Shape: the inline GetInterface (map::find form: `found = (it == last || key < it->type) ? last : it`) keeps 0x5E in edi (`push 5Eh ; pop edi`) and the key in the dead `thing` slot; the map walk
// re-reads end() (the header pointer) every pass and only positive item indices are applied.
// Layout: engine/CTCInventoryClothing.h (PDB) has CurrentClothingSelected at +0x15C with 16-byte containers; retail has
// 12-byte containers and a narrower base, so the map (header pointer first) sits at +0x140 and a local view carries the PDB name.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?_M_increment@@YAPAUSNode@@PAU1@@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "stlport/fable_map.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

enum { APPEARANCE_MODIFIER_CLOTHING = 2 };
class CTCHeroAttachableAppearanceModifiers { public:        // interface type 0x5E
    void RemoveAllAppearanceModifiers(long type);    // 0x00706640
    void AddAppearanceModifierWithReplace(long defIndex);   // 0x00706950
};
struct SNode {                                       // _Rb_tree_node<pair<const EClothingSuitPart, long>>
    long   _M_color;
    SNode* _M_parent;
    SNode* _M_left;
    SNode* _M_right;
    long   first;                                    // +0x10 EClothingSuitPart
    long   second;                                   // +0x14 item def index
};
struct CSuitPartMap {                                // std::map<EClothingSuitPart, long> (12 bytes)
    SNode* _M_header;
    unsigned long _M_node_count;
    long _M_key_compare;
    SNode* begin() { return _M_header->_M_left; }
    SNode* end() { return _M_header; }
};
struct CTCInventoryClothing_Retail {
    void* __vftable;                                 // +0x000
    unsigned char _pad_0x004[0x13C];
    CSuitPartMap CurrentClothingSelected;            // +0x140
    void SetThingAsWearingSelectedClothes(CThing* thing);
};
void CTCInventoryClothing_Retail::SetThingAsWearingSelectedClothes(CThing* thing)
{
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (thing->GetTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &modifiers)) {
        modifiers->RemoveAllAppearanceModifiers(APPEARANCE_MODIFIER_CLOTHING);
        for (SNode* it = CurrentClothingSelected.begin(); it != CurrentClothingSelected.end(); it = (SNode*)std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)it)) {
            if (it->second > 0)
                modifiers->AddAppearanceModifierWithReplace(it->second);
        }
    }
}