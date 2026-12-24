// std::set<EWeaponClass>::set() -- STLport 4.6 set default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$set@W4EWeaponClass@@U?$less@W4EWeaponClass@@@std@@V?$allocator@W4EWeaponClass@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453572, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Member: CCombatAbilityBlockingData::ValidBlockWeaponTypes +0x20; caller 0x00453DE0. The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _set.h `set() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb has the name too.
// Callee: the tree constructor 0x00451ADD.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EWeaponClass.h"
template std::set<EWeaponClass, std::less<EWeaponClass>, std::allocator<EWeaponClass > >::set();
