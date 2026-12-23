// std::map<unsigned long, CArray<C3DVector> >::~map() -- STLport 4.6 _map.h: the implicit destructor, ~_Rb_tree expanded (clear, free the header node)
// Leaf: ??1?$map@KV?$CArray@VC3DVector@@@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD90C0; unreferenced in retail (no call, no data).
// Identity: it calls 0x00BD8A10, the _M_erase of the tree of std::map<unsigned long, CArray<C3DVector> > (landed _M_insert 0x00BD8A60, _M_copy 0x00BD8B30 and map::operator[] 0x00BD9110).
// Order (ruling RC1): the twin 0x00BD9010 has the same body and the same callee; the lower one is the tree's destructor, the higher one the container's. FableWin.pdb has the name.
// Was a shared stand-in name (~CRetailTree_erase00bd8a10).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00BD8A10
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<unsigned long, CArray<C3DVector> >::~map();
