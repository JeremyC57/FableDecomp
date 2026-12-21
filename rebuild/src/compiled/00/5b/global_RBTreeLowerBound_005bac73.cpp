// private: struct std::_Rb_tree_node<struct std::pair<enum EClothingSuitPart const, long>> * __thiscall std::_Rb_tree<enum EClothingSuitPart, struct std::pair<enum EClothingSuitPart const, long>, struct
// Leaf: ?_M_lower_bound@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@J@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@2@ABW4EClothingSuitPart@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BAC73; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x005BBBF3 (public: long & __thiscall std::map<enum EClothingSuitPart, long, struct std::less<enum ECl) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?RBTree_LowerBound@Tree@@QAEPAVTreeNode@@PAH@Z.
// Model: the caller 0x005BBBF3's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_node<std::pair<EClothingSuitPart const, long> > * std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, long>, std::_Select1st<std::pair<EClothingSuitPart const, long> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, long> > >::_M_lower_bound(EClothingSuitPart const &) const;
