// Behaviour test for 0x00AA7850, CChunkedFileRawDataChunk::CreateNewInstance() const. It links the row's object.
// A new raw data chunk of the same type, 0x18 bytes, without parent and data; the old one stays as it is. No memory: null is returned and nothing is constructed.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Create@4=?CreateNewInstance@CChunkedFileRawDataChunk@@UBEPAVCChunkedFileChunk@@XZ")
#pragma comment(linker, "/alternatename:_Table=??_7CChunkedFileRawDataChunk@@6B@")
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
extern "C" Chunk* __fastcall Create(const Chunk* chunk);
extern "C" const void* const Table[];
static Chunk g_new; static void* g_give; static int g_news, g_bases, g_bad;
void* operator new(size_t size) { if (size != 0x18 || g_bases) g_bad = 1; ++g_news; return g_give; }
extern "C" void* __fastcall BaseConstruct(Chunk* chunk) { if (chunk != &g_new || g_news != 1) g_bad = 1; ++g_bases; return chunk; }
#define CHECK(x) if (!(x)) { std::printf("00aa7850_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const char texts[3][5] = { "VERT", "A\0BC", "" };
    for (int i = 0; i < 3; ++i) {
        Chunk old, same, before; std::memset(&old, 0xAB, sizeof old); std::memcpy(old.Type, texts[i], 5); same = old;
        std::memset(&g_new, 0xCD, sizeof g_new); before = g_new; g_give = &g_new; g_news = g_bases = g_bad = 0;
        CHECK(Create(&old) == &g_new && !g_bad && g_news == 1 && g_bases == 1 && !std::memcmp(&old, &same, sizeof old));
        CHECK(g_new.Table == Table && !std::memcmp(g_new.Type, texts[i], 4) && !g_new.Type[4] && !g_new.Parent && !g_new.Rest[0] && !g_new.Rest[1]);
        CHECK(!std::memcmp(g_new.Pad, before.Pad, 3) && !std::memcmp(g_new.Rest + 2, before.Rest + 2, sizeof before.Rest - 8));
        g_new = before; g_give = 0; g_news = g_bases = 0;
        CHECK(Create(&old) == 0 && !g_bad && g_news == 1 && g_bases == 0 && !std::memcmp(&g_new, &before, sizeof before));
    }
    std::printf("00aa7850_TEST PASS\n");
    return 0;
}
