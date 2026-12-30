// Behaviour test for 0x006E54D0: CLipSyncFrameData::~CLipSyncFrameData()
// Every symbol goes, first to last, then the block; without a block nothing is freed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??4?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAEAAV01@ABV01@@Z=_Unused")
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct Phoneme { long Symbol; long A; long B; }; struct Frame { Phoneme* First; Phoneme* Last; Phoneme* End; }; static int g_live, g_blocks;       // how many symbols and phoneme lists there are
extern "C" long* __fastcall CopySymbol(long* self, void*, const long* x) { ++g_live; CHECK(*x != 0); *self = *x; return self; }
extern "C" void __fastcall FreeSymbol(long* self) { --g_live; CHECK(*self != 0); *self = 0; }
static void SetFrame(Frame* f, int k) { int n = k % 3 + 1; f->First = (Phoneme*)malloc(n * 12); f->Last = f->End = f->First + n; for (int i = 0; i < n; ++i) { f->First[i].Symbol = 10 * k + i + 1; f->First[i].A = k; f->First[i].B = ~k; ++g_live; } }
static bool Is(const Frame& f, int k) { int n = k % 3 + 1; if (f.Last - f.First != n) return false; for (int i = 0; i < n; ++i) if (f.First[i].Symbol != 10 * k + i + 1 || f.First[i].A != k || f.First[i].B != ~k) return false; return true; }

extern "C" void __fastcall Function(Frame* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CLipSyncFrameData@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeSymbol@4")
int main()
{
    for (int k = 0; k < 3; ++k) { Frame f; Fresh(); g_live = 0; SetFrame(&f, k); Phoneme* block = f.First; Poison(); Function(&f); CHECK(g_live == 0 && g_frees == 1 && g_freed[0] == block); for (int i = 0; i <= k; ++i) CHECK(block[i].Symbol == 0); }
    Frame e = { 0, 0, 0 }; Fresh(); g_live = 0; Function(&e); CHECK(g_live == 0 && g_frees == 0);
    printf(g_fails ? "006e54d0_TEST FAIL\n" : "006e54d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
