// Leaf: ?ReadFromFile@C3DMeshFileXVertexDataChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXVERTEXDATACHUNK
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CVERTEXCOMPRESSIONPARAMS
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileXVertexDataChunk.h"
namespace std { template<> void vector<char>::resize(unsigned int, const char&); }
void FABLE_FASTCALL ReadFromFile(CVertexCompressionParams&, CDataInputStream&);
void C3DMeshFileXVertexDataChunk::ReadFromFile(CDataInputStream& input, unsigned long, CChunkedFileLoader&)
{
    unsigned long version = input.ReadULONG();
    FormatID = input.ReadULONG();
    VertexCount = input.ReadULONG();
    VertexSize = input.ReadULONG();
    InitFlags = input.ReadULONG();
    if (version >= 2) ::ReadFromFile(VBCParams, input);
    long bytes = VertexCount * VertexSize;
    VertexData.resize(bytes, 0);
    input.Read(VertexData.GetAsCArray(), bytes);
}