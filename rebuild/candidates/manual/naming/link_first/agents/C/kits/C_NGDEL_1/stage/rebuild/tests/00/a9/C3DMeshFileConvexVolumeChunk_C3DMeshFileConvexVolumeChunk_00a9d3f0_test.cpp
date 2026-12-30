// Behaviour test for 0x00A9D3F0: the destructor of C3DMeshFileConvexVolumeChunk frees the memory of its planes (+0x30) when there is any, ends its name at +0x2C, then its base. The test links
// the object of the row; the row's unit is the file of a constructor, so the other functions it refers to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
static const void*& Word(int offset) { return *(const void**)(g_object + offset); }
extern "C" void __fastcall Destroy0(void* object) { Note("~CCharString", object); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy0@4")
extern "C" void __fastcall Destroy1(void* object) { Note("~CChunkedFileSuperChunk", object); }
#pragma comment(linker, "/alternatename:??1CChunkedFileSuperChunk@@UAE@XZ=@Destroy1@4")
extern "C" void __cdecl free(void* block) { Note("free", block); }   // the C library's name: the container memory comes from malloc
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DMeshFileRootChunk@@UBEPAVCChunkedFileChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WriteToFile@CChunkedFileSuperChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReadFromFile@CChunkedFileSuperChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CChunkedFileChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DMeshFileRootChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CChunkedFileSuperChunk@@IAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CChunkedFileChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterSubChunkType@CChunkedFileSuperChunk@@QAEXABV?$CCountedPointer@VCChunkedFileChunk@@@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateNewInstance@CMirroredTextureHighlightsChunk@@UBEPAVCChunkedFileChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WriteToFile@CMirroredTextureHighlightsChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReadFromFile@CMirroredTextureHighlightsChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkInfo@CMirroredTextureHighlightsChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkDescription@CMirroredTextureHighlightsChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CChunkedFileChunk@@IAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileConvexVolumeChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileDummyObjectChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileHelperPointChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMapChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialExtChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileEngineMaterialChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?RegisterClothSubChunkType@C3DMeshFileLoader@@QAEXABVCChunkedFileChunk@@@Z=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileGroupChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileGroupChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileUniqueVerticesChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileUniqueVerticesChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileVerticesChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileVerticesChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileSmoothingGroupsChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileSmoothingGroupsChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileTrianglesChunk@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileTrianglesChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileClothChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFilePrimitiveChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileBoneChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileTransformationChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileHelpersChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileMaterialListChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0C3DMeshFileSubMeshChunk@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CChunkedFileLoader@@QAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:??1C3DMeshFileLoader@@UAE@XZ=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void __fastcall Destructor(void* object);
#pragma comment(linker, "/alternatename:@Destructor@4=??1C3DMeshFileConvexVolumeChunk@@UAE@XZ")
static char g_planes[16];

static bool Check(int first)
{
    return g_other == 0 && g_count == first + 2 && std::strcmp(g_events[first].What, "~CCharString") == 0 && g_events[first].Where == g_object + 0x2c
        && std::strcmp(g_events[first + 1].What, "~CChunkedFileSuperChunk") == 0 && g_events[first + 1].Where == g_object;
}

int main()
{
    g_count = 0;   // the C library has called free before
    Destructor(g_object);
    if (!Check(0)) { std::printf("00a9d3f0_TEST FAIL no planes\n"); return 1; }
    g_count = 0; Word(0x30) = g_planes;
    Destructor(g_object);
    if (!Check(1) || std::strcmp(g_events[0].What, "free") != 0 || g_events[0].Where != g_planes) { std::printf("00a9d3f0_TEST FAIL planes\n"); return 1; }
    std::printf("00a9d3f0_TEST PASS\n");
    return 0;
}
