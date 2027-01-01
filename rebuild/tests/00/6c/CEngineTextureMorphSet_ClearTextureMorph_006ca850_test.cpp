// Behaviour test for 0x006CA850, CEngineTextureMorphSet::ClearTextureMorph: every morph of the texture goes, the others move down with a blend list of their own. Runs the row's object.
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
struct Morph { int Texture, Id; Vec Blends; };
#pragma comment(linker, "/alternatename:??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z=@OwnerSet@12")
extern "C" void __fastcall Function(Vec* self, void*, int texture);
#pragma comment(linker, "/alternatename:@Function@12=?ClearTextureMorph@CEngineTextureMorphSet@@QAEXJ@Z")
int main()
{
    for (int turn = 0; turn < 3000; ++turn) {
        static Morph m[10]; int n = Random(10), texture = Random(3), left = 0, key[10][3], i; FreshHeap(); g_owners = 0;
        for (i = 0; i < n; ++i) { int t = Random(3), id = Random(1000), b = Some(); m[i].Texture = t; m[i].Id = id; Fill(&m[i].Blends, b); if (t != texture) { key[left][0] = t; key[left][1] = id; key[left++][2] = b; } }
        Vec v = { (char*)m, (char*)(m + n), (char*)(m + 10) }; int before = g_frees;
        Function(&v, 0, texture); CHECK(v.First == (char*)m && v.Last == (char*)(m + left) && v.End == (char*)(m + 10));
        for (i = 0; i < left; ++i) CHECK(m[i].Texture == key[i][0] && m[i].Id == key[i][1] && ValueOf(&m[i].Blends) == key[i][2]);
        for (i = 0; i < left; ++i) { for (int q = i; q < left; ++q) CHECK(ValueOf(&m[q].Blends) == key[q][2]); Empty(&m[i].Blends); }
        HeapIsEmpty();                                                                   // the lists of the morphs that went are freed, each once
    }
    printf(g_fails ? "006ca850_TEST FAIL\n" : "006ca850_TEST PASS\n");
    return g_fails ? 1 : 0;
}
