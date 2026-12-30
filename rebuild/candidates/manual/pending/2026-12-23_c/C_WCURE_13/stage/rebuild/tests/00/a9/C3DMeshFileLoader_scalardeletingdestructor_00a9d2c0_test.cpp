// Links the row's object: the scalar deleting destructor of C3DMeshFileLoader. The destructor first (bound here), then operator delete when bit 0 of the flags is set; the object comes back.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_ended = 0, g_deleted = 0; static void *g_what = 0; static char g_log[4]; static int g_logs = 0;
extern "C" void __fastcall End(void* self, int) { ++g_ended; g_what = self; g_log[g_logs++] = 'E'; }
void __cdecl operator delete(void* p) { ++g_deleted; CHECK(p == g_what); g_log[g_logs++] = 'D'; }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
#pragma comment(linker, "/alternatename:@Row@12=??_GC3DMeshFileLoader@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1C3DMeshFileLoader@@UAE@XZ=@End@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_Never")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DMeshFileRootChunk@@UBEPAVCChunkedFileChunk@@XZ=_Never")
#pragma comment(linker, "/alternatename:?WriteToFile@CChunkedFileSuperChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Never")
#pragma comment(linker, "/alternatename:?ReadFromFile@CChunkedFileSuperChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Never")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_Never")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DMeshFileRootChunk@@UBE?BVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GC3DMeshFileRootChunk@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??0CChunkedFileSuperChunk@@IAE@PBD@Z=_Never")
#pragma comment(linker, "/alternatename:??1CChunkedFileSuperChunk@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1CChunkedFileChunk@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?RegisterSubChunkType@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z=_Never")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_Never")
#pragma comment(linker, "/alternatename:?CreateNewInstance@CMirroredTextureHighlightsChunk@@UBEPAVCChunkedFileChunk@@XZ=_Never")
#pragma comment(linker, "/alternatename:?WriteToFile@CMirroredTextureHighlightsChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Never")
#pragma comment(linker, "/alternatename:?ReadFromFile@CMirroredTextureHighlightsChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_Never")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_Never")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CMirroredTextureHighlightsChunk@@UBE?BVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetChunkDescription@CMirroredTextureHighlightsChunk@@UBE?BVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GCMirroredTextureHighlightsChunk@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??0CChunkedFileChunk@@IAE@PBD@Z=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileConvexVolumeChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileDummyObjectChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileHelperPointChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMapChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialExtChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileEngineMaterialChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?RegisterClothSubChunkType@C3DMeshFileLoader@@QAEXABVCChunkedFileChunk@@@Z=_Never")
#pragma comment(linker, "/alternatename:??1C3DMeshFileGroupChunk@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileGroupChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1C3DMeshFileUniqueVerticesChunk@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileUniqueVerticesChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1C3DMeshFileVerticesChunk@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileVerticesChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1C3DMeshFileSmoothingGroupsChunk@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileSmoothingGroupsChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??1C3DMeshFileTrianglesChunk@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileTrianglesChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileClothChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFilePrimitiveChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileBoneChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileTransformationChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileHelpersChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialListChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0C3DMeshFileSubMeshChunk@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??0CChunkedFileLoader@@QAE@PBD@Z=_Never")
int main()
{
    static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0x101 }; int i; char object[8];
    for (i = 0; i < 6; ++i) { g_ended = g_deleted = g_logs = 0; g_log[0] = g_log[1] = 0; CHECK(Row(object, 0, flags[i]) == object && g_ended == 1 && g_what == object && g_deleted == (int)(flags[i] & 1) && g_log[0] == 'E'); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PASS_00a9d2c0\n");
    return 0;
}
