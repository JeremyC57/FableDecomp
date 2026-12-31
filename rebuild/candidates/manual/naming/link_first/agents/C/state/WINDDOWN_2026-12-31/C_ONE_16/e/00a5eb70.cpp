// CVertexShaderInput::~CVertexShaderInput() -- implicit: free the Direct3D declaration, destroy and free the streams, then the base class
// Leaf: ??1CVertexShaderInput@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5EB70, 103 bytes.
// Callees: free 0x00BFEA14, __destroy_aux 0x00A5E900, ~CBaseClass 0x0099A2E0.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CVertexShaderInput.h"
// Fidelity: scaffolding, not retail: makes the compiler write the pick-any destructor; internal to this TU, never called.
namespace { void MakeInputs() { CVertexShaderInput inputs[2]; } }
