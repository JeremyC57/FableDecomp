// std::__destroy_aux(first, last, __false_type) for CVertexShaderInput::CStreamInfo -- STLport 4.6: destroy each element (its format frees the block of data elements)
// Leaf: ??$__destroy_aux@PAVCStreamInfo@CVertexShaderInput@@@std@@YIXPAVCStreamInfo@CVertexShaderInput@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5E900, 613 bytes.
// Callers: vector::operator= 0x00A5E9C0, vector::_M_insert_overflow 0x00AB4540. Callee: free 0x00BFEA14.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CVertexShaderInput.h"
typedef CVertexShaderInput::CStreamInfo TInfo;
template void __fastcall std::__destroy_aux<TInfo*>(TInfo*, TInfo*, const std::__false_type&);
