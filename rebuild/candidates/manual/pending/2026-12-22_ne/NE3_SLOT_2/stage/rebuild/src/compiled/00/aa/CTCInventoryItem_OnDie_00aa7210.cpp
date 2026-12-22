// C3DMeshFileXTriangleStripChunk::~C3DMeshFileXTriangleStripChunk() -- the compiler-generated destructor: frees StripVertices (+0x10), then ~CChunkedFileChunk
// Leaf: ??1C3DMeshFileXTriangleStripChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA7210.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv): byte-identical to ~C3DAnimFileBoneMaskChunk 0x00A9A7C0 and 0x00AA49B0.
//   FableWin.pdb lists this name once, unplaced; the body sits between ~C3DMeshFileXVertexDataChunk 0x00AA71F0 and the class's own deleting
//   destructor 0x00AA72A0, which inlines it. Ego_r.pdb: CArray<unsigned short> StripVertices, retail +0x10.
// Callees: free 0x00BFEA14, ~CChunkedFileChunk 0x00AA75C0 (tail jump).
// Form: the class type record in Ego_r.pdb and FableWin.pdb flags the destructor compiler-generated (compgen=1), and the retail body stores no
//   vftable, so it is the implicit destructor. Was the propagated label CTCInventoryItem::OnDie.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXTRIANGLESTRIPCHUNK
#include "engine/C3DMeshFileXTriangleStripChunk.h"

// Emission harness (owner 2026-12-19, compiler-generated destructors land in their implicit form); not a retail function.
namespace {   // Fidelity: scaffolding, not retail: makes this file emit the implicit destructor
typedef C3DMeshFileXTriangleStripChunk Emitted;
void EmitDestructor(Emitted* object) { object->Emitted::~Emitted(); }
}
