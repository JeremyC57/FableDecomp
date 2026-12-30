// Behaviour test for 0x0070AAF0: std::__uninitialized_fill_n over CEngineTextureDecal
// n decals with the numbers of x and a blend list of their own each; the end is the answer, the place behind it stays as it was.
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

extern "C" Decal* __fastcall Function(Decal* first, unsigned int n, const Decal* x, const void* tag);
#pragma comment(linker, "/alternatename:@Function@16=??$__uninitialized_fill_n@PAVCEngineTextureDecal@@IV1@@std@@YIPAVCEngineTextureDecal@@PAV1@IABV1@ABU__false_type@0@@Z")
extern "C" Blend* __fastcall CopyBlend(Blend* self, void*, const Blend* x) { ++g_copies; memcpy(self, x, sizeof *self); return self; }
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@CopyBlend@12")
int main()
{
    Blend b[3]; for (int k = 0; k < 4; ++k) for (unsigned int n = 0; n < 5; ++n) { Decal x; SetDecal(&x, k, b); if (k == 3) x.List.First = x.List.Last = x.List.End = 0; int each = x.List.Last - x.List.First; Decal d[6]; memset(d, 0x5B, sizeof d); g_copies = 0; Fresh(); Poison(); CHECK(Function(d, n, &x, 0) == d + n); CHECK(g_copies == (int)n * each && g_mallocs == (each ? (int)n : 0)); for (unsigned int i = 0; i < n; ++i) CHECK(SameDecal(d[i], x) && d[i].List.End == d[i].List.Last); CHECK(d[n].Texture == 0x5B5B5B5B); }
    printf(g_fails ? "0070aaf0_TEST FAIL\n" : "0070aaf0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
