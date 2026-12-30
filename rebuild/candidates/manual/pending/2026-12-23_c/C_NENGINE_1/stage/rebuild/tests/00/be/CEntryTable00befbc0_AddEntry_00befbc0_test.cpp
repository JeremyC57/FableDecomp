// Behaviour test for 0x00BEFBC0: CVectorMap<pair<long, long>, CEngineTextureDecal, ..>::Insert
// Key and decal go to push_back as one entry, whose copy of the blends is released afterwards; the map is marked as unsorted.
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
struct Entry { long First; long Second; Decal Value; };
extern "C" void __fastcall Function(char* map, void*, const long* key, const Decal* value);
#pragma comment(linker, "/alternatename:@Function@16=?Insert@?$CVectorMap@U?$pair@JJ@std@@VCEngineTextureDecal@@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@@QAEXABU?$pair@JJ@std@@ABVCEngineTextureDecal@@@Z")
static char g_map[0x14]; static int g_pushed; static const Decal* g_value;
extern "C" Blends* __fastcall CopyBlends(Blends* self, void*, const Blends* x) { ++g_copies; int n = x->Last - x->First; self->First = n ? (Blend*)malloc(n * sizeof(Blend)) : 0; self->Last = self->End = self->First + n; if (n) memcpy(self->First, x->First, n * sizeof(Blend)); return self; }
#pragma comment(linker, "/alternatename:??0?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@ABV01@@Z=@CopyBlends@12")
extern "C" void __fastcall Push(char* map, void*, const Entry* x) { ++g_pushed; CHECK(map == g_map && x->First == 41 && x->Second == 42 && SameDecal(x->Value, *g_value)); CHECK(g_frees == 0 && g_map[0xD] == 0); }
#pragma comment(linker, "/alternatename:?push_back@?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@QAEXABU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@2@@Z=@Push@12")
int main()
{
    long key[2] = { 41, 42 }; Blend b[3]; for (int k = 0; k < 3; ++k) { Decal d; SetDecal(&d, k, b); if (k == 2) d.List.First = d.List.Last = d.List.End = 0; g_value = &d; memset(g_map, 0, sizeof g_map); g_pushed = g_copies = 0; Fresh(); Poison(); Function(g_map, 0, key, &d); CHECK(g_pushed == 1 && g_copies == 1 && g_mallocs == (k < 2) && g_frees == (k < 2)); for (int i = 0; i < 0x14; ++i) CHECK(g_map[i] == (i == 0xD)); if (k < 2) CHECK(g_freed[0] == g_heap + 0x4000); }
    printf(g_fails ? "00befbc0_TEST FAIL\n" : "00befbc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
