#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
// Leaf: ?ReadFromFile@C3DMeshFileXTriangleStripChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXTRIANGLESTRIPCHUNK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileXTriangleStripChunk.h"
namespace std { template<> void vector<unsigned short>::resize(unsigned int,const unsigned short&); }

void C3DMeshFileXTriangleStripChunk::ReadFromFile(CDataInputStream& input,unsigned long,CChunkedFileLoader&) {
    unsigned long count=input.ReadULONG();
    StripVertices.resize(count,0);
    input.Read(StripVertices.GetAsCArray(),StripVertices.size()*sizeof(unsigned short));
}