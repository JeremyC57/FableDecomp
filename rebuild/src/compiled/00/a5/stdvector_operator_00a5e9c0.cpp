// std::vector<CVertexShaderInput::CStreamInfo>::operator=(const vector&) -- STLport 4.6: a new block when the capacity is too small, else assign over the live elements and copy the rest
// Leaf: ??4?$vector@VCStreamInfo@CVertexShaderInput@@V?$allocator@VCStreamInfo@CVertexShaderInput@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5E9C0, 421 bytes.
// Callees: __uninitialized_copy 0x00A5E7F0, __destroy_aux 0x00A5E900, malloc 0x00BFEA0E, free 0x00BFEA14.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CVertexShaderInput.h"
extern template std::vector<CVertexStreamFormat::CDataElement>& std::vector<CVertexStreamFormat::CDataElement>::operator=(const std::vector<CVertexStreamFormat::CDataElement>&);   // called
typedef CVertexShaderInput::CStreamInfo TInfo;
extern template TInfo* __fastcall std::__uninitialized_copy<const TInfo*, TInfo*>(const TInfo*, const TInfo*, TInfo*, const std::__false_type&);   // 0x00A5E7F0, called
extern template void __fastcall std::__destroy_aux<TInfo*>(TInfo*, TInfo*, const std::__false_type&);   // 0x00A5E900, called
template std::vector<TInfo>& std::vector<TInfo>::operator=(const std::vector<TInfo>&);
