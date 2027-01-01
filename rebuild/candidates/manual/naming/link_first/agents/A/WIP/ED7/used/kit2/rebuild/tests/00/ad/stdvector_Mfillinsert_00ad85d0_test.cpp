// Behaviour test for 0x00AD85D0, vector<QuadricOptimiserInternals::COptimisedVertex>::_M_fill_insert: a vertex that moves or is written keeps its three trees for itself; without room the growth function gets the call. Runs the row's object.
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
// a member container that owns one block: the stand-ins of its copy constructor, assignment and destructor give every container a block of its own, as Fable.exe's do
static int g_owners; static char* const LOST = (char*)0xDEAD0005;
static void Fill(Vec* v, int value) { int n = value % 4; v->First = n ? (char*)malloc(4 * n) : 0; v->Last = v->End = v->First + 4 * n; for (int i = 0; i < n; ++i) At<int>(v->First, 4 * i) = value + i; ++g_owners; }
static int ValueOf(const Vec* v) { int n = (v->Last - v->First) / 4; for (int i = 1; i < n; ++i) CHECK(At<int>(v->First, 4 * i) == At<int>(v->First, 0) + i); return n ? At<int>(v->First, 0) : 0; }
static void Empty(Vec* v) { CHECK(v->First != LOST && v->First != (char*)0x5B5B5B5B); if (v->First) { CHECK(SizeOf(v->First) == (unsigned)(v->Last - v->First)); free(v->First); } v->First = LOST; }
extern "C" void* __fastcall OwnerCopy(Vec* v, void*, const Vec* x) { CHECK(x->First != LOST); Fill(v, ValueOf(x)); return v; }
extern "C" void* __fastcall OwnerSet(Vec* v, void*, const Vec* x) { if (v != x) { int value = ValueOf(x); Empty(v); Fill(v, value); --g_owners; } return v; }
extern "C" void __fastcall OwnerEnd(Vec* v) { Empty(v); --g_owners; }
static int Some() { int v = Random(1000); return v % 4 ? v : 0; }
struct Vertex { int Plain[0x21]; Vec Faces; bool Exists; int Unique, Output; Vec Groups, Pairs; int End; };      // 0xB8 bytes, trees at +0x84, +0x9C, +0xA8; +0x24 and the last four bytes are gaps
static void Make(Vertex* v, int k) { for (int i = 0; i < 0x21; ++i) ((float*)v->Plain)[i] = (float)(k + i); Fill(&v->Faces, k); v->Exists = (k & 1) != 0; v->Unique = k + 50; v->Output = k + 51; Fill(&v->Groups, k ? k + 4 : 0); Fill(&v->Pairs, k ? k + 8 : 0); }
static bool Is(const Vertex* v, int k) { for (int i = 0; i < 0x21; ++i) if (i != 9 && ((float*)v->Plain)[i] != (float)(k + i)) return false; return ValueOf(&v->Faces) == k && v->Exists == ((k & 1) != 0) && v->Unique == k + 50 && v->Output == k + 51 && ValueOf(&v->Groups) == (k ? k + 4 : 0) && ValueOf(&v->Pairs) == (k ? k + 8 : 0); }
extern "C" void* __fastcall VertexCopy(Vertex* v, void*, const Vertex* x) { Make(v, x->Unique - 50); return v; }
extern "C" void __fastcall VertexEnd(Vertex* v) { OwnerEnd(&v->Faces); OwnerEnd(&v->Groups); OwnerEnd(&v->Pairs); }
#pragma comment(linker, "/alternatename:??0COptimisedVertex@QuadricOptimiserInternals@@QAE@ABV01@@Z=@VertexCopy@12")
#pragma comment(linker, "/alternatename:??1COptimisedVertex@QuadricOptimiserInternals@@QAE@XZ=@VertexEnd@4")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAEAAV01@ABV01@@Z=@OwnerSet@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KU?$pair@$$CBKM@std@@U?$_Select1st@U?$pair@$$CBKM@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@QAEAAV01@ABV01@@Z=@OwnerSet@12")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAEAAV01@ABV01@@Z=@OwnerSet@12")
static int g_grown; static Vec* g_self; static Vertex* g_place; static const Vertex* g_value; static unsigned int g_number;
extern "C" void __fastcall Grow(Vec* self, void*, Vertex* place, const Vertex* x, const void*, unsigned int n, bool end) { ++g_grown; CHECK(self == g_self && place == g_place && x == g_value && n == g_number && !end); }
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCOptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCOptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@IAEXPAVCOptimisedVertex@QuadricOptimiserInternals@@ABV34@ABU__false_type@2@I_N@Z=@Grow@28")
extern "C" void __fastcall Function(Vec* self, void*, Vertex* place, unsigned int n, const Vertex* x);
#pragma comment(linker, "/alternatename:@Function@20=?_M_fill_insert@?$vector@VCOptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCOptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXPAVCOptimisedVertex@QuadricOptimiserInternals@@IABV34@@Z")
int main()
{
    CHECK(sizeof(Vertex) == 0xB8);
    for (int turn = 0; turn < 3000; ++turn) {
        static Vertex c[12]; int size = Random(8), room = size + Random(5), at = Random(size + 1), n = Random(5), key[20], i; FreshHeap(); g_owners = 0; memset(c, 0x5B, sizeof c);
        for (i = 0; i < size; ++i) Make(&c[i], key[i] = Some());
        Vertex other; int k = Some(); Make(&other, k); const Vertex* x = &other; if (size && Random(3) == 0) { int s = Random(size); x = &c[s]; k = key[s]; }      // the value may be an element
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; g_self = &v; g_place = c + at; g_value = x; g_number = n; g_grown = 0;
        Function(&v, 0, c + at, n, x); CHECK(g_grown == (n && size + n > room)); CHECK(v.First == (char*)c && v.End == (char*)(c + room));
        if (!g_grown) { for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n; }
        CHECK(v.Last == (char*)(c + size) && g_owners == 3 * size + 3 && c[size].Plain[0] == 0x5B5B5B5B);
        for (i = 0; i < size; ++i) CHECK(Is(&c[i], key[i]));
        for (i = 0; i < size; ++i) { VertexEnd(&c[i]); for (int q = i + 1; q < size; ++q) CHECK(Is(&c[q], key[q])); } VertexEnd(&other); HeapIsEmpty();
    }
    printf(g_fails ? "00ad85d0_TEST FAIL\n" : "00ad85d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
