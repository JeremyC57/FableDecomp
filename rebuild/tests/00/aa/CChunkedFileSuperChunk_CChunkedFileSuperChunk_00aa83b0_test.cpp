// Behaviour test for 0x00AA83B0, CChunkedFileSuperChunk::CChunkedFileSuperChunk(const CChunkedFileSuperChunk&). It links the row's object.
// The copy has the type of the source and nothing else of it: no parent and two empty arrays; the search index is not written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@12=??0CChunkedFileSuperChunk@@AAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:_Table=??_7CChunkedFileSuperChunk@@6B@")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseConstruct@4")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkDescription@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCChunkedFileChunk@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteToFile@CChunkedFileRawDataChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadFromFile@CChunkedFileRawDataChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileRawDataChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCChunkedFileRawDataChunk@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteToFile@CChunkedFileSuperChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCChunkedFileSuperChunk@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?RemoveAllSubChunks@CChunkedFileSuperChunk@@QAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FindRegisteredSubChunkType@CChunkedFileSuperChunk@@ABEPBVCChunkedFileChunk@@PBD@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Chunk { const void* Table; char Type[5]; char Pad[3]; void* Parent; unsigned long Rest[8]; };   // Rest: +0x10, the members of the derived class
typedef char ChunkLayout[sizeof(Chunk) == 0x30 ? 1 : -1];
extern "C" Chunk* __fastcall Construct(Chunk* chunk, int, const Chunk* source);
extern "C" const void* const Table[];

static Chunk* g_base;
static int g_bases;
extern "C" void* __fastcall BaseConstruct(Chunk* chunk) { g_base = chunk; ++g_bases; return chunk; }

int main()
{
    static const char texts[4][9] = { "VERTEX", "AOBJ", "A\0BCDEF", "\0\0\0\0abc" };   // four characters are taken, whatever they are
    for (int i = 0; i < 4; ++i) {
        Chunk chunk, before, source, same;
        std::memset(&source, 0x5A, sizeof source); std::memcpy(source.Type, texts[i], 4);
        static int objects[2]; static unsigned long infos[2][3] = { { 1, 0, 0 }, { 1, 0, 0 } };          // both arrays of the source hold two chunks
        const void* held[2][4] = { { &objects[0], infos[0], &objects[1], infos[1] }, { &objects[1], infos[1], &objects[0], infos[0] } };
        for (int a = 0; a < 2; ++a) { source.Rest[3 * a] = (unsigned long)&held[a][0]; source.Rest[3 * a + 1] = source.Rest[3 * a + 2] = (unsigned long)(&held[a][0] + 4); }
        same = source;
        std::memset(&chunk, 0xCD, sizeof chunk); before = chunk; g_base = 0; g_bases = 0;
        if (Construct(&chunk, 0, &source) != &chunk || g_bases != 1 || g_base != &chunk || chunk.Table != Table) { std::printf("00aa83b0_TEST FAIL line %d\n", __LINE__); return 1; }
        if (std::memcmp(chunk.Type, texts[i], 4) || chunk.Type[4] || chunk.Parent) { std::printf("00aa83b0_TEST FAIL line %d\n", __LINE__); return 1; }
        for (int j = 0; j < 6; ++j) if (chunk.Rest[j]) { std::printf("00aa83b0_TEST FAIL line %d\n", __LINE__); return 1; }      // both arrays (+0x10, +0x1C)
        if (chunk.Rest[6] != before.Rest[6] || chunk.Rest[7] != before.Rest[7] || std::memcmp(&source, &same, sizeof same)) { std::printf("00aa83b0_TEST FAIL line %d\n", __LINE__); return 1; }
        if (infos[0][0] != 1 || infos[1][0] != 1) { std::printf("00aa83b0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00aa83b0_TEST PASS\n");
    return 0;
}
