// std::_Rb_tree<...>::~_Rb_tree() of the map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00AD3300 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD4F30, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_13, ruling R-B1-2): the tree type is the proven callee's: 0x00AD3300 is STLport _M_erase of map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > (the local tree of COptimisedPrimitive::Initialise 0x00ACA830, per the callee row; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00AD4F30 and 0x00AD5E00 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) the PDB name sets hold no STL instance names; (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x00AD5E00 directly follows map::map() 0x00AD5DC0 (agree_pdb): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body sits among vector members (0x00AD4D10, 0x00AD4E20), away from its container's constructor. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00ad3300@@QAE@XZ over a local node model, shared with 0x00AD5E00 (group-1 collision).
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_STLP_MAP
#include "engine/QuadricOptimiserTypes.h"

template std::_Rb_tree<std::pair<long, long>, std::pair<std::pair<long, long> const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >, std::_Select1st<std::pair<std::pair<long, long> const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > >, std::less<std::pair<long, long> >, std::allocator<std::pair<std::pair<long, long> const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > >::~_Rb_tree();

