// CTCInventoryClothing::ResetMannequin() -- when there is a mannequin, dress it like the hero: copy the hero's worn clothing appearance modifiers (type 2) onto the mannequin's, replacing whatever it wore
// Leaf: ?ResetMannequin@CTCInventoryClothing@@QAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe @ 0x005B425B, 209 bytes, __fastcall `ret`. Ego_r.pdb `?ResetMannequin@CTCInventoryClothing@@QAEXXZ`
// (name inferred: the only argument-less CTCInventoryClothing member that fits -- it reads PMannequin and rebuilds its
// clothing from the hero's; the landed InitialiseMannequin 0x005B37F7 creates PMannequin at the same +0x158).
// Callees: std::bitset::test @ 0x00410DE0 and CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (the inlined
// CThing::GetTC for interface 0x5E = CTCHeroAttachableAppearanceModifiers, on the owner and on the mannequin),
// list<long>::list(const allocator&) @ 0x0042AB58, CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierList
// (list<long>&, EHeroAttachableAppearanceModifierType) const @ 0x00706800, ::RemoveAllAppearanceModifiers(EHeroAttachableAppearanceModifierType) @ 0x00706640,
// ::AddAppearanceModifierWithReplace(long) @ 0x00706950, ~list<long> @ 0x0042AB73.
// Model: shared headers only (engine/CTCInventoryClothing.h, engine/CTCHeroAttachableAppearanceModifiers.h).
// Layout: retail CTCInventoryClothing (12-byte containers): ParentThing +0x04, PMannequin +0x158 (PDB +0x17C).
// Shape: frame-pointer size TU; early returns keep the list in the function block, so its frame word ([ebp-8]) is not
// packed with the inlined GetTC key ([ebp-0Ch]) -- the nested-if form packs them into one word (frame 0Ch v 10h,
// a temporary key packs the same way); `push 5Eh ; pop edi` serves both lookups' test and key; the hero's component is
// spilled to [ebp-10h], the mannequin's lives in edi; the list's allocator temporary is the frame byte [ebp-1] (the
// list constructor's same-TU body).
// Name fix (agentNF 2026-11-10): `worn` is the shared STLport 4.6 list<long> (was a local CLongList); _List_base ctor 0x0042AB58 / dtor
//   0x0042AB73 and GetAppearanceModifierList 0x00706800 bound under their real spellings; the ctor keeps its same-TU body (STLport
//   _List_base body as an explicit specialisation).
// Label: the catalog's Appearance_UpdateModifiers is this method.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33            // GetTC calls bitset<274>::test 0x00410DE0
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_RESETMANNEQUIN
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVEALL
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ADDWITHREPLACE
#include "stlport/fable_containers.h"   // list<long>: _List_base ctor 0x0042AB58 / dtor 0x0042AB73 out of line
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#pragma optimize("s", on)
// The list constructor's same-TU out-of-line body (it builds only the sentinel), as in the landed AddClothingToThing.
#pragma auto_inline(off)
template<> std::_List_base<long, std::allocator<long> >::_List_base(const std::allocator<long>&)
    : _M_node(std::allocator<std::_List_node<long> >(), 0)
{
    std::_List_node<long>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
#pragma auto_inline(on)
void CTCInventoryClothing::ResetMannequin()
{
    if (!PMannequin)
        return;
    CTCHeroAttachableAppearanceModifiers* heroModifiers;
    if (!ParentThing->GetTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &heroModifiers))
        return;
    CTCHeroAttachableAppearanceModifiers* mannequinModifiers;
    if (!PMannequin->GetTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &mannequinModifiers))
        return;
    std::list<long> worn;
    heroModifiers->GetAppearanceModifierList(worn, APPEARANCE_CLOTHING);
    mannequinModifiers->RemoveAllAppearanceModifiers(APPEARANCE_CLOTHING);
    for (std::list<long>::iterator node = worn.begin(); node != worn.end(); ++node)
        mannequinModifiers->AddAppearanceModifierWithReplace(*node);
}
