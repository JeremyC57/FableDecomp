// C3DMeshFileXBoundingBoxChunk::CreateNewInstance() const -- registers `new C3DMeshFileXBoundingBoxChunk` (inline ctor: CChunkedFileChunk("XBDB") + six zero floats, 0x28 bytes) through slot 10 InitNewInstance
// Leaf: ?CreateNewInstance@C3DMeshFileXBoundingBoxChunk@@UBEPAVCChunkedFileChunk@@XZ
// Identity (P4A_E3E): slot 9 of C3DMeshFileXBoundingBoxChunk's vftable 0x0129E2FC; the Ego_r.pdb and FableWin.pdb name sets (a public const virtual: the
//   prototype chunk creates its sibling). Was the made-up ?CreateNewInstance@C3DMeshFileXBoundingBoxChunkFactory@@... on a factory stand-in whose slot-10
//   RegisterNewChunk is the chunk's own protected virtual InitNewInstance. The bases are the shared retail engine/CChunkedFileChunk.h /
//   engine/CChunkedFileSuperChunk.h (their vftable names every slot); the class is the shared engine/C3DMeshFileXBoundingBoxChunk.h retail branch (its
//   inline constructor is retail's); the row-local C3DMeshFileXBoundingBoxChunkRetail model is gone (the P4A_E3D 0x00AA4B00 pattern).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA5250, length 96 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AA7590 CChunkedFileChunk ctor, vslot +0x28 RegisterNewChunk
//
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CChunkedFileSuperChunk.h"
#define FABLE_RETAIL_C3DMESHFILEXBOUNDINGBOXCHUNK
#include "engine/C3DMeshFileXBoundingBoxChunk.h"   // the retail branch: the polymorphic class, inline constructor ("XBDB"), the PDB virtuals

CChunkedFileChunk* C3DMeshFileXBoundingBoxChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileXBoundingBoxChunk);
}
