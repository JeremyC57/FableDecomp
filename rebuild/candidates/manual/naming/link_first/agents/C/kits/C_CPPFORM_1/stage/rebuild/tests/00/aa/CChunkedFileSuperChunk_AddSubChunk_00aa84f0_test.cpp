// Behaviour test for 0x00AA84F0, CChunkedFileSuperChunk::AddSubChunk(chunk). It links the row's object.
// The chunk gets this super chunk as its parent, and a counted reference to it goes to the end of the sub-chunks. The old block of the list is given back when it grows.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Add@12=?AddSubChunk@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z")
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
struct Info { unsigned long References; void (__fastcall* Delete)(void* data); void* Data; };
struct Pointer { void* Data; Info* Count; };
struct Super { const void* Table; char Type[8]; void* Parent; Pointer* First[2][3]; unsigned long Index; };   // First[i]: begin, end and end of the block of array i, 0x0C bytes each
typedef char SuperLayout[sizeof(Super) == 0x2C ? 1 : -1];
extern "C" void __fastcall Add(Super* super, int, const Pointer* chunk);
static char g_heap[1 << 18]; static size_t g_used; static void* g_block[4096]; static int g_live[4096], g_blocks, g_bad;
extern "C" void* __cdecl malloc(size_t size) { if (g_blocks == 4096 || g_used + size > sizeof g_heap) { std::printf("FAIL no memory\n"); std::exit(2); } void* p = g_heap + g_used; g_used += (size + 7) & ~7u; g_block[g_blocks] = p; g_live[g_blocks++] = 1; return p; }
extern "C" void __cdecl free(void* p) { if (!p) return; for (int i = 0; i < g_blocks; ++i) if (g_block[i] == p) { if (!g_live[i]) g_bad = 1; g_live[i] = 0; return; } g_bad = 1; }
void* operator new(size_t) { g_bad = 1; return 0; }
void operator delete(void*) { g_bad = 1; }                                                 // no object is made or deleted here
static void __fastcall DeleteObject(void*) { g_bad = 1; }                                    // nobody lets go of the last reference
#define CHECK(x) if (!(x)) { std::printf("00aa84f0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Super super, before; std::memset(&super, 0xCD, sizeof super); super.First[0][0] = super.First[0][1] = super.First[0][2] = super.First[1][0] = super.First[1][1] = super.First[1][2] = 0; before = super;
    int first = g_blocks;                                                                    // what the C library took before main
    static Chunk chunks[6], old[6]; static Info infos[6]; const int order[9] = { 0, 1, 2, 0, 3, 4, 5, 5, 1 }; int held[6] = { 1, 1, 1, 1, 1, 1 };
    std::memset(chunks, 0xAB, sizeof chunks); std::memcpy(old, chunks, sizeof old);
    for (int i = 0; i < 6; ++i) { Info info = { 1, DeleteObject, &chunks[i] }; infos[i] = info; }
    for (int n = 0; n < 9; ++n) {
        Pointer from = { &chunks[order[n]], &infos[order[n]] }, same = from; ++held[order[n]];
        Add(&super, 0, &from);
        CHECK(!g_bad && !std::memcmp(&from, &same, sizeof from) && super.First[0][1] - super.First[0][0] == n + 1 && super.First[0][2] >= super.First[0][1]);
        for (int i = 0; i <= n; ++i) CHECK(super.First[0][0][i].Data == &chunks[order[i]] && super.First[0][0][i].Count == &infos[order[i]]);
        for (int i = 0; i < 6; ++i) { CHECK(infos[i].References == (unsigned long)held[i] && chunks[i].Parent == (held[i] > 1 ? &super : old[i].Parent)); Chunk c = chunks[i]; c.Parent = old[i].Parent; CHECK(!std::memcmp(&c, &old[i], sizeof c)); }
        int live = 0; for (int i = first; i < g_blocks; ++i) live += g_live[i]; CHECK(live == 1);
        Super s = super; std::memcpy(s.First[0], before.First[0], sizeof s.First[0]); CHECK(!std::memcmp(&s, &before, sizeof s));
    }
    std::printf("00aa84f0_TEST PASS\n");
    return 0;
}
