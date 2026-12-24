// CMirroredTextureHighlightsChunk::CreateNewInstance() const -- Construct a new chunk and pass it through the original initialization hook.
// Leaf: ?CreateNewInstance@CMirroredTextureHighlightsChunk@@UBEPAVCChunkedFileChunk@@XZ
// Identity: own vtable129e0e0 slot9 and exact PDB const virtual method. Literal MTEH, protected base constructor00aa7590 and virtual InitNewInstance slot10.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC4FE0.
// Copies: the class of the shared header has its constructor and destructor inline, as retail's header had: all three PDBs take the class's other functions from
//   lib_mirrored_texture_highlights_chunk.obj, but these two from lib_3d_mesh_file.obj. This object holds the destructor 0x00A9D330 and the deleting destructor
//   0x00A9D360 as pick-any COMDATs; those two rows are thin rows of it.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CMIRROREDTEXTUREHIGHLIGHTSCHUNK
#include "engine/CMirroredTextureHighlightsChunk.h"

namespace {
// Fidelity: scaffolding, not retail. The compiler sees the destructor's body here before it writes the deleting destructor (slot 0) out, and
// then expands it there, as in retail's 0x00A9D360. File-local, never called.
void DestroyOne(CMirroredTextureHighlightsChunk* p) { p->CMirroredTextureHighlightsChunk::~CMirroredTextureHighlightsChunk(); }
}

CChunkedFileChunk* CMirroredTextureHighlightsChunk::CreateNewInstance() const
{
    return InitNewInstance(new CMirroredTextureHighlightsChunk);
}
