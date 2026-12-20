// std::_Rb_tree<...>::~_Rb_tree() of the map<long, CShopItem> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x00776AA0
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCShopItem@@@std@@U?$_Select1st@U?$pair@$$CBJVCShopItem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCShopItem@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00777560, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): the tree type is the proven callee's: 0x00776AA0 is STLport _M_erase of map<long, CShopItem> (CTCShop::Stock, Ego_r.pdb;
//   see that row). Retail holds two bodies over that callee that differ only in their rel32 call
//   displacements (same targets), 0x00777560 and 0x00777A40: the tree's destructor and the container's (which holds the tree as its member _M_t and inlines this
//   whole body). Retail links without identical-COMDAT folding (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name; FableWin.pdb holds the container spelling ??1?$map@JVCShopItem.. but no address of ours;
//   (b) $MAP has no name at either address; (c) retail neighbours decide: this body directly follows the tree constructor ??0?$_Rb_tree<..> 0x00777520 (agree_std)
//   and 0x00777A40 directly follows map::map() 0x00777A00 (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library
//   (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00776aa0@@QAE@XZ over a local node model, shared with 0x00777A40 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CShopItem.h"

template std::_Rb_tree<long, std::pair<long const, CShopItem>, std::_Select1st<std::pair<long const, CShopItem> >, std::less<long>, std::allocator<std::pair<long const, CShopItem> > >::~_Rb_tree();
