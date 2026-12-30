// Links the row's object: the scalar deleting destructor of N3DPrimitive::CTriangleList. The destructor first (bound here), then operator delete when bit 0 of the flags is set; the object comes back.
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
#pragma comment(linker, "/alternatename:@Row@12=??_GCTriangleList@N3DPrimitive@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CTriangleList@N3DPrimitive@@UAE@XZ=@End@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?Delete@CIVCountedPointeeBase@@UBEXXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCIVCountedPointeeBase@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=_Never")
#pragma comment(linker, "/alternatename:?GetCount@C3DMeshFileTrianglesChunk@@QBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?GetList@C3DMeshFileTrianglesChunk@@QBEPBVC3DTriangle2@@XZ=_Never")
int main()
{
    static const unsigned int flags[6] = { 0, 1, 2, 3, 0x100, 0x101 }; int i; char object[8];
    for (i = 0; i < 6; ++i) { g_ended = g_deleted = g_logs = 0; g_log[0] = g_log[1] = 0; CHECK(Row(object, 0, flags[i]) == object && g_ended == 1 && g_what == object && g_deleted == (int)(flags[i] & 1) && g_log[0] == 'E'); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("CLandscapeBackgroundPatch_00a97830_TEST PASS\n");
    return 0;
}
