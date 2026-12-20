// std::_Rb_tree<...>::~_Rb_tree() of the map<unsigned long, CCharString> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x00630D90
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBKVCCharString@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCCharString@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006311D0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF16, ruling R-B1-2): the tree type is the proven callee's: 0x00630D90 is STLport _M_erase of map<unsigned long, CCharString> (CUIDef::ActionMap at +0x1C4 (Ego_r layout; NF50 nf44 entry 55), Ego_r.pdb; see that row).
//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x006311D0 and 0x00631420: the tree's destructor
//   and the container's (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding
//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); FableWin.pdb holds the container spelling ??1?$map@KVCCharString@@.. (no address of ours); (b) $MAP has no name at either address;
//   (c) retail neighbours (EXTRA_RULES tree-member run, ead02e1e72): this body sits in its own tree's member run: prev 0x006310E0 ?_M_copy@?$_Rb_tree<unsigned long, pair<const unsigned long, CCharString>..> (agree_std, the callee's instantiation; next 0x00631220 is ??4 of the ETableSprites tree);
//   its twin 0x00631420 directly follows map::map() 0x006313E0 (agree_pdb). Same-body check: no ~multimap / ~set over these tree arguments and no class whose
//   only member is this map in the PDB name sets, the census or the Ego_r layouts (CUIDef, 604 bytes, holds it as ActionMap). Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00630d90@@QAE@XZ deriving from std::map<unsigned long, CCharString> (NF50 form; its _M_erase call already bound the callee's STLport spelling), shared with 0x00631420 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned long, std::pair<unsigned long const, CCharString >, std::_Select1st<std::pair<unsigned long const, CCharString > >, std::less<unsigned long >, std::allocator<std::pair<unsigned long const, CCharString > > >::~_Rb_tree();
