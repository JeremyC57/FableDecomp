// std::_Rb_tree<CThing*, CThing*, _Identity<CThing*>, ...>::~_Rb_tree() of the set<CThing*> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the
//   tree holds nodes, _M_erase 0x0079EEC0 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base
//   destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079F2E0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF16, R-B1-2 form): the tree type is the callee's, set<CThing*> (see row 0x0079EEC0). Retail holds two bodies over that callee that differ only
//   in their rel32 call displacements, 0x0079F2E0 and 0x0079F450: the tree's destructor and the set's (which inlines this whole body). Retail links
//   without identical-COMDAT folding (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name; FableWin.pdb holds ~set<CThing*> (no address of ours); (b) $MAP has no name at
//   either address; (c) retail neighbours decide: this body directly follows the tree constructor 0x0079F2A0 (agree_std) and 0x0079F450 directly follows
//   set::set() 0x0079F410 (agree_pdb): VC7.1 emitted each constructor and destructor together. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase0079eec0@@QAE@XZ over a local node model, shared with 0x0079F450 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
class CThing;
#include "stlport/fable_map.h"

template std::_Rb_tree<CThing*, CThing*, std::_Identity<CThing*>, std::less<CThing*>, std::allocator<CThing*> >::~_Rb_tree();
