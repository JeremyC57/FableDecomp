// Behaviour test for 0x00AAEEB0 C3DAnimFileMovementVectorChunk::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GC3DAnimFileMovementVectorChunk@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_own_table=??_7C3DAnimFileMovementVectorChunk@@6B@")
#pragma comment(linker, "/alternatename:_own_delete=??_GC3DAnimFileMovementVectorChunk@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CChunkedFileSuperChunk@@UAE@XZ=@dtor_a@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CChunkedFileSuperChunk@@IAE@PBD@Z=_not_called")
#pragma comment(linker, "/alternatename:??_EC3DAnimFileMovementVectorChunk@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DAnimFileMovementVectorChunk@@UBEPAVCChunkedFileChunk@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UAEPAV1@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileSuperChunk@@UBEPBV1@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DAnimFileMovementVectorChunk@@UBE?BVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetChunkInfo@C3DAnimFileMovementVectorChunk@@UBE?BVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileSuperChunk@@MBEPAVCChunkedFileChunk@@PAV2@@Z=_not_called")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileSuperChunk@@UBEHXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_not_called")
#pragma comment(linker, "/alternatename:?ReadFromFile@C3DAnimFileMovementVectorChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?WriteToFile@C3DAnimFileMovementVectorChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_not_called")
static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
extern "C" void __fastcall dtor_a(void* self) { note('a', self); }        // ??1CChunkedFileSuperChunk@@UAE@XZ
void operator delete(void* p) { note('f', p); }
extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x00AAEEB0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
int main()
{
    // the destructors run first, each once, in the order of Fable.exe; bit 0 alone decides about the free
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    static const struct { char who; int offset; } kOrder[] = { { 'a', 0 } };
    int ok = 1; const int n = sizeof kOrder / sizeof kOrder[0];
    for (int i = 0; i < 8; ++i) {
        unsigned char obj[256], was[256];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gCalls, 0, sizeof gCalls); gN = 0;
        void* r = target(obj, 0x1234, kFlags[i]);
        ok &= r == obj && std::memcmp(obj, was, sizeof obj) == 0 && gN == n + (int)(kFlags[i] & 1);
        for (int k = 0; k < n; ++k) ok &= gCalls[k].who == kOrder[k].who && gCalls[k].self == obj + kOrder[k].offset;
        if (kFlags[i] & 1) ok &= gCalls[n].who == 'f' && gCalls[n].self == obj;
    }
    ok &= own_table[0] == (void*)own_delete;            // slot 0 of the class table leads to this function
    std::printf(ok ? "CLandscapeBackgroundPatch_00aaeeb0_TEST PASS\n" : "00aaeeb0_TEST FAIL\n");
    return ok ? 0 : 1;
}
