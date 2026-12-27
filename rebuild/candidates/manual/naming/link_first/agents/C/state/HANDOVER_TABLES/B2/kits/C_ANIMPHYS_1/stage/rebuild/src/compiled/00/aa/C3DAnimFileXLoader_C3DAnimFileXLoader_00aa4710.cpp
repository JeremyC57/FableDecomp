// C3DAnimFileXLoader::C3DAnimFileXLoader() -- the loader of animation files, which knows two more kinds of chunk: "XSEQ" and "XALO"
// Leaf: ??0C3DAnimFileXLoader@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA4710, 365 bytes; class table 0x0129E1E4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: C3DAnimFileLoader's constructor 0x00A999B0, CChunkedFileChunk's constructor 0x00AA7590 and destructor 0x00AA75C0, RegisterObjectSubChunkType 0x00A98C80,
//   RegisterMovementVectorSubChunkType 0x00A98DC0, RegisterHelpersSubChunkType 0x00A98D20 (each copies the sample chunk with its slot 9), operator delete 0x00BFE9BC, free 0x00BFEA14.
// Unit: 0x00AA46B0 (CreateNewInstance of the "XSEQ" chunk) and the deleting destructors 0x00AA49F0 and 0x00AA4990 stand in this file too; their rows include it. In 0x00AA49F0 the
//   compiler's destructor of the chunk is expanded, which VC7.1 does only in a file that also ends such a chunk by itself, as this constructor does.
// Shape: each sample chunk lives in its own block, so all three share one place on the stack. The returned pointer is a named local of the block: it is released
//   before the sample chunk ends, and its two clearing stores stay.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DANIMFILEXSEQUENCECHUNK
#define FABLE_RETAIL_C3DANIMFILEXALLOCATIONSIZECHUNK
#define FABLE_RETAIL_C3DANIMFILEX_CHUNK_CTORS
#define FABLE_RETAIL_C3DANIMFILEXLOADER_COMPGEN_DTOR
#include "engine/CCountedPointer.h"
#include "engine/C3DAnimFileXLoader.h"
#include "engine/C3DAnimFileXSequenceChunk.h"
#include "engine/C3DAnimFileXAllocationSizeChunk.h"

// 0x00AA46B0: slot 9 of the class table 0x0129E194.
CChunkedFileChunk* C3DAnimFileXSequenceChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DAnimFileXSequenceChunk);
}

// 0x00AA4710
C3DAnimFileXLoader::C3DAnimFileXLoader()
{
    {
        C3DAnimFileXSequenceChunk sample;
        CCountedPointer<CChunkedFileChunk> registered = RegisterObjectSubChunkType(sample);
    }
    {
        C3DAnimFileXSequenceChunk sample;
        CCountedPointer<CChunkedFileChunk> registered = RegisterMovementVectorSubChunkType(sample);
    }
    {
        C3DAnimFileXAllocationSizeChunk sample;
        CCountedPointer<CChunkedFileChunk> registered = RegisterHelpersSubChunkType(sample);
    }
}
