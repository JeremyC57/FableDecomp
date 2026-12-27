// CEngineDynamic3DResource<CVertexBufferWin32,3>::CEngineDynamic3DResource() -- an empty Win32 vertex buffer (no D3D buffer, zero length/type/stride, unit compression scale, zero bias) that is not yet linked into the resource pool
// Leaf: ??0?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF3250, 64 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x012A81A0, whose RTTI type descriptor is .?AV?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@
//   (bases CVertexBufferWin32, CVertexBufferBase, CBaseClassNonCopyable, CBaseClass); FableWin.pdb
//   ??0?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@QAE@XZ. The catalog label "CDataInputStream" is propagated.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Layout (Ego_r.pdb): CVertexBufferWin32 0x34 {PVertexBuffer +4, Length +8, Type +0x0C, Stride +0x10, CompressionParams
//   +0x14 (scale XYZW = 1, bias XYZW = 0)}, Key unsigned long[3] +0x34 (left uninitialised), PoolNext +0x40 (0x44 bytes).
// Shape: the inline CVertexBufferWin32 / CVertexBufferBase / CVertexCompressionParams constructors (the landed
//   0x00BB63A0 element model) and PoolNext(0); every intermediate vptr store is dead, so the template's own vtable is
//   stored last.
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_FINDNODE_INDEX
#define FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_INLINES
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_GETBUFFER_OWNER_PASS32
#include "engine/CVertexBufferWin32.h"
#include "engine/EVertexType.h"
#include "engine/CEngineVertexBufferPool.h"

namespace {
void* MakeOne() { return new CEngineDynamic3DResource<CVertexBufferWin32,3>; }   // Fidelity: scaffolding, not retail; makes the unit write the constructor
}
