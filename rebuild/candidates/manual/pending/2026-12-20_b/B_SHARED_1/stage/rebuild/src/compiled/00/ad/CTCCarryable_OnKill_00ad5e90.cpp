// std::_Rb_tree of std::map<unsigned long, QuadricOptimiserInternals::CContractionReference>::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD5E90; unreferenced in retail (no call, no data).
// Identity: it calls 0x00AD5240, the _M_erase of the tree of std::map<unsigned long, QuadricOptimiserInternals::CContractionReference> (landed 0x00AD5240 and 0x00AD6810).
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x00AD6560 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00AD5240
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

typedef std::pair<const unsigned long, QuadricOptimiserInternals::CContractionReference> Value;
template void std::_Rb_tree<unsigned long, Value, std::_Select1st<Value>, std::less<unsigned long>, std::allocator<Value> >::clear();
