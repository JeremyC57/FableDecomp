// _global::UninitCopy_CStreamInfo_00ab4450(const CStreamInfo* first, const CStreamInfo* last, CStreamInfo* result, const __false_type&) -- STLport __uninitialized_copy<CVertexShaderInput::CStreamInfo*>: placement copy-construct stream infos (index, then the vertex stream format with its element array), return the advanced result
// Leaf: ??$__uninitialized_copy@PAVCStreamInfo@CVertexShaderInput@@PAV12@@std@@YIPAVCStreamInfo@CVertexShaderInput@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB4450, length 61 bytes (+3 int3 pad), `ret 8`.
// Callers: 0x00AB459A / 0x00AB45F6 in the landed vector<CVertexShaderInput::CStreamInfo>::_M_insert_overflow 0x00AB4540
//   (both compile this body from the shared header).
// Callees: vector<CVertexStreamFormat::CDataElement>::vector(const vector&) @ 0x00A5E0A0.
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
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "stlport/fable_containers.h"
#include "engine/CVertexStreamFormat.h"
// The element array's copy constructor 0x00A5E0A0 is called out of line in retail: declared only.
namespace std { template<> vector<CVertexStreamFormat::CDataElement>::vector(const vector<CVertexStreamFormat::CDataElement>&); }
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo StreamInfo;
template StreamInfo* __fastcall std::__uninitialized_copy(StreamInfo*, StreamInfo*, StreamInfo*, const std::__false_type&);
