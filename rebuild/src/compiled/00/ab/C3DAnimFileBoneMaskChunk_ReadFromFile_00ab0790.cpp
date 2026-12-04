// Leaf: ?ReadFromFile@C3DAnimFileBoneMaskChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_C3DANIMFILEBONEMASKCHUNK
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#include "engine/C3DAnimFileBoneMaskChunk.h"
#include "engine/CDataInputStream.h"
void C3DAnimFileBoneMaskChunk::ReadFromFile(CDataInputStream& in, unsigned long, CChunkedFileLoader&)
{
    unsigned long count = in.ReadULONG();
    EnableMask.resize(count, false);
    for (unsigned long index = 0; index < count; ++index)
        EnableMask[index] = in.ReadEBOOL();
}
