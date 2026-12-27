// CEngineParticleSimulationRenderData::CEngineParticleSimulationRenderData() -- the CBase shell, two default (empty) Win32 vertex buffers and CurrentVB = 0
// Leaf: ??0CEngineParticleSimulationRenderData@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB63A0, length 128 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (for the object and for each buffer). Vtables (rtti-vtables.tsv): 0x012A56BC =
// CEngineParticleSimulationRenderData, 0x0129BA20 = CVertexBufferWin32.
// Shape: the PDB layout (0x70 bytes): vptr, CVertexBufferWin32 VertexBuffers[2] at +4 (0x34 each), long CurrentVB at +0x6C.
// The array is built by an inlined counted loop (`dec eax` on a frame counter, two element pointers stepping 0x34) because
// the buffer has an inline default constructor and no destructor in this TU; each element is the landed
// CVertexBufferWin32() inlined: CBase call, the base init-list zeros and the 1/0 compression params (ebp = 1.0f,
// ebx = 0), the CVertexBufferWin32 vtable store, then PVertexBuffer/Stride cleared in the DERIVED constructor's body (in
// the base body they are scheduled before the vtable store, as in the standalone ctor @ 0x00A8E160). `this` is spilled to the frame (all registers
// busy) and CurrentVB is cleared last from the zero register. The element models are the landed ones (CBase,
// CVertexBufferBase, CVertexCompressionParams); the generated CVertexBufferWin32.h is an opaque 0x30-byte flattening.
#define FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_FULL
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_CTOR_INLINE
#define FABLE_RETAIL_CENGINEPARTICLESIMULATIONRENDERDATA_IMPLICIT_DTOR
#include "engine/CEngineParticleSimulationRenderData.h"

CEngineParticleSimulationRenderData::CEngineParticleSimulationRenderData()
    : CurrentVB(0)
{
}
