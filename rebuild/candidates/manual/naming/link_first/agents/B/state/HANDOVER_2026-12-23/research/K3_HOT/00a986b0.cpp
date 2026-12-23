// CVertexShaderInputAnimated::CVertexShaderInputAnimated() -- base CVertexShaderInput() then this class's vtable
// Leaf: ??0CVertexShaderInputAnimated@N3DPrimitive@@QAE@XZ
// Name fix (NF380): the base at 0x00AB3B10 is CVertexShaderInput (retail RTTI base list (ghidra_out/rtti_bases.tsv) and the FableWin (debug) caller agree; was CAIStateGroup_HoverHornetQueen, whose own ctor is 0x0090310E).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A986B0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CVertexShaderInput::CVertexShaderInput ; mov dword ptr [esi],offset CVertexShaderInputAnimated::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00AB3B10 runs, then the compiler stores this class's vtable (0x0129DFB0
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL            // 0x00A5E900
#define FABLE_RETAIL_CVERTEXSHADERINPUTANIMATED_CTOR_DECL
#include "engine/N3DPrimitive_CVertexShaderInputAnimated.h"
// Fidelity: scaffolding, not retail. With it the copy of the deleting destructor in this object has the inlined body of its home.
namespace { void DestroyLocalInput() { N3DPrimitive::CVertexShaderInputAnimated input; } }
N3DPrimitive::CVertexShaderInputAnimated::CVertexShaderInputAnimated()
{
}
