// std::_Rb_tree<...>::~_Rb_tree() of the set<NUISystem::CComponent*> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x00534C60
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@PAVCComponent@NUISystem@@PAV12@U?$_Identity@PAVCComponent@NUISystem@@@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@PAVCComponent@NUISystem@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00535650, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): the tree type is the proven callee's: 0x00534C60 is STLport _M_erase of set<NUISystem::CComponent*> (NUISystem::CComponent::PositionChildren, Ego_r.pdb; see that row).
//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x00535650 and 0x00535790: the tree's destructor
//   and the container's (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding
//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); FableWin.pdb holds the container spelling ??1?$set@PAVCComponent@NUISystem@@.. (no address of ours); (b) $MAP has no name at either address;
//   (c) retail neighbours decide: this body directly follows the tree constructor ??0?$_Rb_tree<..> 0x00535610 (agree_std) and 0x00535790 directly follows
//   set::set() 0x00535750 (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00534c60@@QAE@XZ over a local node model, shared with 0x00535790 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }

template std::_Rb_tree<NUISystem::CComponent*, NUISystem::CComponent*, std::_Identity<NUISystem::CComponent*>, std::less<NUISystem::CComponent*>, std::allocator<NUISystem::CComponent*> >::~_Rb_tree();
