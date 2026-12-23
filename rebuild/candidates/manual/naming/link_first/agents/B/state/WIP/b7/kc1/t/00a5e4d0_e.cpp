// std::vector::operator=(const vector& x) -- STLport vector assignment for vector<CVertexStreamFormat::CDataElement>, 8-byte elements: reallocate-and-copy when x outgrows the capacity, else copy over the live prefix and copy-construct any tail; the finish pointer set to start + x.size()
// Leaf: ??4?$vector@VCDataElement@CVertexStreamFormat@@V?$allocator@VCDataElement@CVertexStreamFormat@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5E4D0, 198 bytes, `ret 4`.
// Callers: 0x00A5E618 (a CArray<> operator= wrapper @ 0x00A5E610) and the implicit copy assignments @ 0x00A5E730 /
//   0x00A5E790 / 0x00A5E830 of three classes holding such an array. Callees: vector::_M_allocate_and_copy @ 0x00A5DEE0,
//   free @ 0x00BFEA14 (_M_clear's deallocate), __copy_ptrs(first, last, result, __false_type) @ 0x00A5DF30 and
//   __uninitialized_copy(first, last, result, __false_type) @ 0x00A5DDE0 (both out of line, __fastcall: first ecx,
//   last edx, then the result and the tag reference on the stack).
// Label: the manifest's `StdVector_Assign_PairFloatEnum_v2` is propagated from an Ego_r Dinkumware body; the element is
//   CVertexStreamFormat::CDataElement {Register, DataType} (Ego_r.pdb): callees 0x00A5DEE0 / 0x00A5DF30 are landed for it, and 0x00A5E830 copies
//   CVertexShaderInput::CStreamInfo, whose StreamFormat.DataElements it assigns. STLport 4.6 `vector::operator=`.
// Shape: the __false_type tag (user ctor: no store) is homed in x's dead argument slot (x lives in ebp).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"

typedef CVertexStreamFormat::CDataElement Element;
template std::vector<Element>& std::vector<Element>::operator=(const std::vector<Element>&);
