// Behaviour test for 0x0070B1C0: std::vector<CEngineTextureDecal>::_M_clear()
// Up to four decals with and without blends: every blend list is freed once, in order, the own block last; an empty vector frees nothing.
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

extern "C" void __fastcall Function(Vec* self);
#pragma comment(linker, "/alternatename:@Function@4=?_M_clear@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXXZ")
int main()
{
    static char blocks[5][8];
    for (int n = 0; n < 5; ++n) for (int mask = 0; mask < 32; ++mask) { Decal a[5]; int i, count = 0; void* want[8]; for (i = 0; i < 5; ++i) { a[i].Texture = 11; a[i].Id = 12; a[i].List.First = (Blend*)(mask >> i & 1 ? blocks[i] : 0); a[i].List.Last = a[i].List.End = (Blend*)3; if (i < n && a[i].List.First) want[count++] = a[i].List.First; } want[count++] = a; Vec v = { (char*)a, (char*)(a + n), (char*)(a + 5) }; Fresh(); Poison(); Function(&v); CHECK(g_frees == count); for (i = 0; i < count; ++i) CHECK(g_freed[i] == want[i]); }
    Vec e = { 0, 0, 0 }; Fresh(); Poison(); Function(&e); CHECK(g_frees == 0);
    printf(g_fails ? "0070b1c0_TEST FAIL\n" : "0070b1c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
