// C3DMeshFileXVertexDataChunk::~C3DMeshFileXVertexDataChunk() -- the compiler-generated destructor: frees VertexData (+0x40), then ~CChunkedFileChunk
// Leaf: ??1C3DMeshFileXVertexDataChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA71F0.
// Identity: Ego_r.pdb layout (CArray<char> VertexData, retail +0x40); the class's own deleting destructor 0x00AA7250 (vftable 0x0129E33C slot 0) inlines
//   the same body.
// Callees: free 0x00BFEA14, ~CChunkedFileChunk 0x00AA75C0 (tail jump).
// Form: the class type record in Ego_r.pdb and FableWin.pdb flags the destructor compiler-generated (compgen=1), and the retail body stores no
//   vftable, so it is the implicit destructor. Was the propagated label CTCInventoryItem::OnDie.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXVERTEXDATACHUNK
#include "engine/C3DMeshFileXVertexDataChunk.h"

// Emission harness (owner 2026-12-19, compiler-generated destructors land in their implicit form); not a retail function.
namespace {   // Fidelity: scaffolding, not retail: makes this file emit the implicit destructor
typedef C3DMeshFileXVertexDataChunk Emitted;
void EmitDestructor(Emitted* object) { object->Emitted::~Emitted(); }
}
