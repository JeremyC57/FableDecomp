// Behaviour test for 0x00BEF9C0: std::vector<pair<pair<long, long>, CEngineTextureDecal> >::push_back
// With room the key and the decal are copied to the end; a full vector hands the end, the entry, 1 and "at the end" to _M_insert_overflow.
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
extern "C" void __fastcall Function(Vec* self, void*, const Entry* x);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@QAEXABU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@2@@Z")
static int g_grown; static const void* g_x;
extern "C" Blends* __fastcall CopyBlends(Blends* self, void*, const Blends* x) { ++g_copies; int n = x->Last - x->First; self->First = n ? (Blend*)malloc(n * sizeof(Blend)) : 0; self->Last = self->End = self->First + n; if (n) memcpy(self->First, x->First, n * sizeof(Blend)); return self; }
#pragma comment(linker, "/alternatename:??0?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@ABV01@@Z=@CopyBlends@12")
extern "C" void __fastcall Overflow(Vec* self, void*, char* position, const void* x, const void* tag, unsigned int n, bool atEnd) { ++g_grown; CHECK(position == self->Last && x == g_x && tag != 0 && n == 1 && atEnd); }
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@IAEXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@2@ABU32@ABU__false_type@2@I_N@Z=@Overflow@28")
int main()
{
    Blend b[3]; Entry x; x.First = 31; x.Second = 32; SetDecal(&x.Value, 5, b); g_x = &x; for (int have = 0; have < 4; ++have) { Entry a[4]; memset(a, 0x5B, sizeof a); Vec v = { (char*)a, (char*)(a + have), (char*)(a + 3) }; g_copies = g_grown = 0; Fresh(); Poison(); Function(&v, 0, &x); bool full = have == 3; CHECK(g_grown == full && g_copies == !full); CHECK(v.First == (char*)a && v.Last == (char*)(a + (full ? 3 : have + 1)) && v.End == (char*)(a + 3)); for (int i = 0; i < 4; ++i) CHECK(i == have && !full ? a[i].First == 31 && a[i].Second == 32 && SameDecal(a[i].Value, x.Value) : a[i].First == 0x5B5B5B5B); }
    printf(g_fails ? "00bef9c0_TEST FAIL\n" : "00bef9c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
