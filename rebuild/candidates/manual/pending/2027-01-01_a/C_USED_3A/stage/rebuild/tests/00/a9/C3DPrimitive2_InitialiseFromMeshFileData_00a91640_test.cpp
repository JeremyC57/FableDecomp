// Behaviour test for 0x00A91640, C3DPrimitive2::InitialiseFromMeshFileData: vector<C3DVertex2>::erase(first, last) and the growth of a vector of C3DVector, called by themselves. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// the growth of a vector of values of W words, called by itself: room for twice the size (or size + n), the old block freed once, the order kept; n values, the value may stand in the old block
template<int W> struct Words { int At[W]; };
template<int W> static void GrowthOf(void (__fastcall *grow)(Vec*, void*, void*, const void*, const void*, unsigned int, bool))
{
    typedef Words<W> T; for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, k, len = size + (size > n ? size : n); T key[16], other; bool end = at == size && Random(2); FreshHeap(); T* c = size || Random(2) ? (T*)malloc(sizeof(T) * (size + Random(2))) : 0;
        for (k = 0; k < W; ++k) { other.At[k] = Random(100000); for (i = 0; i < size; ++i) c[i].At[k] = key[i].At[k] = Random(100000); } const T* x = &other; if (size && Random(3) == 0) x = c + Random(size); T value = *x; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) };
        int before = g_frees; grow(&v, 0, c + at, x, 0, n, end); T* d = (T*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = value; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == sizeof(T) * len && (!d || EndIsClean(d))); if (v.Last == (char*)(d + size) && d) CHECK(!memcmp(d, key, sizeof(T) * size)); free(d); HeapIsEmpty(); if (g_fails > 10) return;
    }
}
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:??0C3DClothPrimitive@@QAE@ABVC3DMeshFileClothChunk@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??0C3DGroup2@@QAE@ABVC3DMeshFileGroupChunk@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CDeviceIndependent@N3DPrimitive@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?AddMirroredTextureVertexIndex@C3DPrimitive2@@AAEXPBKK@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?AddTriangleList@CDeviceIndependent@N3DPrimitive@@AAEXABVC3DMeshFileTrianglesChunk@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?AllocateResource@CMovableResourceMemoryPool@@QAE_NPAJPAVCMovableResource@@KK@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?CalculateVertexSize@C3DPrimitive2@@SIKK_N0@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?CountSubChunksOfType@CChunkedFileSuperChunk@@QBEKPBD@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_NeverCalled")
#pragma comment(linker, "/alternatename:?DataMemoryPool@N3DMeshAllocators@@3PAVCMovableResourceMemoryPool@@A=_NeverCalled")
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VC3DClothPrimitive@@@@SIXPAX@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?DeleteData@?$CCountedPointer@VC3DGroup2@@@@SIXPAX@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindFirstCloth@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileClothChunk@@@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindFirstGroup@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileGroupChunk@@@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindFirstSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@PBD@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindFirstTriangles@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileTrianglesChunk@@@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindNextCloth@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileClothChunk@@@@ABV2@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindNextGroup@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileGroupChunk@@@@ABV2@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindNextSubChunkOfType@CChunkedFileSuperChunk@@QBE?BV?$CCountedPointer@VCChunkedFileChunk@@@@ABV?$CCountedPointer@$$CBVCChunkedFileChunk@@@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?FindNextTriangles@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileTrianglesChunk@@@@ABV2@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?FreeData@C3DPrimitive2@@QAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_NeverCalled")
#pragma comment(linker, "/alternatename:?GLoadMirroredTextureHighlights@@3_NA=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetCount@C3DMeshFileVerticesChunk@@QBEKXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetCount@CMirroredTextureHighlightsChunk@@QBEKXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetList@C3DMeshFileVerticesChunk@@QBEPBVC3DVertex2@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetList@CMirroredTextureHighlightsChunk@@QAEPAKXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPointerFromHandle@CHandleBasedMemoryPool@@QAEPAXJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetTotalIndexCount@CDeviceIndependent@N3DPrimitive@@QBEKXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetTotalTriangleCount@CDeviceIndependent@N3DPrimitive@@QBEKXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?Initialise@CScopedMemoryHandle@@QAEXPAVCHandleBasedMemoryPool@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?InitialiseFromMeshFileData@CAnimatedBlock@N3DPrimitive@@QAEXABVC3DMeshFileXAnimatedPrimitiveBlockChunk@@_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Lock@CVertexBufferBase@@QAEPAEKKK@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?PeekVertices@C3DMeshFilePrimitiveChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileVerticesChunk@@@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetupVertexBuffer@C3DPrimitive2@@AAE_NW4EVertexType@@KKK@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Unlock@CVertexBufferBase@@QAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEXPAVC3DVertex2@@IABV3@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?reserve@?$vector@V?$CCountedPointer@VC3DClothPrimitive@@@@V?$allocator@V?$CCountedPointer@VC3DClothPrimitive@@@@@std@@@std@@QAEXI@Z=_NeverCalled")
// the row's object names these as well; no path of this test reaches them
namespace N3DPrimitive { class CAnimatedBlock; class CStaticBlock; class CTriangleList; } class C3DClothPrimitive; class C3DGroup2; class C3DVector; template<class T> class CCountedPointer; template<class T> class CIVCountedPointer; static void Unused() { CHECK(!"reached"); exit(2); }
template<class T> void __fastcall GFExplicitNew(T*, unsigned long) { Unused(); } template void __fastcall GFExplicitNew(N3DPrimitive::CAnimatedBlock*, unsigned long); template void __fastcall GFExplicitNew(N3DPrimitive::CStaticBlock*, unsigned long);
namespace std { struct random_access_iterator_tag; struct __false_type; template<class I, class O, class D> O __fastcall __copy(I, I, O to, const random_access_iterator_tag&, D*) { Unused(); return to; } template<class I> void __fastcall __destroy_aux(I, I, const __false_type&) { Unused(); } template<class I, class N, class T> I __fastcall uninitialized_fill_n(I to, N, const T&) { Unused(); return to; }
template CIVCountedPointer<N3DPrimitive::CTriangleList>* __fastcall __copy(CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, const random_access_iterator_tag&, int*); template C3DVector* __fastcall __copy(C3DVector*, C3DVector*, C3DVector*, const random_access_iterator_tag&, int*);
template void __fastcall __destroy_aux(CCountedPointer<C3DClothPrimitive>*, CCountedPointer<C3DClothPrimitive>*, const __false_type&); template void __fastcall __destroy_aux(CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, const __false_type&); template void __fastcall __destroy_aux(CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, const __false_type&); template C3DVector* __fastcall uninitialized_fill_n(C3DVector*, unsigned int, const C3DVector&); }
struct Vertex { int At[8]; }; extern "C" Vertex* __fastcall Erase(Vec* self, void*, Vertex* first, Vertex* last); extern "C" void __fastcall GrowVectors(Vec*, void*, void*, const void*, const void*, unsigned int, bool);
#pragma comment(linker, "/alternatename:@Erase@16=?erase@?$vector@VC3DVertex2@@V?$allocator@VC3DVertex2@@@std@@@std@@QAEPAVC3DVertex2@@PAV3@0@Z")
#pragma comment(linker, "/alternatename:@GrowVectors@28=?_M_insert_overflow@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@ABV3@ABU__false_type@2@I_N@Z")
int main()
{
    GrowthOf<3>(GrowVectors);
    for (int turn = 0; turn < 8000; ++turn) {
        int size = Random(20), from = Random(size + 1), n = Random(size - from + 1), i; Vertex c[21], was[21]; for (i = 0; i < 21 * 8; ++i) was[0].At[i] = c[0].At[i] = Random(1 << 20); Vec v = { (char*)c, (char*)(c + size), (char*)(c + 20) };
        CHECK(Erase(&v, 0, c + from, c + from + n) == c + from && v.First == (char*)c && v.Last == (char*)(c + size - n) && v.End == (char*)(c + 20)); for (i = 0; i < size - n; ++i) CHECK(!memcmp(c + i, was + (i < from ? i : i + n), sizeof(Vertex))); for (i = size - n; i < 21; ++i) CHECK(!memcmp(c + i, was + i, sizeof(Vertex))); if (g_fails > 10) break;
    }
    printf(g_fails ? "00a91640_TEST FAIL\n" : "00a91640_TEST PASS\n");
    return g_fails ? 1 : 0;
}
