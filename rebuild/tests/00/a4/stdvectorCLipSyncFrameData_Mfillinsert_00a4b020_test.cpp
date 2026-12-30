// Behaviour test for 0x00A4B020: std::vector<CLipSyncFrameData>::_M_fill_insert
// n copies of a frame at every place of vectors of none to four frames, with room and without; the frames behind move up, and no symbol or block is lost or freed twice.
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

extern "C" void __fastcall Function(Vec* self, void*, Frame* position, unsigned int n, const Frame* x);
#pragma comment(linker, "/alternatename:@Function@20=?_M_fill_insert@?$vector@VCLipSyncFrameData@@V?$allocator@VCLipSyncFrameData@@@std@@@std@@QAEXPAVCLipSyncFrameData@@IABV3@@Z")
extern "C" Frame* __fastcall Assign(Frame* self, void*, const Frame* x)
{
    if (self == x) return self; for (Phoneme* p = self->First; p != self->Last; ++p) FreeSymbol(&p->Symbol); if (self->First) free(self->First); int n = x->Last - x->First; self->First = n ? (Phoneme*)malloc(n * 12) : 0; self->Last = self->End = self->First + n; for (int i = 0; i < n; ++i) { self->First[i] = x->First[i]; ++g_live; } return self;
}
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopySymbol@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeSymbol@4")
#pragma comment(linker, "/alternatename:??4?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
int main()
{
    for (int have = 0; have < 5; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n < 5; ++n) for (int room = have; room < 10; ++room) {
        Fresh(); g_live = 0; g_on = 1; static Frame a[10]; memset(a, 0x5B, sizeof a); Frame x; int i; for (i = 0; i < have; ++i) SetFrame(&a[i], i); SetFrame(&x, 7); Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }; bool grows = room - have < n; int mallocs = g_mallocs; Poison(); Function(&v, 0, a + at, n, &x);
        CHECK(v.Last == v.First + 12 * (have + n)); CHECK((v.First == (char*)a) == !grows); CHECK(v.End == v.First + 12 * (grows ? have + (have > n ? have : n) : room)); Frame* p = (Frame*)v.First; int symbols = 2; CHECK(Is(x, 7)); for (i = 0; i < have + n; ++i) { int k = i < at ? i : i < at + n ? 7 : i - n; CHECK(Is(p[i], k)); symbols += k % 3 + 1; } CHECK(g_live == symbols);
        CHECK(g_mallocs - g_frees == have + n + 1 + (grows ? 0 : 0)); if (n == 0) CHECK(g_mallocs == mallocs); if (!grows) for (i = have + n; i < 10; ++i) CHECK((long)a[i].First == 0x5B5B5B5B); for (i = 1; i < have + n; ++i) CHECK(p[i].First != p[i - 1].First);
    }
    printf(g_fails ? "00a4b020_TEST FAIL\n" : "00a4b020_TEST PASS\n");
    return g_fails ? 1 : 0;
}
