// Behaviour test for 0x00AAB1A0: the deleting destructor of C3DMeshFileDummyObjectChunk ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit also writes the constructor and the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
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
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GC3DMeshFileDummyObjectChunk@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "~CCharString", g_object + 0x40 },
    { "~CChunkedFileSuperChunk", g_object },
};

static void Prepare()
{
    std::memset(g_object, 0, sizeof g_object);
    g_count = 0;
}

static bool Same(const Event* expected, int count, bool deleted)
{
    if (g_count != count + (deleted ? 1 : 0) || g_other != 0) return false;
    for (int i = 0; i < count; ++i)
        if (std::strcmp(g_events[i].What, expected[i].What) != 0 || (expected[i].Where != 0 && g_events[i].Where != expected[i].Where)) return false;
    return !deleted || (std::strcmp(g_events[count].What, "operator delete") == 0 && g_events[count].Where == g_object);
}

int main()
{
    const int count = sizeof kExpected / sizeof kExpected[0];
    Prepare();
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false)) { std::printf("00aab1a0_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false)) { std::printf("00aab1a0_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true)) { std::printf("00aab1a0_TEST FAIL with the flag\n"); return 1; }
    std::printf("PASS_00aab1a0\n");
    return 0;
}
