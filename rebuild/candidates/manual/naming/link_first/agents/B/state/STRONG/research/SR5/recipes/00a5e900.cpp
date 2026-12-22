// Leaf: ??$__destroy_aux@PAVCStreamInfo@CVertexShaderInput@@@std@@YIXPAVCStreamInfo@CVertexShaderInput@@0ABU__false_type@0@@Z
// std::__destroy_aux(std::pair<unsigned long, CArrayHolder>* first, std::pair<unsigned long, CArrayHolder>* last, const __false_type&) -- destroy a range of {key, CBaseClass-derived array holder} entries
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5E900, length 55 bytes.
// Label correction: the catalog "_Destroy_range<std::allocator<CSpeechFrame>>" is propagated. The stride is 0x14; the
// inlined element destructor frees a vector block at +0x08 and then calls 0x0099A2E0 on +0x04, which only stores vtable
// 0x01231710 = CBaseClass (rtti-vtables): the value is a CBaseClass-derived class holding one CArray, destroyed by its
// compiler-generated destructor (which drops its own vtable reset). 25 callers (CPatchTesselationEdgeStrip area,
// 0x00A91074 ...); the value class is not identified, so it is modelled as CArrayHolder.
// Convention: LTCG register form -- first in ecx, last in edx, the tag pointer on the stack (`ret 4`).
// Callees: free @ 0x00BFEA14 (vector block), CBaseClass::~CBaseClass @ 0x0099A2E0.
// Shape: as 0x009B8070 -- the real STLport ~vector / ~_Vector_base chain gives the strength-reduced element pointer
// (`lea esi,[edi+8]`, the base destructor at `[esi-4]`).
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_compiler.h"
#include "engine/CVertexShaderInput.h"

template void FABLE_FASTCALL std::__destroy_aux<CVertexShaderInput::CStreamInfo*>(CVertexShaderInput::CStreamInfo*, CVertexShaderInput::CStreamInfo*, const std::__false_type&);
