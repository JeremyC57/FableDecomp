// CEngineWaterRenderer::DeleteConstantBuffers() -- uninitialise the two foreground index buffers and the foreground texture vertex buffer
// Leaf: ?DeleteConstantBuffers@CEngineWaterRenderer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6D4B0, length 27 bytes: CIndexBuffer::Uninitialise @ 0x00AC1EE0 on +0x0c and +0x20,
// then a tail jump to CVertexBufferWin32::Uninitialise @ 0x00A63200 on +0x34.
// Name: FableWin.pdb and Ego_r.pdb ?DeleteConstantBuffers@CEngineWaterRenderer@@AAEXXZ (private); the retail symbol map places it here
// (byte and control-flow match). Members: Ego_r.pdb ForegroundIndexBuffers +0x0c, ForegroundTextureIndexBuffers +0x20 (CIndexBuffer),
// ForegroundTextureVertexBuffers +0x34 (CVertexBufferWin32), the offsets the three calls use.
// Link-first B2 (group 3): the row was landed as a free stand-in `_Dest_val` of a made-up pair, whose callees were spelt ??1A@@QAE@XZ /
// ??1B@@QAE@XZ, stand-ins bound at two targets each (0x00AC1EE0 / 0x0099EAE0, 0x00A63200 / 0x0099B510). It is now the PDB member, and
// its calls name the Uninitialise members the landed rows 0x00AC1EE0 / 0x00A63200 define.
// Home (rule 3, body in a guarded header opt-in + address-of helper): retail expands this body inline in ~CEngineWaterRenderer
// 0x00B71880 (same TU) and keeps this out-of-line copy. The body is the header opt-in
// FABLE_RETAIL_CENGINEWATERRENDERER_DELETECONSTANTBUFFERS_INLINE, which the destructor row uses too; this row emits it as a pick-any COMDAT.
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_CENGINEWATERRENDERER_DELETECONSTANTBUFFERS_INLINE
#include "engine/CEngineWaterRenderer.h"

namespace {   // Fidelity: scaffolding, not retail (names the private inline member as a template argument of an explicit instantiation,
              // where access is not checked, so the row emits its pick-any COMDAT; never called; EXTRA_RULES 2026-11-20 private-member form)
typedef void (CEngineWaterRenderer::*DeleteConstantBuffersPtr)();
template<DeleteConstantBuffersPtr F> struct CAddressOfDeleteConstantBuffers { static DeleteConstantBuffersPtr Get() { return F; } };
template struct CAddressOfDeleteConstantBuffers<&CEngineWaterRenderer::DeleteConstantBuffers>;
}
