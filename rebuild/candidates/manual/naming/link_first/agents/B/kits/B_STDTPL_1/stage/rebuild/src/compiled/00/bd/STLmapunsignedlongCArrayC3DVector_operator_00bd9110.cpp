// std::map<unsigned long, CArray<C3DVector> >::operator[](const key_type& k) -- STLport 4.6 _map.h: lower_bound, insert a default
//   value when the key is absent, return the mapped CArray
// Leaf: ??A?$map@KV?$CArray@VC3DVector@@@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@3@@std@@QAEAAV?$CArray@VC3DVector@@@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BD9110, 161 bytes, thiscall, `ret 4`.
// Identity: STLport 4.6 map::operator[], spelt as its binder CEngineInternalPrimitiveAnimatedMesh::InitialiseBoneScalings 0x00BD2A90
//   binds it (reloc_bindings) and emits it as a pick-any COMDAT of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared stlport/fable_map.h map (FABLE_RETAIL_STLP_MAP, the binder's opt-in) over engine/CArray.h / engine/C3DVector.h,
//   explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to the binder's copy (48 / 48 shared COMDATs).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"
template CArray<C3DVector>& std::map<unsigned long, CArray<C3DVector> >::operator[](const unsigned long&);