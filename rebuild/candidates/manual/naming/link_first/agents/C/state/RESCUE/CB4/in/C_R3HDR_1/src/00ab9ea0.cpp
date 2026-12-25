// C3DMeshFileBoneChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- four longs, the 3x4 matrix, the name, then the super-chunk base
// Leaf: ?WriteToFile@C3DMeshFileBoneChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9EA0, length 96 bytes.
// Callees: 0x00993EB0 WriteSLONG x4, 0x00994070 WriteMatrix3x4, 0x00995AE0 WriteNullTerminatedString, 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile
// Layout: the shared retail class engine/C3DMeshFileBoneChunk.h (the four indices +0x2C, LocalizationMatrix +0x3C, Name +0x6C, sizeof 0x70).
#include "fable_string.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEMATRIX3X4
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/C3DMeshFileBoneChunk.h"

void C3DMeshFileBoneChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    out.WriteSLONG(BoneIndex);
    out.WriteSLONG(ParentIndex);
    out.WriteSLONG(FirstChildIndex);
    out.WriteSLONG(NextSiblingIndex);
    out.WriteMatrix3x4(LocalizationMatrix);
    out.WriteNullTerminatedString(Name);
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
