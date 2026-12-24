// C3DMeshFileXUVTangentChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&): read the U and V tangent arrays
// Leaf: ?ReadFromFile@C3DMeshFileXUVTangentChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Name: Ego_r.pdb and FableWin.pdb; slot 7 of the class table 0x0129E3C0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA6A60, 528 bytes.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<C3DVector>::resize(n, const C3DVector&) 0x0075C040.
// Shape: an unused version word, then the tangent count; both arrays are resized with an uninitialised C3DVector as the fill value, then each
//   array is read in one block into GetAsCArray() (the array object itself when it is empty).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_C3DMESHFILEXUVTANGENTCHUNK
#include "fable_string.h"
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileXUVTangentChunk.h"

void C3DMeshFileXUVTangentChunk::ReadFromFile(CDataInputStream& in, unsigned long, CChunkedFileLoader&)
{
    in.ReadType<unsigned long>();
    unsigned long count = in.ReadType<unsigned long>();
    UTangents.resize(count, C3DVector());
    VTangents.resize(count, C3DVector());
    in.Read(UTangents.GetAsCArray(), UTangents.size() * sizeof(C3DVector));
    in.Read(VTangents.GetAsCArray(), VTangents.size() * sizeof(C3DVector));
}
