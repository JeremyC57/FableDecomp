// std::__find<const CANavQuadTreeNode**, CNavNavigableLeafNode*>(first, last, value, const random_access_iterator_tag&) -- STLport 4.6 _algobase.c.
// Leaf: ??$__find@PAPBVCANavQuadTreeNode@@PAVCNavNavigableLeafNode@@@std@@YIPAPBVCANavQuadTreeNode@@PAPBV1@0ABQAVCNavNavigableLeafNode@@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7D050, 112 bytes, __fastcall, /O2. Callers 0x00A76A80, 0x00A780B0.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/C2DVector.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavNavigableLeafNode.h"
namespace std { template const CANavQuadTreeNode** FABLE_FASTCALL __find<const CANavQuadTreeNode**,CNavNavigableLeafNode*>(const CANavQuadTreeNode**,const CANavQuadTreeNode**,CNavNavigableLeafNode* const&,const random_access_iterator_tag&); }
