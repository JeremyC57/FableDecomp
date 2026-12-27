// std::__uninitialized_copy(CVertexShader*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__uninitialized_copy@PAVCVertexShader@@PAV1@@std@@YIPAVCVertexShader@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6BAB0, length 53 bytes, `ret 8`.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_COPYCTOR
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#include "stlport/fable_containers.h"
#include "engine/CVertexShader.h"
namespace {
// Fidelity: scaffolding, not retail: a use of the shader's destructor, so that VC7.1 expands CVertexShaderData::Release in this unit's copy of
// ??_GCVertexShader (0x009C1AE0) as in its home; without it the copy calls Release. Internal to this unit.
void DestroyLocalShader(const CVertexShader& other) { CVertexShader shader(other); }
}
template CVertexShader* __fastcall std::__uninitialized_copy(CVertexShader*, CVertexShader*, CVertexShader*, const std::__false_type&);
