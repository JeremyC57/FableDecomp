// 00aa8830 CChunkedFileSuperChunk::ReadFromFile
#define FABLE_RETAIL_CCHUNKEDFILECHUNK_GETCHUNKTYPE
// Flags: /GS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
// Leaf: ?ReadFromFile@CChunkedFileSuperChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_ADDSUBCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_SUBCHUNKS_TYPED
#define FABLE_RETAIL_CCHUNKEDFILERAWDATACHUNK
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_REMOVEALLSUBCHUNKS
#include "engine/CDataInputStream.h"
#include "engine/CChunkedFileSuperChunk.h"
#include "engine/CChunkedFileLoader.h"
#include "engine/CChunkedFileRawDataChunk.h"

void __cdecl operator delete[](void*);
// One unit for the functions of lib_chunked_file.cpp that expand each other, in the order of their addresses in Fable.exe.
// 0x00AA7590
CChunkedFileChunk::CChunkedFileChunk(const char* chunktype) : Parent(0)
{
    memset(ChunkType, 0, sizeof(ChunkType));
    memcpy(ChunkType, chunktype, 4);
}

// 0x00AA75C0
CChunkedFileChunk::~CChunkedFileChunk()
{
}

// 0x00AA76D0
CChunkedFileRawDataChunk::CChunkedFileRawDataChunk(const char* chunktype)
    : CChunkedFileChunk(chunktype), Data(0), ByteSize(0)
{
}

// 0x00AA7710
CChunkedFileRawDataChunk::~CChunkedFileRawDataChunk()
{
    delete[] Data;
}

// 0x00AA7850, slot 9 of the class table 0x0129E4B8: a new raw data chunk of the same chunk type.
CChunkedFileChunk* CChunkedFileRawDataChunk::CreateNewInstance() const
{
    return new CChunkedFileRawDataChunk(GetChunkType());
}

// FindRegisteredSubChunkType (NF538): declared by engine/CChunkedFileSuperChunk.h and called out of line; its body is the landed row
// 0x00AA7950 (retail's same TU), which now defines ?FindRegisteredSubChunkType@CChunkedFileSuperChunk@@ABEPBVCChunkedFileChunk@@PBD@Z.
// This TU no longer carries a second (strong) definition of it.

// 0x00AA8360
CChunkedFileSuperChunk::CChunkedFileSuperChunk(const char* chunktype)
    : CChunkedFileChunk(chunktype), CurrentChunkIndex(0)
{
}

// 0x00AA83B0: an empty super chunk of the same chunk type; the sub-chunks and registered types of the source are not copied
CChunkedFileSuperChunk::CChunkedFileSuperChunk(const CChunkedFileSuperChunk& other)
    : CChunkedFileChunk(other.GetChunkType())
{
}

// 0x00AA8490
CChunkedFileSuperChunk::~CChunkedFileSuperChunk()
{
    RemoveAllSubChunks(); new (&SubChunks) CArray<CCountedPointer<CChunkedFileChunk> >;
}

void CChunkedFileSuperChunk::AddSubChunk(const CCountedPointer<CChunkedFileChunk>& subchunk)
{
    subchunk->SetParent(this);
    SubChunks.push_back(subchunk);
}

void CChunkedFileSuperChunk::ReadFromFile(CDataInputStream& is, unsigned long bytes, CChunkedFileLoader& loader)
{
    unsigned long bytes_read = 0;
    while (bytes_read < bytes) {
        char chunktype[5] = {0};
        is.Read(chunktype, 4);
        chunktype[4] = 0;
        unsigned long chunksize = is.ReadULONG();
        bytes_read += 8;
        long oldpos = is.GetPosition();
        const CChunkedFileChunk* clonable_chunk = FindRegisteredSubChunkType(chunktype);
        if (clonable_chunk) {
            CCountedPointer<CChunkedFileChunk> new_chunk(clonable_chunk->CreateNewInstance());
            new_chunk->ReadFromFile(is, chunksize, loader);
            long chunksize_read = is.GetPosition() - oldpos;
            AddSubChunk(new_chunk);
        } else if (loader.GetReadUnknownChunkTypes()) {
            CCountedPointer<CChunkedFileChunk> new_chunk(new CChunkedFileRawDataChunk(chunktype));
            new_chunk->ReadFromFile(is, chunksize, loader);
            AddSubChunk(new_chunk);
        }
        is.SetPosition(oldpos + chunksize);
        bytes_read += chunksize;
    }
}