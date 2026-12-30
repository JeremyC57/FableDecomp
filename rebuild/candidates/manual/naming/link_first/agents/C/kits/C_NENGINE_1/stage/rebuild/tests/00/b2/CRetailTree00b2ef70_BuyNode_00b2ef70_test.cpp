// Behaviour test for 0x00B2EF70: _M_create_node of the tree of map<pair<long, long>, CEngineTextureMorph>
// A node of 44 bytes with the key, the numbers and a copy of the blends at +10h; the links are left alone.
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
struct Value { long First; long Second; Decal Morph; }; struct Node { char Links[0x10]; Value Pair; };
extern "C" Node* __fastcall Function(void* self, void*, const Value* x);
#pragma comment(linker, "/alternatename:@Function@12=?_M_create_node@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@ABU?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@@Z")
extern "C" Blends* __fastcall CopyBlends(Blends* self, void*, const Blends* x) { ++g_copies; int n = x->Last - x->First; self->First = n ? (Blend*)malloc(n * sizeof(Blend)) : 0; self->Last = self->End = self->First + n; if (n) memcpy(self->First, x->First, n * sizeof(Blend)); return self; }
#pragma comment(linker, "/alternatename:??0?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@ABV01@@Z=@CopyBlends@12")
int main()
{
    Blend b[3]; for (int k = 0; k < 3; ++k) { Value x; x.First = 51 + k; x.Second = 61 + k; SetDecal(&x.Morph, k, b); g_copies = 0; Fresh(); Poison(); Node* n = Function(0, 0, &x); CHECK((char*)n == g_heap + 0x4000 && g_mallocs == 2 && g_frees == 0 && g_copies == 1); CHECK(n->Pair.First == 51 + k && n->Pair.Second == 61 + k && SameDecal(n->Pair.Morph, x.Morph) && (char*)n->Pair.Morph.List.First == (char*)n + 64); for (int i = 0; i < 0x10; ++i) CHECK(n->Links[i] == 0x5B); }
    printf(g_fails ? "00b2ef70_TEST FAIL\n" : "00b2ef70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
