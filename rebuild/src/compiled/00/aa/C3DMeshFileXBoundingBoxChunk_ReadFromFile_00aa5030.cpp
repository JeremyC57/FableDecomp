// C3DMeshFileXBoundingBoxChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the bounding box centre and diagonal
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA5030, length 544 bytes (virtual, chunk reader slot).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the inlined stream Read's slow path).
// Shape: six inlined 4-byte stream Reads (64-bit position range check, chunk fast path, overflow reader)
// through CDataInputStream::ReadFloat() (FableWin ?ReadFloat@CDataInputStream@@QAEMXZ, inline); each helper local lives in the dead stream-argument slot and is
// copied to the member as a dword. The last member store is duplicated into both exits of the sixth Read.
// Same shape as the landed sibling C3DMeshFileXBoundingSphereChunk::ReadFromFile @ 0x00AA4E40.
// Layout: Center +0x10/+0x14/+0x18, Diagonal +0x1C/+0x20/+0x24 behind the 0x10 CChunkedFileChunk base
// (PDB header engine/C3DMeshFileXBoundingBoxChunk.h); stream fields from engine/CDataInputStream.h.
// Leaf: ?ReadFromFile@C3DMeshFileXBoundingBoxChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?ReadFromFile@C3DMeshFileXBoundingBoxChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
//   (vftable 0x0129E2FC slot 7, retail RTTI .?AVC3DMeshFileXBoundingBoxChunk@@; Ego_r + FableWin name sets), the virtual of
//   engine/C3DMeshFileXBoundingBoxChunk.h under FABLE_RETAIL_C3DMESHFILEXBOUNDINGBOXCHUNK; the stream reads are the inline
//   CDataInputStream::Read of engine/CDataInputStream.h (FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION, the IsValidPosition form the
//   row modelled). Was the row-local subclass C3DMeshFileXBoundingBoxChunkMethods over the friend helper CInputStreamAccess.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXBOUNDINGBOXCHUNK
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileXBoundingBoxChunk.h"

void C3DMeshFileXBoundingBoxChunk::ReadFromFile(CDataInputStream& input, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    Center.X = input.ReadFloat();
    Center.Y = input.ReadFloat();
    Center.Z = input.ReadFloat();
    Diagonal.X = input.ReadFloat();
    Diagonal.Y = input.ReadFloat();
    Diagonal.Z = input.ReadFloat();
}
