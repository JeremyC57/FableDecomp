// Behaviour test for 0x00AAFFF0, the scalar deleting destructor of C3DAnimFileSequenceChunk, linked with the row object: it runs the destructor of the
// class, frees the memory with operator delete when bit 0 of the flags is set and never otherwise, and returns `this`. Both callees are recorders here.
#include <cstdio>

static const void* g_destroyed = 0; static const void* g_deleted = 0; static int g_step = 0, g_destroyStep = 0, g_deleteStep = 0;
void operator delete(void* p) { g_deleted = p; g_deleteStep = ++g_step; }
void __fastcall Destructor(void* self) { g_destroyed = self; g_destroyStep = ++g_step; }
void* __fastcall DeletingDestructor(void* self, int unused, unsigned int flags);
extern "C" void __cdecl NotCalled() { printf("a function was called that the row does not call\n"); g_step += 100; }

// The compiler gives neither function a name that C++ can call: the linker is told which ones are meant. The rest are the other functions that the
// row's source (it includes the constructor's source) names: nothing here runs them.
#pragma comment(linker, "/alternatename:?DeletingDestructor@@YIPAXPAXHI@Z=??_GC3DAnimFileSequenceChunk@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1C3DAnimFileSequenceChunk@@UAE@XZ=?Destructor@@YIXPAX@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:??0CChunkedFileSuperChunk@@IAE@PBD@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DAnimFileSequenceChunk@@UBEPAVCChunkedFileChunk@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?WriteToFile@C3DAnimFileSequenceChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?ReadFromFile@C3DAnimFileSequenceChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_NotCalled")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetChunkInfo@C3DAnimFileSequenceChunk@@UBE?BVCCharString@@XZ=_NotCalled")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DAnimFileSequenceChunk@@UBE?BVCCharString@@XZ=_NotCalled")

static bool Run(unsigned int flags)
{
    static long chunk[0x4c / 4];
    g_destroyed = g_deleted = 0; g_step = g_destroyStep = g_deleteStep = 0;
    void* r = DeletingDestructor(chunk, 0, flags);
    if (r != chunk || g_destroyed != chunk || g_destroyStep != 1) return false;
    return (flags & 1) ? (g_deleted == chunk && g_deleteStep == 2 && g_step == 2) : (g_deleted == 0 && g_step == 1);
}

int main()
{
    if (Run(1) && Run(0) && Run(2) && Run(3)) { printf("PASS_00aafff0\n"); return 0; }
    printf("00aafff0_TEST FAIL\n");
    return 1;
}
