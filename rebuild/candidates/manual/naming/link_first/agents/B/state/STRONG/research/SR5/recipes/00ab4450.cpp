// Leaf: ??$__uninitialized_copy@PAVCStreamInfo@CVertexShaderInput@@PAV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PAV12@00ABU__false_type@0@@Z
// _global::UninitCopy_CStreamInfo_00ab4450(const CStreamInfo* first, const CStreamInfo* last, CStreamInfo* result, const __false_type&) -- STLport __uninitialized_copy<CVertexShaderInput::CStreamInfo*>: placement copy-construct stream infos (index, then the vertex stream format with its element array), return the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4450, length 61 bytes (+3 int3 pad), `ret 8`.
// Callers: 0x00AB459A / 0x00AB45F6 in the landed vector<CVertexShaderInput::CStreamInfo>::_M_insert_overflow 0x00AB4540
//   (its same-TU stand-in "UninitializedCopy" is this body).
// Callees: CArray<CVertexStreamFormat::CDataElement>::CArray(const CArray&) @ 0x00A5E0A0.
// Identity: the catalog label `_Uninit_copy<_Vector_const_iterator<..unsigned int..>, ...>` is propagated. Vtable
//   0x0129D578 is CVertexStreamFormat (rtti-vtables.tsv, slot 0 = deleting dtor 0x00A5E670). Layout as the landed
//   caller: CStreamInfo (20 bytes) = StreamIndex +0, StreamFormat +4; CVertexStreamFormat (16) = vptr +0, DataElements
//   (12-byte retail CArray) +4. Byte twin of 0x00A5E7F0 (the same instance in the skeletal-morph TU).
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)`, `__fastcall` (first in ecx -> edi,
//   last in edx -> ebx, result + the tag reference on the stack, result -> esi). The inline copy constructors store the
//   index, the derived vtable (the CBaseClass vtable store is dead), then call the array's out-of-line copy
//   constructor on `this+8`; placement-new null test on the destination. The named `cur = result` copy makes VC7.1 load
//   result into esi before the empty-range test and return it from one shared epilogue (GOTCHAS 009f6c00); looping on
//   `result` itself gives a second epilogue that reloads the argument.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_compiler.h"
#include "engine/CVertexShaderInput.h"

template CVertexShaderInput::CStreamInfo* FABLE_FASTCALL std::__uninitialized_copy<CVertexShaderInput::CStreamInfo*, CVertexShaderInput::CStreamInfo*>(CVertexShaderInput::CStreamInfo*, CVertexShaderInput::CStreamInfo*, CVertexShaderInput::CStreamInfo*, const std::__false_type&);
