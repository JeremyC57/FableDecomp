// N3DPrimitive::CVertexShaderInputStatic::~CVertexShaderInputStatic() -- implicit: free the D3D declaration array, destroy and free the array of streams, ~CBaseClass
// Leaf: ??1CVertexShaderInputStatic@N3DPrimitive@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A98640, 62 bytes.
// The other members of the pair, each a pick-any copy of this unit: 0x00A98680 0x00A986B0 (animated, constructors), 0x00A986D0 (animated,
//   destructor), 0x00A98710 0x00A98740 (static, constructors), 0x00A98760 0x00A987B0 (scalar deleting destructors).
// Callees: free 0x00BFEA14, __destroy_aux 0x00A5E900, ~CBaseClass 0x0099A2E0, CVertexShaderInput 0x00AB3B10, Initialise 0x00A90560 / 0x00A90630.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_N3DPRIMITIVE_INPUTS_ONE
#include "engine/CVertexShaderInput.h"
// Fidelity: scaffolding, not retail: makes the compiler write the pick-any constructors and destructors of this pair; internal to this TU, never called.
namespace { void MakeInputs()
{
    N3DPrimitive::CVertexShaderInputAnimated animated_flags(0, false);
    N3DPrimitive::CVertexShaderInputAnimated animated;
    N3DPrimitive::CVertexShaderInputStatic static_flags(0, false);
    N3DPrimitive::CVertexShaderInputStatic static_input;
} }
