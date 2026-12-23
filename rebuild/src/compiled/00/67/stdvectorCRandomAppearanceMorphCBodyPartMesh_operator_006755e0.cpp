// std::vector<CRandomAppearanceMorph::CBodyPartMesh>::operator=(const vector&) -- STLport assignment: a fresh block when the other vector is larger than the capacity, else assignment over the live elements
// Leaf: ??4?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@V?$allocator@VCBodyPartMesh@CRandomAppearanceMorph@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x006755E0, 311 bytes, thiscall, returns *this, `ret 4`.
// Identity: STLport 4.6 stl/_vector.c; Ego_r.pdb ??4?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@...@QAEAAV01@ABV01@@Z.
// Callees: __uninitialized_copy 0x00674FA0, __copy 0x00674D80 and _Destroy 0x00675500, all __fastcall (the unit is /Gr);
//   _M_clear 0x00675530.
// Text: the shared STLport and CRandomAppearanceMorph headers. Row 0x00674D80 includes this file for its __copy.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "engine/CRandomAppearanceMorph.h"

typedef CRandomAppearanceMorph::CBodyPartMesh CValue;
template std::vector<CValue>& std::vector<CValue>::operator=(const std::vector<CValue>&);
