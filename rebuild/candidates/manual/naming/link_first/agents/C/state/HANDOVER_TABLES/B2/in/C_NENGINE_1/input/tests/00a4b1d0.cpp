// Behaviour test for 0x00A4B1D0: std::vector<CLipSyncFrameData>::resize(size_type)
// From none to four frames to none to six: frames beyond the new size are released, new ones are empty.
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
struct Phoneme { long Symbol; long A; long B; }; struct Frame { Phoneme* First; Phoneme* Last; Phoneme* End; }; static int g_live, g_blocks;       // how many symbols and phoneme lists there are
extern "C" long* __fastcall CopySymbol(long* self, void*, const long* x) { ++g_live; CHECK(*x != 0); *self = *x; return self; }
extern "C" void __fastcall FreeSymbol(long* self) { --g_live; CHECK(*self != 0); *self = 0; }
static void SetFrame(Frame* f, int k) { int n = k % 3 + 1; f->First = (Phoneme*)malloc(n * 12); f->Last = f->End = f->First + n; for (int i = 0; i < n; ++i) { f->First[i].Symbol = 10 * k + i + 1; f->First[i].A = k; f->First[i].B = ~k; ++g_live; } }
static bool Is(const Frame& f, int k) { int n = k % 3 + 1; if (f.Last - f.First != n) return false; for (int i = 0; i < n; ++i) if (f.First[i].Symbol != 10 * k + i + 1 || f.First[i].A != k || f.First[i].B != ~k) return false; return true; }

extern "C" void __fastcall Function(Vec* self, void*, unsigned int size);
#pragma comment(linker, "/alternatename:@Function@12=?resize@?$vector@VCLipSyncFrameData@@V?$allocator@VCLipSyncFrameData@@@std@@@std@@QAEXI@Z")
extern "C" Frame* __fastcall Assign(Frame* self, void*, const Frame* x)
{
    if (self == x) return self; for (Phoneme* p = self->First; p != self->Last; ++p) FreeSymbol(&p->Symbol); if (self->First) free(self->First); int n = x->Last - x->First; self->First = n ? (Phoneme*)malloc(n * 12) : 0; self->Last = self->End = self->First + n; for (int i = 0; i < n; ++i) { self->First[i] = x->First[i]; ++g_live; } return self;
}
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopySymbol@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeSymbol@4")
#pragma comment(linker, "/alternatename:??4?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
int main()
{
    for (int have = 0; have < 5; ++have) for (int size = 0; size < 7; ++size) for (int room = have; room < 8; ++room) {
        Fresh(); g_live = 0; g_on = 1; static Frame a[8]; memset(a, 0x5B, sizeof a); int i; for (i = 0; i < have; ++i) SetFrame(&a[i], i); Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }; Poison(); Function(&v, 0, size); CHECK(v.Last == v.First + 12 * size && (v.First == (char*)a) == (size <= room)); Frame* p = (Frame*)v.First; int symbols = 0;
        for (i = 0; i < size; ++i) if (i < have) { CHECK(Is(p[i], i)); symbols += i % 3 + 1; } else CHECK(p[i].First == 0 && p[i].Last == 0 && p[i].End == 0); CHECK(g_live == symbols);
    }
    printf(g_fails ? "00a4b1d0_TEST FAIL\n" : "00a4b1d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
