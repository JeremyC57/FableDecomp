// CIndexBuffer::~CIndexBuffer() -- destroy an engine index buffer: own vtable, Uninitialise() (release the Direct3D index buffer), then the CMovableResource base's vtable
// Leaf: ??1CIndexBuffer@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B564E0, 22 bytes, __fastcall, `ret`.
// Identity: FableWin.pdb ??1CIndexBuffer@@UAE@XZ. The first vtable store 0x0129EF2C is RTTI CIndexBuffer, the final one
//   0x0129B860 RTTI CMovableResource (rtti-vtables.tsv). Its only caller is the scalar deleting destructor 0x00BF34B0
//   (vtable 0x012A81B8, CEngineDynamic3DResource<CIndexBuffer,3>). Label correction: the catalog's
//   "~CActionParamCCountedPointer<NUISystem::CComponent>" is propagated.
// Callees: CIndexBuffer::Uninitialise() @ 0x00AC1EE0 (FableWin.pdb ?Uninitialise@CIndexBuffer@@QAEXXZ: release
//   PD3DIndexBuffer through its vtable slot 2 and clear it; the catalog's "CVolume::ReleaseVolume" is propagated).
// Shape: the destructor is written in the class (engine/CIndexBuffer.h), as retail has it: 0x00B621A0 (~CEngineSkyRenderer) holds it expanded for its
//   index buffers. The function here is the compiler's out-of-line copy of it, a pick-any COMDAT.
#define FABLE_RETAIL_CINDEXBUFFER
#include "engine/CIndexBuffer.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the class's inline destructor out of line. File-local; never called.
void EmitCIndexBuffer()
{
    CIndexBuffer buffer;
}
}
