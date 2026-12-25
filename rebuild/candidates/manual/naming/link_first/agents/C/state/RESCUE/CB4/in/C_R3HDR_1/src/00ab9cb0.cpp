// C3DMeshFileTransformationChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- the 3x4 matrix, then the super-chunk base
// Leaf: ?WriteToFile@C3DMeshFileTransformationChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9CB0, length 48 bytes.
// Callees: 0x00994070 WriteMatrix3x4, 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile
// Layout: the shared retail class engine/C3DMeshFileTransformationChunk.h (Transform +0x2C, sizeof 0x5C).
#include "fable_string.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEMATRIX3X4
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILETRANSFORMATIONCHUNK
#include "engine/C3DMeshFileTransformationChunk.h"

void C3DMeshFileTransformationChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    out.WriteMatrix3x4(Transform);
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
