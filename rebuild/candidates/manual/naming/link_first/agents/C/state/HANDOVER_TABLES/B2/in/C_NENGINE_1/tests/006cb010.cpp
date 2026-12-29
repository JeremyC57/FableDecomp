// Behaviour test for 0x006CB010: std::vector<CCompositeBlendDesc>::push_back
// The blend goes to the end; a full vector gets a block of twice the size (one place for none), the old block is freed.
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

extern "C" void __fastcall Function(Blends* self, void*, const Blend* x);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEXABVCCompositeBlendDesc@@@Z")
int main()
{
    for (int have = 0; have < 5; ++have) for (int room = have; room < 6; ++room) {
        Blend a[6]; int i; for (i = 0; i < 6; ++i) { a[i].Texture = 10 * i; a[i].Type = 10 * i + 1; a[i].Diffuse = 10 * i + 2; a[i].Specular = 10 * i + 3; } Blend x = { 91, 92, 93, 94 }; Blends v = { room ? a : 0, (room ? a : 0) + have, (room ? a : 0) + room }; bool full = have == room; int size = full ? have ? 2 * have : 1 : room;
        Fresh(); Poison(); Function(&v, 0, &x); CHECK(g_mallocs == full && g_frees == (full && room)); if (full) CHECK(g_size == 16u * size && (char*)v.First == g_heap + 0x4000); else CHECK(v.First == a); if (g_frees) CHECK(g_freed[0] == a); CHECK(v.Last == v.First + have + 1 && v.End == v.First + size);
        for (i = 0; i < have; ++i) CHECK(v.First[i].Texture == 10 * i && v.First[i].Type == 10 * i + 1 && v.First[i].Diffuse == 10 * i + 2 && v.First[i].Specular == 10 * i + 3); CHECK(!memcmp(v.First + have, &x, sizeof x)); if (!full && have + 1 < 6) CHECK(a[have + 1].Texture == 10 * (have + 1));
    }
    printf(g_fails ? "006cb010_TEST FAIL\n" : "006cb010_TEST PASS\n");
    return g_fails ? 1 : 0;
}
