// C3DAnimFileMovementVectorChunk::HasMovementTrack() const -- is there an "ASEQ" (sequence) sub-chunk, the movement track?
// Leaf: ?HasMovementTrack@C3DAnimFileMovementVectorChunk@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AAE920, 80 bytes. Callees: CChunkedFileSuperChunk::FindFirstSubChunkOfType const @ 0x00AA7F40,
//   operator delete @ 0x00BFE9BC (the temporary counted pointer's release). Literal @ 0x0129E7B4: the sequence chunk's type string (the
//   one its constructor @ 0x00AAF730 passes); GetMovementTrack returns that C3DAnimFileSequenceChunk.
// FindFirstSubChunkOfType returns a counted pointer by value; the object pointer is tested while the temporary is alive, then the
//   temporary's count block is released (CCountedPointer's inline destructor). A bool result (`mov al,bl`).
// Header port (NF550, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local chunk models replaced by the shared
//   engine/C3DAnimFileMovementVectorChunk.h (retail branch, with the switches of the landed sibling 0x00AAEA90), whose class declares this
//   member. Defined on the real class in the Ego_r.pdb / FableWin.pdb spelling ?HasMovementTrack@C3DAnimFileMovementVectorChunk@@QBE_NXZ,
//   which the table already binds to this address (witness 0x00A4FE60, whose body calls vector_chunk->HasMovementTrack()). Was
//   ?HasSequences@C3DAnimFileRootChunk@@QBE_NXZ (in no PDB set).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DANIMFILEMOVEMENTVECTORCHUNK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DAnimFileMovementVectorChunk.h"

bool C3DAnimFileMovementVectorChunk::HasMovementTrack() const
{
    return FindFirstSubChunkOfType("ASEQ").Data != 0;
}
