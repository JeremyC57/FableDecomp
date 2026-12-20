// std::_Rb_tree<...>::~_Rb_tree() of the set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x00882BC0
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@PAU123@U?$_Identity@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$less@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@V?$allocator@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00883D60, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): the tree type is the proven callee's: 0x00882BC0 is STLport _M_erase of set<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*> (the CScreenEffectPriorityStack key sets, erased by the landed Clear 0x00881210 and ~CScreenEffectPriorityStack 0x008814C0, Ego_r.pdb; see that row).
//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x00883D60 and 0x00884220: the tree's destructor
//   and the container's (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding
//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); FableWin.pdb holds the container spelling ??1?$set@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@.. (no address of ours); (b) $MAP has no name at either address;
//   (c) retail neighbours decide: this body directly follows the tree constructor ??0?$_Rb_tree<..> 0x00883D20 (agree_std) and 0x00884220 directly follows
//   set::set() 0x008841E0 (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00882bc0@@QAE@XZ over a local node model, shared with 0x00884220 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#include "stlport/fable_map.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

template std::_Rb_tree<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*, NScreenEffect::CScreenEffectPriorityStack::CStackEntry*, std::_Identity<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*>, std::less<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*>, std::allocator<NScreenEffect::CScreenEffectPriorityStack::CStackEntry*> >::~_Rb_tree();
