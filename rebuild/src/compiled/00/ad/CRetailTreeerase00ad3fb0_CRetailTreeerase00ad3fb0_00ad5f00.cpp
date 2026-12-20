// std::_Rb_tree<...>::~_Rb_tree() of the multimap<float, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00AD3FB0 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@MU?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@U?$_Select1st@U?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@U?$less@M@2@V?$allocator@U?$pair@$$CBMV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD5F00, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_15, ruling R-B1-2): the tree type is the proven callee's: 0x00AD3FB0 is STLport _M_erase of multimap<float, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > (QuadricOptimiserInternals::COptimisedPrimitive::VertexPairContractions, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00AD5F00 and 0x00AD6650 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) the PDB name sets hold no STL instance names; (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x00AD6650 directly follows multimap::multimap() 0x00AD6610 (agree_pdb): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body sits among other containers' members (0x00AD5E90 clear of map<unsigned long, CContractionReference>, 0x00AD5ED0 CCountedPointer::DeleteData), away from its container's constructor. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00ad3fb0@@QAE@XZ over a local node model, shared with 0x00AD6650 (group-1 collision).
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_STLP_MAP
#include "engine/QuadricOptimiserTypes.h"

template std::_Rb_tree<float, std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >, std::_Select1st<std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > >, std::less<float>, std::allocator<std::pair<float const, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > >::~_Rb_tree();

