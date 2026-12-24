// C3DMeshFileXAnimatedPrimitiveChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- bones per block, bones per vertex, then the super-chunk base
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA4CA0, length 48 bytes.
// Leaf: ?WriteToFile@C3DMeshFileXAnimatedPrimitiveChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Callees: 0x00993EA0 WriteULONG x2, 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEXANIMATEDPRIMITIVECHUNK
#include "engine/C3DMeshFileXAnimatedPrimitiveChunk.h"
#include "engine/CDataOutputStream.h"

void C3DMeshFileXAnimatedPrimitiveChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    out.WriteULONG(BonesPerBlock);
    out.WriteULONG(BonesPerVertex);
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
