// std::vector<NGraphicAppearance::CPrimitive*>::_M_insert_overflow -- STLport growth insert, the POD overload (__true_type): allocate size + max(size, fill_len), memmove head, fill, memmove tail unless atend, free, adopt
// Leaf: ?_M_insert_overflow@?$vector@PAVCPrimitive@NGraphicAppearance@@V?$allocator@PAVCPrimitive@NGraphicAppearance@@@std@@@std@@IAEXPAPAVCPrimitive@NGraphicAppearance@@ABQAV34@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006422B0, 216 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity (LF21, LF21_VECOVF_1; best evidence, one source): the retail caller 0x00642440 (vector<NGraphicAppearance::CPrimitive*>::_M_fill_insert, compiled from a row-local STLport model) binds this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the element type is the caller's (descriptive_names
//   basis one-source:caller-binding (row-local model)). Support: binder model row-local (0x00642440 is the same vector's _M_fill_insert); element type vector<NGraphicAppearance::CPrimitive*> is an Ego_r type (CTCRandomAppearanceMorph::PrimHandles +28), and the callers are graphic-appearance code (0x00707440 hero appearance modifiers, 0x007E15C0 CTCGraphicAppearanceMultipleStaticMeshes).
//   Was the placeholder element instance ?_M_insert_overflow@?$vector@PAVCUnprovenElement_006422b0@@V?$allocator@PAVCUnprovenElemen...
//   The body is STLport 4.6 vector::_M_insert_overflow from the shared header (explicit instantiation; RELOCATION_MATCH).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "stlport/fable_containers.h"
namespace NGraphicAppearance { class CPrimitive; }
namespace std {
template void vector<NGraphicAppearance::CPrimitive*>::_M_insert_overflow(NGraphicAppearance::CPrimitive**, NGraphicAppearance::CPrimitive* const&, const __true_type&, unsigned int, bool);
}
