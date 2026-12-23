// std::_Rb_tree of std::map<unsigned long, CArray<C3DVector> >::~_Rb_tree() -- STLport 4.6 _tree.h ~_Rb_tree(): clear(), then the base frees the header node
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD9010; unreferenced in retail (no call, no data).
// Identity: it calls 0x00BD8A10, the _M_erase of the tree of std::map<unsigned long, CArray<C3DVector> > (landed _M_insert 0x00BD8A60, _M_copy 0x00BD8B30 and map::operator[] 0x00BD9110).
// Order (ruling RC1): the twin 0x00BD90C0 has the same body and the same callee; the lower one is the tree's destructor, the higher one the container's. Best-guess name
//   (descriptive_names.tsv line, basis one-source:callee-tree).
// Was a shared stand-in name (~CRetailTree_erase00bd8a10).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00BD8A10
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, CArray<C3DVector> > Value;
template std::_Rb_tree<unsigned long, Value, std::_Select1st<Value>, std::less<unsigned long>, std::allocator<Value> >::~_Rb_tree();
