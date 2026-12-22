// std map<const CANavQuadTreeNode*, long> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@QBVCANavQuadTreeNode@@J@std@@U?$_Nonconst_traits@U?$pair@QBVCANavQuadTreeNode@@J@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7E730, 79 bytes.
// Identity: only caller 00a819b0 (landed, binds this name); parameter type of AddToIndexTable (FableWin.pdb)
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CNAVQUADTREENODE
#include "engine/CNavQuadTreeNode.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<std::pair<const CANavQuadTreeNode* const, long >, std::_Nonconst_traits<std::pair<const CANavQuadTreeNode* const, long > > >& std::_Rb_tree_iterator<std::pair<const CANavQuadTreeNode* const, long >, std::_Nonconst_traits<std::pair<const CANavQuadTreeNode* const, long > > >::operator--();
