// Behaviour test for 0x00AA9600, the scalar deleting destructor of CChunkedFileSuperChunk. It links the row's object.
// The sub-chunks are taken out, both blocks are freed, the base is destroyed, and with bit 0 of the flags the object is deleted after that; the object is returned.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=??_GCChunkedFileSuperChunk@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_Table=??_7CChunkedFileSuperChunk@@6B@")
#pragma comment(linker, "/alternatename:_BaseTable=??_7CChunkedFileChunk@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseDestroy@4")
#pragma comment(linker, "/alternatename:?RemoveAllSubChunks@CChunkedFileSuperChunk@@QAEXXZ=@RemoveAll@4")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetChunkDescription@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCChunkedFileChunk@@UAEPAXI@Z=_Unexpected")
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
#pragma comment(linker, "/alternatename:?FindRegisteredSubChunkType@CChunkedFileSuperChunk@@ABEPBVCChunkedFileChunk@@PBD@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Super { const void* Table; char Type[8]; void* Parent; Pointer* First[2][3]; unsigned long Index; };   // First[i]: begin, end and end of the block of array i, 0x0C bytes each
typedef char SuperLayout[sizeof(Super) == 0x2C ? 1 : -1];
extern "C" Super* __fastcall Run(Super* chunk, int, unsigned int flags);
extern "C" const void* const Table[];
extern "C" const void* const BaseTable[];
static Super g_chunk; static Pointer g_blocks[2][2]; static int g_frees[2], g_deletes, g_step, g_bad;
extern "C" void __fastcall RemoveAll(Super* chunk) { if (chunk != &g_chunk || g_step != 0 || chunk->Table != Table || g_frees[0] || g_frees[1]) g_bad = 1; g_step = 1; }
extern "C" void __fastcall BaseDestroy(Super* chunk) { if (chunk != &g_chunk || g_step != 1 || chunk->Table != BaseTable || g_deletes) g_bad = 1; g_step = 2; }
void operator delete(void* block) { if (block != &g_chunk || g_step != 2) g_bad = 1; ++g_deletes; }
extern "C" void __cdecl free(void* block) { for (int i = 0; i < 2; ++i) if (block == g_blocks[i]) { ++g_frees[i]; if (g_step != 1) g_bad = 1; } }
#define CHECK(x) if (!(x)) { std::printf("00aa9600_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    for (int blocks = 0; blocks < 4; ++blocks) for (unsigned int flags = 0; flags < 4; ++flags) {
        std::memset(&g_chunk, 0xCD, sizeof g_chunk); g_frees[0] = g_frees[1] = g_deletes = g_step = g_bad = 0;
        for (int i = 0; i < 2; ++i) { bool own = (blocks >> i & 1) != 0; g_chunk.First[i][0] = g_chunk.First[i][1] = own ? g_blocks[i] : 0; g_chunk.First[i][2] = own ? g_blocks[i] + 2 : 0; }
        g_chunk.Table = Table;
        CHECK(Run(&g_chunk, 0, flags) == &g_chunk);
        CHECK(!g_bad && g_step == 2 && g_frees[0] == (blocks & 1) && g_frees[1] == blocks >> 1 && g_deletes == int(flags & 1));
    }
    std::printf("PASS_00aa9600\n");
    return 0;
}
