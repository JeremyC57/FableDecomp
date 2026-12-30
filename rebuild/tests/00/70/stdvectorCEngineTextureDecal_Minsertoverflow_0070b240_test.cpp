// Behaviour test for 0x0070B240: std::vector<CEngineTextureDecal>::_M_insert_overflow
// A new block of twice the size, or of the size and the new decals; prefix, n copies of x and, unless appending, the suffix; every old list and the old block are freed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct Blend { long Texture; long Type; long Diffuse; long Specular; }; struct Blends { Blend* First; Blend* Last; Blend* End; }; struct Decal { long Texture; long Id; Blends List; };
static int g_copies;
static void SetDecal(Decal* d, int k, Blend* blends) { d->Texture = 100 + k; d->Id = 200 + k; d->List.First = blends; d->List.Last = blends + 1 + k % 3; d->List.End = d->List.Last; for (int i = 0; i < 3; ++i) { blends[i].Texture = 1000 * k + i; blends[i].Type = i; blends[i].Diffuse = 7 * k; blends[i].Specular = ~k; } }
static bool SameBlends(const Blends& a, const Blends& b) { int n = b.Last - b.First; return a.Last - a.First == n && (n == 0 || a.First != b.First) && !memcmp(a.First, b.First, n * sizeof(Blend)); }
static bool SameDecal(const Decal& a, const Decal& b) { return a.Texture == b.Texture && a.Id == b.Id && SameBlends(a.List, b.List); }

extern "C" void __fastcall Function(Vec* self, void*, Decal* position, const Decal* x, const void* tag, unsigned int n, bool atEnd);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert_overflow@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXPAVCEngineTextureDecal@@ABV3@ABU__false_type@2@I_N@Z")
extern "C" Blend* __fastcall CopyBlend(Blend* self, void*, const Blend* x) { ++g_copies; memcpy(self, x, sizeof *self); return self; }
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@CopyBlend@12")
extern "C" void __fastcall ClearAll(Vec* self) { for (Decal* d = (Decal*)self->First; d != (Decal*)self->Last; ++d) free(d->List.First); if (self->First) free(self->First); }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXXZ=@ClearAll@4")
int main()
{
    static Blend b[6][3];
    for (int have = 0; have < 4; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n < 5; ++n) for (int end = 0; end < 2; ++end) {
        Decal a[4], x; int i; for (i = 0; i < 4; ++i) SetDecal(&a[i], i, b[i]); SetDecal(&x, 5, b[5]); Vec v = { have ? (char*)a : 0, (have ? (char*)a : 0) + 20 * have, (have ? (char*)a : 0) + 20 * have }; Decal* old = have ? a : 0; int room = have + (have > n ? have : n), count = at + n + (end ? 0 : have - at);
        g_copies = 0; Fresh(); Poison(); Function(&v, 0, old + at, &x, 0, n, end != 0); CHECK(g_mallocs == count + (room != 0)); CHECK(v.First == (room ? g_heap + 0x4000 : 0) && v.Last == v.First + 20 * count && v.End == v.First + 20 * room);
        Decal* p = (Decal*)v.First; for (i = 0; i < at; ++i) CHECK(SameDecal(p[i], a[i])); for (i = 0; i < n; ++i) CHECK(SameDecal(p[at + i], x)); if (!end) for (i = at; i < have; ++i) CHECK(SameDecal(p[n + i], a[i])); CHECK(g_frees == have + (have != 0)); for (i = 0; i < have; ++i) CHECK(g_freed[i] == b[i]); if (have) CHECK(g_freed[have] == a);
    }
    printf(g_fails ? "0070b240_TEST FAIL\n" : "0070b240_TEST PASS\n");
    return g_fails ? 1 : 0;
}
