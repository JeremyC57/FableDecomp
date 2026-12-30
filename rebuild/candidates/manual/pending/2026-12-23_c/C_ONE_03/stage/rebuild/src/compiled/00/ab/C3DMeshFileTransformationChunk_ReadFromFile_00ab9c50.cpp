// Leaf: ?ReadFromFile@C3DMeshFileTransformationChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// C3DMeshFileTransformationChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the matrix, pass the remaining chunk bytes to the super-chunk reader
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9C50, length 96 bytes.
// Callees: vslot +0x08 CDataInputStream::GetPosition x2, 0x00995340 CDataInputStream::ReadMatrix3x4 (by value), 0x00AA8830 CChunkedFileSuperChunk::ReadFromFile
// ReadMatrix3x4 returns through a 0x30-byte hidden temporary that is copied into Transform (rep movsd);
// the start position local is homed in the dead `in` argument slot once `in` lives in ebx.
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// C3DMeshFileChunk base is 0x34 bytes and CArray<T> is 0x10 bytes; in retail TLC the base is 0x2c
// (every derived member sits 8 bytes lower, the vtable slots are the same) and CArray<T> is three
// pointers (0x0c: the XUVTangent factory allocates 0x28 bytes for two CArrays behind a 0x10 base).
// The bytes decide, so this file models the retail layout with the PDB member names and says so here
// instead of including the disagreeing header.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DMESHFILETRANSFORMATIONCHUNK
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READMATRIX3X4
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileTransformationChunk.h"

void C3DMeshFileTransformationChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long startPosition = in.GetPosition();
    Transform = in.ReadMatrix3x4();
    unsigned long bytesRead = in.GetPosition() - startPosition;
    CChunkedFileSuperChunk::ReadFromFile(in, chunkSize - bytesRead, loader);
}
