// Behaviour test for 0x0075FAE0: std::vector<CKeyCamera>::insert(iterator, const CKeyCamera&)
// Every place in vectors of none to four keys, with and without room, the new key from outside or out of the vector itself; the place of the new key is the answer.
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
struct Key { long Numbers[12]; long Name; long Last; }; static int g_copies, g_gone;
static void SetKey(Key* k, int n) { for (int i = 0; i < 12; ++i) k->Numbers[i] = 100 * n + i; k->Name = 1000 + n; k->Last = 5000 + n; }
static bool Is(const Key& k, int n) { Key w; SetKey(&w, n); return !memcmp(&k, &w, sizeof w); }
extern "C" Key* __fastcall CopyKey(Key* self, void*, const Key* x) { ++g_copies; CHECK(x->Name != 0); memcpy(self, x, sizeof *self); return self; }
extern "C" void __fastcall FreeName(long* name) { ++g_gone; CHECK(*name != 0); *name = 0; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeName@4")
#pragma comment(linker, "/alternatename:??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABV01@@Z=@CopyKey@12")

extern "C" char* __fastcall Function(Vec* self, void*, Key* position, const Key* x);
#pragma comment(linker, "/alternatename:@Function@16=?insert@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@QAEPAVCKeyCamera@CTCCameraPointScriptedSpline@@PAV34@ABV34@@Z")
extern "C" Key* __fastcall Assign(Key* self, void*, const Key* x) { CHECK(self->Name != 0 && x->Name != 0); memcpy(self, x, sizeof *self); return self; }
#pragma comment(linker, "/alternatename:??4CKeyCamera@CTCCameraPointScriptedSpline@@QAEAAV01@ABV01@@Z=@Assign@12")
int main()
{
    for (int have = 0; have < 5; ++have) for (int full = 0; full < 2; ++full) for (int at = 0; at <= have; ++at) for (int from = -1; from < have; ++from) {
        Key a[6], x; int i; for (i = 0; i < 6; ++i) SetKey(&a[i], i); SetKey(&x, 9); Vec v = { (char*)a, (char*)(a + have), (char*)(a + (full ? have : 6)) }; int n = from < 0 ? 9 : from; g_copies = g_gone = 0; Fresh(); Poison(); char* place = Function(&v, 0, a + at, from < 0 ? &x : a + from);
        CHECK(place == v.First + 56 * at && v.Last == v.First + 56 * (have + 1)); CHECK(v.First == (full ? g_heap + 0x4000 : (char*)a) && v.End == v.First + 56 * (full ? have ? 2 * have : 1 : 6)); CHECK(g_copies - g_gone == 1 && g_mallocs == full && g_frees == full);
        Key* p = (Key*)v.First; for (i = 0; i <= have; ++i) CHECK(Is(p[i], i < at ? i : i == at ? n : i - 1)); if (!full && have < 5) CHECK(Is(a[have + 1], have + 1));
    }
    printf(g_fails ? "0075fae0_TEST FAIL\n" : "0075fae0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
