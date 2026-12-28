// Behaviour test for 0x00AA8360, CChunkedFileSuperChunk::CChunkedFileSuperChunk(type). It links the row's object.
// A chunk of that type with the class table of the super chunk, two empty arrays, and the search index at zero.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@12=??0CChunkedFileSuperChunk@@IAE@PBD@Z")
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
extern "C" Chunk* __fastcall Construct(Chunk* chunk, int, const char* type);
extern "C" const void* const Table[];

static Chunk* g_base;
static int g_bases;
extern "C" void* __fastcall BaseConstruct(Chunk* chunk) { g_base = chunk; ++g_bases; return chunk; }

int main()
{
    static const char texts[4][9] = { "VERTEX", "AOBJ", "A\0BCDEF", "\0\0\0\0abc" };   // four characters are taken, whatever they are
    for (int i = 0; i < 4; ++i) {
        Chunk chunk, before;
        std::memset(&chunk, 0xCD, sizeof chunk); before = chunk; g_base = 0; g_bases = 0;
        if (Construct(&chunk, 0, texts[i]) != &chunk || g_bases != 1 || g_base != &chunk || chunk.Table != Table) { std::printf("00aa8360_TEST FAIL line %d\n", __LINE__); return 1; }
        if (std::memcmp(chunk.Type, texts[i], 4) || chunk.Type[4] || chunk.Parent) { std::printf("00aa8360_TEST FAIL line %d\n", __LINE__); return 1; }
        for (int j = 0; j < 7; ++j) if (chunk.Rest[j]) { std::printf("00aa8360_TEST FAIL line %d\n", __LINE__); return 1; }      // both arrays (+0x10, +0x1C) and CurrentChunkIndex (+0x28)
        if (std::memcmp(chunk.Pad, before.Pad, 3) || chunk.Rest[7] != before.Rest[7]) { std::printf("00aa8360_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00aa8360_TEST PASS\n");
    return 0;
}
