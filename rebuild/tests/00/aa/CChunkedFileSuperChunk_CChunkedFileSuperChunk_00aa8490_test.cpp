// Behaviour test for 0x00AA8490, CChunkedFileSuperChunk::~CChunkedFileSuperChunk(). It links the row's object.
// First the sub-chunks are taken out, while both arrays are whole; then every element of both arrays lets go of its chunk, both blocks are freed,
// and the base is destroyed as that of a CChunkedFileChunk.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Destroy@4=??1CChunkedFileSuperChunk@@UAE@XZ")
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
#pragma comment(linker, "/alternatename:??_GCChunkedFileSuperChunk@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?FindRegisteredSubChunkType@CChunkedFileSuperChunk@@ABEPBVCChunkedFileChunk@@PBD@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Super { const void* Table; char Type[8]; void* Parent; Pointer* First[2][3]; unsigned long Index; };   // First[i]: begin, end and end of the block of array i, 0x0C bytes each
typedef char SuperLayout[sizeof(Super) == 0x2C ? 1 : -1];
extern "C" void __fastcall Destroy(Super* chunk);
extern "C" const void* const Table[];
extern "C" const void* const BaseTable[];

static Super g_chunk;
static Pointer g_arrays[2][3];
static Info g_infos[4];
static int g_objects[4], g_deleted[4], g_infoFrees[4], g_frees[2], g_step, g_bad;
static void __fastcall DeleteObject(void* data)
{
    if (g_step != 1) g_bad = 1;
    for (int i = 0; i < 4; ++i) if (data == &g_objects[i]) { ++g_deleted[i]; return; }
    g_bad = 1;
}
extern "C" void __fastcall RemoveAll(Super* chunk)
{
    if (chunk != &g_chunk || g_step != 0 || chunk->Table != Table || g_infos[1].References != 2 || g_frees[0] || g_frees[1]) g_bad = 1;
    g_step = 1;
}
extern "C" void __fastcall BaseDestroy(Super* chunk)
{
    if (chunk != &g_chunk || g_step != 1 || chunk->Table != BaseTable) g_bad = 1;
    g_step = 2;
}
void operator delete(void* block) { for (int i = 0; i < 4; ++i) if (block == &g_infos[i]) { ++g_infoFrees[i]; return; } }
extern "C" void __cdecl free(void* block)
{
    for (int i = 0; i < 2; ++i) if (block == g_arrays[i]) { ++g_frees[i]; if (g_step != 1) g_bad = 1; }
}

static bool Run(int counts, bool blocks)
{
    std::memset(&g_chunk, 0xCD, sizeof g_chunk); std::memset(g_frees, 0, sizeof g_frees); g_step = g_bad = 0;
    // Object 0 is held once; 1 twice by the arrays; 2 by one array and by somebody else; element 2 of both arrays is empty.
    for (int i = 0; i < 4; ++i) { Info info = { i == 1 ? 2 : i == 2 ? 2 : 1, DeleteObject, &g_objects[i] }; g_infos[i] = info; g_deleted[i] = g_infoFrees[i] = 0; }
    int held[2][3] = { { 0, 1, -1 }, { 1, 2, -1 } };
    for (int a = 0; a < 2; ++a) {
        for (int i = 0; i < 3; ++i) { g_arrays[a][i].Data = held[a][i] < 0 ? 0 : &g_objects[held[a][i]]; g_arrays[a][i].Count = held[a][i] < 0 ? 0 : &g_infos[held[a][i]]; }
        g_chunk.First[a][0] = blocks ? g_arrays[a] : 0; g_chunk.First[a][1] = blocks ? g_arrays[a] + counts : 0; g_chunk.First[a][2] = blocks ? g_arrays[a] + 3 : 0;
    }
    g_chunk.Table = Table;
    Destroy(&g_chunk);
    bool full = blocks && counts == 3;
    for (int i = 0; i < 4; ++i) if (g_deleted[i] != (full && i < 2) || g_infoFrees[i] != (full && i < 2)) return false;
    return !g_bad && g_step == 2 && g_frees[0] == blocks && g_frees[1] == blocks && g_infos[2].References == (full ? 1u : 2u) && g_infos[3].References == 1;
}

int main()
{
    if (!Run(3, true)) { std::printf("00aa8490_TEST FAIL line %d\n", __LINE__); return 1; }
    if (!Run(0, true)) { std::printf("00aa8490_TEST FAIL line %d\n", __LINE__); return 1; }     // empty arrays that own a block
    if (!Run(0, false)) { std::printf("00aa8490_TEST FAIL line %d\n", __LINE__); return 1; }    // arrays that never had one
    std::printf("00aa8490_TEST PASS\n");
    return 0;
}
