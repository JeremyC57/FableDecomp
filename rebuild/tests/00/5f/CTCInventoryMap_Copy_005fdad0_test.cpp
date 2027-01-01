// Behaviour test for 0x005FDAD0, CTCInventoryMap::Copy: three name lists and one list of numbers become copies with strings of their own, the old names destroyed. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// CCharString / CWideString: four bytes; the stand-ins count the strings that live and refuse a dead one
struct Str { const char* Text; }; static int g_strings; static const char* const GONE = (const char*)0xDEAD0003;
extern "C" void* __fastcall StrEmpty(Str* s) { s->Text = ""; ++g_strings; return s; }
extern "C" void* __fastcall StrCopy(Str* s, void*, const Str* x) { CHECK(x->Text != GONE); s->Text = x->Text; ++g_strings; return s; }
extern "C" void* __fastcall StrMake(Str* s, void*, const char* text, long) { s->Text = text; ++g_strings; return s; }
extern "C" void __fastcall StrDtor(Str* s) { CHECK(s->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = GONE; --g_strings; }
extern "C" void* __fastcall StrSet(Str* s, void*, const Str* x) { CHECK(s->Text != GONE && x->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = x->Text; return s; }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@StrCopy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@StrDtor@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@StrSet@12")
static const char* const g_text[6] = { "", "a", "bb", "ccc", "dddd", "eeeee" };
// the growth of a vector of strings, called by itself: room for twice the size (or size + n), every string moves with its count right, the old strings destroyed and their block freed once; without memory nothing is written to address 0
extern "C" void __fastcall Grow(Vec* self, void*, Str* place, const Str* x, const void* tag, unsigned int n, bool end);
static void GrowthTest()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, len = size + (size > n ? size : n); const char* key[16]; bool end = at == size && Random(2); FreshHeap(); g_strings = 0;
        Str* c = size || Random(2) ? (Str*)malloc(4 * size + 4 * Random(2)) : 0, other; StrMake(&other, 0, g_text[Random(6)], 0); for (i = 0; i < size; ++i) StrMake(&c[i], 0, key[i] = g_text[Random(6)], 0);
        const Str* x = &other; if (size && Random(3) == 0) x = c + Random(size); const char* k = x->Text; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int before = g_frees;
        Grow(&v, 0, c + at, x, 0, n, end); Str* d = (Str*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 4 * (unsigned)len && (!d || EndIsClean(d)) && g_strings == size + 1);
        if (v.Last == (char*)(d + size) && d) for (i = 0; i < size; ++i) { CHECK(d[i].Text == key[i]); StrDtor(&d[i]); } StrDtor(&other); CHECK(g_strings == 0); free(d); HeapIsEmpty();
    }
    Str x; FreshHeap(); g_strings = 0; StrMake(&x, 0, g_text[2], 0); Vec v = { 0, 0, 0 }; g_refuse = 0; Grow(&v, 0, 0, &x, 0, 1, true); CHECK(v.First == 0 && v.Last == (char*)4 && v.End == (char*)4 && g_strings == 1); HeapIsEmpty();
}
static int Length(const Vec* v) { return (v->Last - v->First) / 4; }
static void Drop(Vec* v) { for (char* p = v->First; p != v->Last; p += 4) StrDtor((Str*)p); free(v->First); }
static const void* g_from; static int g_calls; extern "C" void __fastcall BaseCopy(void*, void*, const void* from) { CHECK(from == g_from); ++g_calls; }
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=@BaseCopy@12")
static void Names(Vec* v, int* key, int n) { int room = n + Random(4); v->First = room ? (char*)malloc(4 * room) : 0; v->Last = v->First + 4 * n; v->End = v->First + 4 * room; for (int i = 0; i < n; ++i) { key[i] = Random(6); StrMake((Str*)v->First + i, 0, g_text[key[i]], 0); } }
extern "C" void __fastcall Function(void* self, void*, const void* other);
#pragma comment(linker, "/alternatename:@Function@12=?Copy@CTCInventoryMap@@UAEXABVCTCBase@@@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@IAEXPAVCWideString@@ABV3@ABU__false_type@2@I_N@Z")
int main()
{
    for (int turn = 0; turn < 800; ++turn) {
        static char a[0x180], b[0x180]; int key[3][12], old[12], n[3], k, i, all = 0; static int numbers[12], before[12]; FreshHeap(); g_strings = 0; g_calls = 0; g_from = b; memset(a, 0, sizeof a); memset(b, 0, sizeof b);
        for (k = 0; k < 3; ++k) { Names(&At<Vec>(a, 0x150 + 12 * k), old, Random(12)); all += n[k] = Random(12); Names(&At<Vec>(b, 0x150 + 12 * k), key[k], n[k]); }
        Vec *d = &At<Vec>(a, 0x174), *s = &At<Vec>(b, 0x174); int m = Random(12), q = Random(12); for (i = 0; i < 12; ++i) numbers[i] = Random(1000), before[i] = -1; s->First = (char*)numbers; s->Last = s->End = (char*)(numbers + m); d->First = q ? (char*)malloc(4 * q) : 0; d->Last = d->End = d->First + 4 * q;
        Function(a, 0, b); CHECK(g_calls == 1 && g_strings == 2 * all && Length(d) == m && (!m || !memcmp(d->First, numbers, 4 * m)));
        for (k = 0; k < 3; ++k) for (int o = 0; o < 2; ++o) { Vec* v = &At<Vec>(o ? b : a, 0x150 + 12 * k); CHECK(Length(v) == n[k] && v->Last <= v->End && SizeOf(v->First) == (unsigned)(v->End - v->First)); if (Length(v) == n[k]) for (i = 0; i < n[k]; ++i) CHECK(At<Str>(v->First, 4 * i).Text == g_text[key[k][i]]); Drop(v); }
        CHECK(g_strings == 0); free(d->First); HeapIsEmpty();
    }
    GrowthTest();
    printf(g_fails ? "005fdad0_TEST FAIL\n" : "005fdad0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
