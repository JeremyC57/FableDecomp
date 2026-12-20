// std::_Rb_tree<...>::~_Rb_tree() of the map<EOpinionReactionType, EOpinionTargetingConditionType> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x0067A800
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067B6C0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): the tree type is the proven callee's: 0x0067A800 is STLport _M_erase of map<EOpinionReactionType, EOpinionTargetingConditionType> (COpinionReactionManagerDef::TargetingCondition at +0x54, erased by the landed ~COpinionReactionManagerDef 0x00678460, Ego_r.pdb; see that row).
//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x0067B6C0 and 0x0067BE00: the tree's destructor
//   and the container's (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding
//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); FableWin.pdb holds the container spelling ??1?$map@W4EOpinionReactionType@@W4EOpinionTargetingConditionType.. (no address of ours); (b) $MAP has no name at either address;
//   (c) retail neighbours decide: this body directly follows the tree constructor ??0?$_Rb_tree<..> 0x0067B680 (agree_std) and 0x0067BE00 directly follows
//   map::map() 0x0067BDC0 (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase0067a800@@QAE@XZ over a local node model, shared with 0x0067BE00 (group-1 collision).
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EOpinionReactionType.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/EOpinionTargetingConditionType.h"

template std::_Rb_tree<EOpinionReactionType, std::pair<EOpinionReactionType const, EOpinionTargetingConditionType>, std::_Select1st<std::pair<EOpinionReactionType const, EOpinionTargetingConditionType> >, std::less<EOpinionReactionType>, std::allocator<std::pair<EOpinionReactionType const, EOpinionTargetingConditionType> > >::~_Rb_tree();
