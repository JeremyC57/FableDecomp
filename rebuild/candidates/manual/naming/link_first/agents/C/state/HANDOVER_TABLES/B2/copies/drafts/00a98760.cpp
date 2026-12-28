// N3DPrimitive::CVertexShaderInputStatic::`scalar deleting destructor'(unsigned int flags) -- vtable slot 0: the inlined destructor chain (free the D3D declaration array, destroy and free the stream-info array, CBaseClass destructor), then operator delete when bit 0 of flags is set
// Leaf: ??_GCVertexShaderInputStatic
// Grade: RELOCATION_MATCH -- no novtable, no explicit destructors: the implicit destructors (no vtable stores) are
//   inlined into the ??_G because the TU uses the destructor before the constructor; the tag is homed in the live flags slot through the
//   real-body range destroy
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A98760, 80 bytes (`ret 4`).
// Identity: slot 0 of vtable 0x0129DFB8 = N3DPrimitive::CVertexShaderInputStatic (rtti-vtables.tsv); the twin
// 0x00A987B0 is the same body for the sibling class. The catalog label "Image8::ReleaseAll" is propagated.
// Callees: free 0x00BFEA14 twice, the CStreamInfo range destroy 0x00A5E900 (`__fastcall` first/last, the iterator tag by
// reference, homed in the flags argument slot: `lea eax,[esp+8]`), CBaseClass::~CBaseClass 0x0099A2E0 (stores the
// CBaseClass vtable 0x01231710), operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CVertexShaderInput with the retail 12-byte CArray: DataStreams +0x04, D3DDeclaration +0x10 (retail
// size 0x1c); now engine/CVertexShaderInput.h. Model: the landed destructor 0x00A98640 (same members, same release order) with a
// virtual destructor so VC emits this `??_G`.
// Shape: members destroyed in reverse order, no vtable store of this class or of CVertexShaderInput: both keep VC7.1's
//   implicit destructor (which stores no vtable), and the TU uses the destructor before the constructor (the harness) so the implicit
//   destructor is inlined into the ??_G; the out-of-line base destructor as a plain call, `delete this` behind
//   `test byte ptr [esp+8],1`.
// Port (wrong-copies work, 2026-12-28): the local class models are gone; engine/CVertexShaderInput.h supplies the input class, its arrays and the range destroy 0x00A5E900.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL            // range destroy 0x00A5E900 in sight
#define FABLE_RETAIL_D3DVERTEXELEMENT9
#include "engine/CVertexShaderInput.h"          // ctor 0x00AB3B10, implicit destructor
namespace N3DPrimitive {
class CVertexShaderInputStatic : public CVertexShaderInput {   // implicit destructor
public:
    CVertexShaderInputStatic();
};
}

// The real constructor is 0x00AB3B10 (base) + Initialise; defining one here makes VC emit the vtable and with it
// the `??_G` under test.
// Fidelity: scaffolding, not retail
// Emission harness (the form of 0x00A5E650); not a retail function. It defines the implicit destructor before the
// deleting destructor, which then has it expanded.
namespace {
template <class T>
struct CImplicitDestructorEmission {
    static void Destroy(T* object) { object->T::~T(); }
};
template struct CImplicitDestructorEmission<N3DPrimitive::CVertexShaderInputStatic >;
}
N3DPrimitive::CVertexShaderInputStatic::CVertexShaderInputStatic()
{
}