// CChunkedFileSuperChunk::RemoveSubChunk detaches and erases the matching counted child.
// Leaf: ?RemoveSubChunk@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_SUBCHUNKS_TYPED
#include "engine/CChunkedFileSuperChunk.h"

void CChunkedFileSuperChunk::RemoveSubChunk(const CCountedPointer<CChunkedFileChunk>& chunk)
{
    CArray<CCountedPointer<CChunkedFileChunk> >::iterator it = SubChunks.begin();
    for (; it != SubChunks.end(); ++it) {
        if (it->Get() == chunk.Get()) {
            it->Get()->SetParent(0);
            SubChunks.erase(it);
            return;
        }
    }
}
