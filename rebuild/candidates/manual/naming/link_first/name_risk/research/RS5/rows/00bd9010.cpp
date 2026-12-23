// __thiscall std::_Rb_tree<unsigned long, struct std::pair<unsigned long const, class CArray<class C3DVector>>, struct std::_Select1st<struct std::pair<unsigned long const, class CArray<class C3DVector>>>, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class CArray<class C3DVector>>>>::~_Rb_tree<unsigned long, struct std::pair<unsigned long const, class CArray<class C3DVector>>, struct std::_Select1st<struct std::pair<unsigned long const, class CArray<class C3DVector>>>, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class CArray<class C3DVector>>>>(void)
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD9010
// Name: the landed map<unsigned long,CArray<C3DVector>>::operator[] 00bd9110 lies between its rows and calls the same tree.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00BD8A10 + pair order. Was ??1CRetailTree_erase00bd8a10@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00BD8A10 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned long, std::pair<unsigned long const, CArray<C3DVector > >, std::_Select1st<std::pair<unsigned long const, CArray<C3DVector > > >, std::less<unsigned long >, std::allocator<std::pair<unsigned long const, CArray<C3DVector > > > >::~_Rb_tree();
