// std::_Rb_tree<unsigned long, pair<const unsigned long, float>, ...>::_S_minimum(_Rb_tree_node*) -- STLport stl/_tree.h: the leftmost node, by the function of the node base, expanded
// Leaf: ?_S_minimum@?$_Rb_tree@KU?$pair@$$CBKM@std@@U?$_Select1st@U?$pair@$$CBKM@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@KAPAU?$_Rb_tree_node@U?$pair@$$CBKM@std@@@2@PAU32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD01F0, 26 bytes, cdecl; no caller and no stored address in Fable.exe.
// Name: descriptive (no PDB has STLport). Fable.exe has 26 functions with these bytes, each with the _S_maximum of the same tree behind it; the one of the node base itself is 0x0041C7E0.
//   Three stand in lib_3d_quadric_optimiser_internals.obj: 0x00ACF450, 0x00AD01F0, 0x00AD0250. That object has three copy constructors of trees that use them: set<unsigned long> 0x00AD3A10,
//   map<unsigned long, float> 0x00AD4210 and map<unsigned long, CContractionReference> 0x00AD5920. VC7.1 writes both groups in the same order, so the three are paired by order only.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_SMINIMUM
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, float> TGroupWeight;   // an element of COptimisedVertex::Groups
typedef std::_Rb_tree<unsigned long, TGroupWeight, std::_Select1st<TGroupWeight>, std::less<unsigned long>, std::allocator<TGroupWeight> > TGroupTree;
template std::_Rb_tree_node<TGroupWeight>* TGroupTree::_S_minimum(std::_Rb_tree_node<TGroupWeight>*);
