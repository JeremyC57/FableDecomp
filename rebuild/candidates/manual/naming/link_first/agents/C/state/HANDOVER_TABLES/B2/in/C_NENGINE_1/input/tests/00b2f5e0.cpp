// Behaviour test for 0x00B2F5E0: std::map<pair<long, long>, CEngineTextureMorph>::operator[]
// A known key gives its record; a new one is put in with an empty record before the first key that is not less, also behind the last one.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=_Unused")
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
struct Pair { long First; long Second; };
struct TNode { bool Color; TNode* Parent; TNode* Left; TNode* Right; Pair Key; Decal Value; }; struct Tree { TNode* Header; unsigned int Count; };
extern "C" Decal* __fastcall Function(Tree* self, void*, const Pair* key);
#pragma comment(linker, "/alternatename:@Function@12=??A?$map@U?$pair@JJ@std@@VCEngineTextureMorph@@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAEAAVCEngineTextureMorph@@ABU?$pair@JJ@1@@Z")
static TNode g_header, g_nodes[6], g_new; static Tree g_tree = { &g_header, 6 }; static TNode* g_bound; static const Pair* g_key; static int g_inserted;
extern "C" TNode* __fastcall LowerBound(Tree* self, void*, const Pair* key) { CHECK(self == &g_tree && key == g_key); return g_bound; }
struct Value { Pair Key; Decal Morph; };
extern "C" TNode** __fastcall Insert(Tree* self, void*, TNode** result, TNode* position, const Value* x) { ++g_inserted; CHECK(self == &g_tree && position == g_bound && x->Key.First == g_key->First && x->Key.Second == g_key->Second); CHECK(x->Morph.Texture == 0 && x->Morph.Id == 0 && x->Morph.List.First == 0 && x->Morph.List.Last == 0 && x->Morph.List.End == 0); *result = &g_new; return result; }
#pragma comment(linker, "/alternatename:?_M_lower_bound@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@ABU?$pair@JJ@2@@Z=@LowerBound@12")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@2@U32@ABU?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@@Z=@Insert@20")
int main()
{
    static const Pair keys[] = { { -3, 9 }, { 0, -4 }, { 0, 0 }, { 0, 5 }, { 2, -9 }, { 2, 1 } }; int i; for (i = 0; i < 6; ++i) g_nodes[i].Key = keys[i];
    for (int a = -4; a < 5; ++a) for (int b = -10; b < 11; ++b) { Pair k = { a, b }; g_key = &k; g_bound = &g_header; bool known = false; for (i = 6; i--; ) if (keys[i].First > a || (keys[i].First == a && keys[i].Second >= b)) g_bound = &g_nodes[i]; if (g_bound != &g_header) known = g_bound->Key.First == a && g_bound->Key.Second == b; g_inserted = 0; Fresh(); Poison(); CHECK(Function(&g_tree, 0, &k) == (known ? &g_bound->Value : &g_new.Value)); CHECK(g_inserted == !known && g_mallocs == g_frees); }
    printf(g_fails ? "00b2f5e0_TEST FAIL\n" : "00b2f5e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
