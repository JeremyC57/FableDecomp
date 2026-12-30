// Behaviour test for 0x0075F860: std::vector<CKeyCamera>::_M_insert_overflow
// A new block of twice the size, or of the size and the new keys; prefix, n copies of x and, unless appending, the suffix; every old name and the old block are released.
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

extern "C" void __fastcall Function(Vec* self, void*, Key* position, const Key* x, const void* tag, unsigned int n, bool atEnd);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert_overflow@?$vector@VCKeyCamera@CTCCameraPointScriptedSpline@@V?$allocator@VCKeyCamera@CTCCameraPointScriptedSpline@@@std@@@std@@IAEXPAVCKeyCamera@CTCCameraPointScriptedSpline@@ABV34@ABU__false_type@2@I_N@Z")
int main()
{
    for (int have = 0; have < 5; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n < 6; ++n) for (int end = 0; end < 2; ++end) {
        Key a[5], x; int i; for (i = 0; i < 5; ++i) SetKey(&a[i], i); SetKey(&x, 9); Key* old = have ? a : 0; Vec v = { (char*)old, (char*)(old + have), (char*)(old + have) }; int room = have + (have > n ? have : n), count = at + n + (end ? 0 : have - at);
        g_copies = g_gone = 0; Fresh(); Poison(); Function(&v, 0, old + at, &x, 0, n, end != 0); CHECK(g_copies == count && g_gone == have && g_mallocs == (room != 0) && g_size == 56u * room && g_frees == (have != 0)); if (have) CHECK(g_freed[0] == a); CHECK(v.First == (room ? g_heap + 0x4000 : 0) && v.Last == v.First + 56 * count && v.End == v.First + 56 * room);
        Key* p = (Key*)v.First; for (i = 0; i < at; ++i) CHECK(Is(p[i], i)); for (i = 0; i < n; ++i) CHECK(Is(p[at + i], 9)); if (!end) for (i = at; i < have; ++i) CHECK(Is(p[n + i], i)); for (i = 0; i < 5; ++i) CHECK((a[i].Name == 0) == (i < have)); CHECK(Is(x, 9));
    }
    printf(g_fails ? "0075f860_TEST FAIL\n" : "0075f860_TEST PASS\n");
    return g_fails ? 1 : 0;
}
