// std::_Rb_tree<...>::~_Rb_tree() of the map<CCharString, CCountedPointer<CConsoleInputBase> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x009EF6E0 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VCConsoleInputBase@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EFF10, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_5, ruling R-B1-2): the tree type is the proven callee's: 0x009EF6E0 is STLport _M_erase of map<CCharString, CCountedPointer<CConsoleInputBase> > (CConsole::RegisteredConsoleInputs, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x009EFF10 and 0x009EFFA0 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (B_RTREEDTOR_5; reworded by B1c, kit B_RTREEBASIS_1, under A's batch-3 ruling (2)): this body was placed by ELIMINATION and stays
//   landed. The container side is decided: 0x009EFFA0 directly follows map<CCharString, CCountedPointer<CConsoleInputBase> >::map() 0x009EFF60 (agree_pdb), VC7.1 emitting the container's constructor
//   and destructor together. This body has no positive witness of its own: it does not follow the tree's constructor, and neither retail
//   neighbour is a non-stand-in member of this _Rb_tree instantiation (below: 0x009EFEC0 (unrowed); above: 0x009EFF60 (the container's constructor)).
//   It is the ~_Rb_tree because it is the pair's other body and the PDB name sets, the census and the Ego_r layouts show no other container
//   over this tree (no ~multimap / ~set / ~map besides the one above, no sole-member class). Under EXTRA_RULES "Tree-dtor twin placed by the
//   tree's own member run" a new pair of this kind would be held. None of the three PDB name sets holds a ??1?$_Rb_tree@ name (FableWin.pdb, a Dinkumware build where ~_Rb_tree is always inlined, holds the container's destructor spelling instead); $MAP has no name at either address.
//   Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase009ef6e0@@QAE@XZ over a local node model, shared with 0x009EFFA0 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class CConsoleInputBase;

template std::_Rb_tree<CCharString, std::pair<CCharString const, CCountedPointer<CConsoleInputBase> >, std::_Select1st<std::pair<CCharString const, CCountedPointer<CConsoleInputBase> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, CCountedPointer<CConsoleInputBase> > > >::~_Rb_tree();

