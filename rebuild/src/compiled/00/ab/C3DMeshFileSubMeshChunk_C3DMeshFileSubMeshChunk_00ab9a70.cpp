// C3DMeshFileSubMeshChunk::C3DMeshFileSubMeshChunk() -- base chunk "SUBM", default Name, the four hierarchy indices -1
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9A70, length 46 bytes.
// Callees: 0x00AA8360 CChunkedFileSuperChunk ctor, 0x0099E4B0 CCharString::CCharString()
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes and CArray<T> is 0x10 bytes; in retail TLC the base is 0x2c
// (every derived member sits 8 bytes lower, the vtable slots are the same) and CArray<T> is three
// pointers (0x0c: the XUVTangent factory allocates 0x28 bytes for two CArrays behind a 0x10 base).
// The bytes decide, so this file models the retail layout with the PDB member names and says so here
// instead of including the disagreeing header.
// Leaf: ??0C3DMeshFileSubMeshChunk@@QAE@XZ
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#include "fable_string.h"
#include "engine/C3DMeshFileSubMeshChunk.h"

// Member initialisers in declaration order: the Name constructor runs first, then the four -1
// indices are stored from one register (`or eax,-1`).
C3DMeshFileSubMeshChunk::C3DMeshFileSubMeshChunk()
    : CChunkedFileSuperChunk("SUBM"), SubMeshIndex(-1), ParentIndex(-1), FirstChildIndex(-1), NextSiblingIndex(-1)
{
}
