// __thiscall std::map<unsigned long, class CArray<class C3DVector>, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class CArray<class C3DVector>>>>::~map<unsigned long, class CArray<class C3DVector>, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class CArray<class C3DVector>>>>(void)
// Leaf: ??1?$map@KV?$CArray@VC3DVector@@@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD90C0
// Name: the landed map<unsigned long,CArray<C3DVector>>::operator[] 00bd9110 lies between its rows and calls the same tree.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00BD8A10 + pair order. Was ??1CRetailTree_erase00bd8a10@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00BD8A10 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

template std::map<unsigned long, CArray<C3DVector >, std::less<unsigned long >, std::allocator<std::pair<unsigned long const, CArray<C3DVector > > > >::~map();
