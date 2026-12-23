// std::vector<CRandomAppearanceMorph::CBodyPartMesh>::_M_fill_insert(position, n, x) -- STLport fill insert: n copies of x go in at position, inside the spare room or through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@V?$allocator@VCBodyPartMesh@CRandomAppearanceMorph@@@std@@@std@@QAEXPAVCBodyPartMesh@CRandomAppearanceMorph@@IABV34@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086E5C0, 333 bytes, thiscall, `ret 0Ch`.
// Identity: STLport 4.6 stl/_vector.c. 24-byte elements, copied by 0x0086D870 / 0x0086D8C0 and assigned by fill 0x0086D9D0;
//   TransferBinaryIn 0x0086BFB0 resizes BodyParts[i], a CArray<CBodyPartMesh> (Ego_r.pdb), through it.
// Callees: the helpers above and __copy_backward 0x0086D5E0 (random access form: a zero distance pointer and the tag are pushed),
//   all __fastcall (the unit is /Gr); _M_insert_overflow 0x0086E3B0.
// Text: the shared STLport and CRandomAppearanceMorph headers.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/CRandomAppearanceMorph.h"

typedef CRandomAppearanceMorph::CBodyPartMesh CValue;
template void std::vector<CValue>::_M_fill_insert(CValue*, unsigned int, const CValue&);
