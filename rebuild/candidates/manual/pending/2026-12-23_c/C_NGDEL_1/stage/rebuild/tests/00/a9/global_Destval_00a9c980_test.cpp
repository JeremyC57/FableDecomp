// Behaviour test for 0x00A9C980: the destructor of C3DMeshFileHelperPointChunk ends its string at +0x40, then its base. The test links the object of the row; the row's unit is
// the file of a constructor, so the other functions it refers to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
extern "C" void __fastcall Destroy0(void* object) { Note("~CCharString", object); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Destroy0@4")
extern "C" void __fastcall Destroy1(void* object) { Note("~CChunkedFileSuperChunk", object); }
#pragma comment(linker, "/alternatename:??1CChunkedFileSuperChunk@@UAE@XZ=@Destroy1@4")
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DMeshFileHelperPointChunk@@UBEPAVCChunkedFileChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WriteToFile@C3DMeshFileHelperPointChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReadFromFile@C3DMeshFileHelperPointChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkInfo@C3DMeshFileHelperPointChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DMeshFileHelperPointChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CChunkedFileSuperChunk@@IAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DMeshFileDummyObjectChunk@@UBEPAVCChunkedFileChunk@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?WriteToFile@C3DMeshFileDummyObjectChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?ReadFromFile@C3DMeshFileDummyObjectChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkInfo@C3DMeshFileDummyObjectChunk@@UBE?BVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DMeshFileDummyObjectChunk@@UBE?BVCCharString@@XZ=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void __fastcall Destructor(void* object);
#pragma comment(linker, "/alternatename:@Destructor@4=??1C3DMeshFileHelperPointChunk@@UAE@XZ")

int main()
{
    Destructor(g_object);
    if (g_count != 2 || g_other != 0 || std::strcmp(g_events[0].What, "~CCharString") != 0 || g_events[0].Where != g_object + 0x40
        || std::strcmp(g_events[1].What, "~CChunkedFileSuperChunk") != 0 || g_events[1].Where != g_object) { std::printf("00a9c980_TEST FAIL\n"); return 1; }
    std::printf("DESTVAL_00a9c980_OK\n");
    return 0;
}
