// Behaviour test for 0x00AAEED0 C3DAnimFileTimingEventChunk::`scalar deleting destructor'(unsigned int flags). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=??_GC3DAnimFileTimingEventChunk@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:_own_table=??_7C3DAnimFileTimingEventChunk@@6B@")
#pragma comment(linker, "/alternatename:_own_delete=??_GC3DAnimFileTimingEventChunk@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@dtor_a@4")
#pragma comment(linker, "/alternatename:??1CChunkedFileChunk@@UAE@XZ=@dtor_b@4")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_not_called")
#pragma comment(linker, "/alternatename:??0CChunkedFileChunk@@IAE@PBD@Z=_not_called")
#pragma comment(linker, "/alternatename:??_EC3DAnimFileTimingEventChunk@@UAEPAXI@Z=_not_called")
#pragma comment(linker, "/alternatename:?CreateNewInstance@C3DAnimFileTimingEventChunk@@UBEPAVCChunkedFileChunk@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UAEPAVCChunkedFileSuperChunk@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetAsSuperChunk@CChunkedFileChunk@@UBEPBVCChunkedFileSuperChunk@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetChunkDescription@C3DAnimFileTimingEventChunk@@UBE?BVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?GetChunkInfo@C3DAnimFileTimingEventChunk@@UBE?BVCCharString@@XZ=_not_called")
#pragma comment(linker, "/alternatename:?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z=_not_called")
#pragma comment(linker, "/alternatename:?IsSuperChunk@CChunkedFileChunk@@UBEHXZ=_not_called")
#pragma comment(linker, "/alternatename:?IsUnknownType@CChunkedFileChunk@@UBEHXZ=_not_called")
#pragma comment(linker, "/alternatename:?ReadFromFile@C3DAnimFileTimingEventChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z=_not_called")
#pragma comment(linker, "/alternatename:?WriteToFile@C3DAnimFileTimingEventChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z=_not_called")
static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
extern "C" void __fastcall dtor_a(void* self) { note('a', self); }        // ??1CCharString@@QAE@XZ
extern "C" void __fastcall dtor_b(void* self) { note('b', self); }        // ??1CChunkedFileChunk@@UAE@XZ
void operator delete(void* p) { note('f', p); }
extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x00AAEED0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
int main()
{
    // the destructors run first, each once, in the order of Fable.exe; bit 0 alone decides about the free
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    static const struct { char who; int offset; } kOrder[] = { { 'a', 16 }, { 'b', 0 } };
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
    std::printf(ok ? "AUTO_TINY_00aaeed0_TEST PASS\n" : "00aaeed0_TEST FAIL\n");
    return ok ? 0 : 1;
}
