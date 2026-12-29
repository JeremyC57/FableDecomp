// CChunkedFileSuperChunk::CountSubChunksOfType(const char*) const -- counts the known (not unknown-type) sub-chunks whose four-character code equals the given type
// Leaf: ?CountSubChunksOfType@CChunkedFileSuperChunk@@QBEKPBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA7EA0, 147 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Callees: each chunk's virtual IsUnknownType (slot 4), operator delete 0x00BFE9BC, the count block's delete function. strcmp is the VC7.1 intrinsic.
// Shape: every element is taken by value into a counted pointer (the copy raises the count, the inline destructor lowers it and deletes at zero);
//   the end of the array is read again in every round because the body calls out.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILECHUNK_GETCHUNKTYPE
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_SUBCHUNKS_TYPED
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER                    // declares CountSubChunksOfType
#include <string.h>
#pragma intrinsic(strcmp)
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CChunkedFileChunk.h"
#include "engine/CChunkedFileSuperChunk.h"

unsigned long CChunkedFileSuperChunk::CountSubChunksOfType(const char* type) const
{
    unsigned long count = 0;
    for (CArray<CCountedPointer<CChunkedFileChunk> >::const_iterator it = SubChunks.begin(); it != SubChunks.end(); ++it) {
        CCountedPointer<CChunkedFileChunk> chunk = *it;
        if (!chunk->IsUnknownType() && strcmp(type, chunk->GetChunkType()) == 0)
            ++count;
    }
    return count;
}
