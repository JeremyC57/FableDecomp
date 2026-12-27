// std::__uninitialized_fill_n(CVertexShader*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__uninitialized_fill_n@PAVCVertexShader@@IV1@@std@@YIPAVCVertexShader@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6B700, 49 bytes, `__fastcall` (first ecx, n edx, &x and the
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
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
template CVertexShader* __fastcall std::__uninitialized_fill_n(CVertexShader*, unsigned int, const CVertexShader&, const std::__false_type&);
