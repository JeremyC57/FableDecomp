// C3DMeshFileMapChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- index, two strings, then the super-chunk base
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABFF70, length 64 bytes.
// Leaf: ?WriteToFile@C3DMeshFileMapChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Callees: 0x00993EB0 WriteSLONG, 0x00995AE0 WriteNullTerminatedString x2, 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK
#include "engine/C3DMeshFileMapChunk.h"
#include "engine/CDataOutputStream.h"

void C3DMeshFileMapChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    out.WriteSLONG(MapType);
    out.WriteNullTerminatedString(MapDescription);
    out.WriteNullTerminatedString(Filename);
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
