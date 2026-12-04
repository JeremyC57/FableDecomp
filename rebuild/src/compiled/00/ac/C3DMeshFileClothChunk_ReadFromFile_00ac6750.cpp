// Leaf: ?ReadFromFile@C3DMeshFileClothChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILECLOTHCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/CDataInputStream.h"
#include "engine/C3DMeshFileClothChunk.h"
namespace std { template<> void vector<char>::resize(unsigned int, const char&); }

void C3DMeshFileClothChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long start = in.GetPosition();
    in.ReadULONG();
    Name = in.ReadNullTerminatedString();
    MaterialIndex = in.ReadSLONG();
    ParticleCode = in.ReadNullTerminatedString();
    if (in.ReadEBOOL()) {
        unsigned long size = in.ReadULONG();
        CompiledCode.resize(size, 0);
        in.Read(CompiledCode.GetAsCArray(), size);
    }
    unsigned long headerSize = in.GetPosition()-start;
    CChunkedFileSuperChunk::ReadFromFile(in, chunkSize-headerSize, loader);
}