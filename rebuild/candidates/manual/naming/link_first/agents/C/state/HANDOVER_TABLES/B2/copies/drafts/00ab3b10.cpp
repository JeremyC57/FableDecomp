// CVertexShaderInput::CVertexShaderInput() -- default constructor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB3B10, length 38 bytes.
// Manifest label "CAIStateGroup_HoverHornetQueen" is propagated; the vtable stored, 0x0129EA08, is
// CVertexShaderInput (rtti-vtables.tsv). Callee: CBaseClass::CBaseClass @ 0x0099A2D0.
//
// Shape: base ctor, own vtable, then the six pointers of DataStreams and D3DDeclaration at +4..+0x18 zeroed from one
// cleared register (the `xor` is hoisted above the vtable store). The two CArray members are
// those of engine/CVertexShaderInput.h; their inline constructors keep the vtable store ahead of the zero stores.
// Port (wrong-copies work, 2026-12-28): the local class models are gone; engine/CVertexShaderInput.h supplies the input class, its arrays and the range destroy 0x00A5E900.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL          // range destroy 0x00A5E900
#include "engine/CVertexShaderInput.h"          // implicit destructor
CVertexShaderInput::CVertexShaderInput()
{
}
