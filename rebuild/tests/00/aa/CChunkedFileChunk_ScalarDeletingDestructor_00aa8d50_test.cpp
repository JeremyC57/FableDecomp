// Behaviour test for 0x00AA8D50, the scalar deleting destructor of CChunkedFileChunk. It links the row's object.
// The base is destroyed, and with bit 0 of the flags the object is deleted after that; the object is returned and nothing else of it is written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=??_GCChunkedFileChunk@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_BaseTable=??_7CChunkedFileChunk@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseDestroy@4")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkDescription@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_Unexpected")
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
extern "C" Chunk* __fastcall Run(Chunk* chunk, int, unsigned int flags);
extern "C" const void* const BaseTable[];
static Chunk g_chunk; static int g_bases, g_deletes, g_bad;
void operator delete(void* block) { if (block != &g_chunk || g_bases != 1) g_bad = 1; ++g_deletes; }
extern "C" void __fastcall BaseDestroy(Chunk* chunk) { if (chunk != &g_chunk || chunk->Table != BaseTable || g_deletes) g_bad = 1; ++g_bases; }
#define CHECK(x) if (!(x)) { std::printf("00aa8d50_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        Chunk before; std::memset(&g_chunk, 0xCD, sizeof g_chunk); before = g_chunk; g_bases = g_deletes = g_bad = 0;
        CHECK(Run(&g_chunk, 0, flags) == &g_chunk);
        CHECK(!g_bad && g_bases == 1 && g_deletes == int(flags & 1));
        before.Table = g_chunk.Table; CHECK(!std::memcmp(&before, &g_chunk, sizeof before));   // the object is a static one here, it is still there
    }
    std::printf("00aa8d50_TEST PASS\n");
    return 0;
}
