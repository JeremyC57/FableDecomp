// CChunkedFileSuperChunk::RemoveSubChunksOfType detaches each child with the requested type.
// Leaf: ?RemoveSubChunksOfType@CChunkedFileSuperChunk@@QAEXPBD@Z
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_CCHUNKEDFILECHUNK_GETCHUNKTYPE
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_SUBCHUNKS_TYPED
#include "engine/CChunkedFileSuperChunk.h"

#include <string.h>

void CChunkedFileSuperChunk::RemoveSubChunksOfType(const char* type)
{
    for (unsigned long i=0; i<SubChunks.size(); ++i) {
        CChunkedFileChunk* chunk=SubChunks[i].Get();
        if (strcmp(type,chunk->GetChunkType())==0) {
            chunk->SetParent(0);
            SubChunks.erase(SubChunks.begin()+i);
            --i;
        }
    }
}
