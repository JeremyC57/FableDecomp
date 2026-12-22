// std map<unsigned long, QuadricOptimiserInternals::CContractionReference> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD4480.
// Identity: calls the iterator operator-- 0x00AD1800; type as in the row of that iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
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
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"
template std::pair<std::_Rb_tree_iterator<std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference >, std::_Nonconst_traits<std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference > > >, bool> std::_Rb_tree<unsigned long, std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference >, std::_Select1st<std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference > >, std::less<unsigned long >, std::allocator<std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference > > >::insert_unique(const std::pair<unsigned long const, QuadricOptimiserInternals::CContractionReference >&);
