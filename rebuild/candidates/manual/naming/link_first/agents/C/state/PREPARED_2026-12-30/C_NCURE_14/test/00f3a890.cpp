// Links the row's object: CRangeCompressor::CalcBestCompressionForBlock(values, bytes, entry). Five ways are tried: as it is, redundant bits stripped, the same and then the smallest value taken off, the smallest value taken off, the same and then the
// redundant bits stripped; the smallest one by header and packed words wins, the first of equals. The answer is its size, the entry its flags with the numbers they name and the bits per value. The test does the five ways by itself.
// The vector functions the object calls are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Vec { unsigned long *first, *last, *end; };
struct Entry { unsigned long Flags; long Bits; unsigned long Bias; long Shift; unsigned long Shuffle, Or; };
extern "C" Vec* __fastcall Assign(Vec* self, int, const Vec* other) { int i, n = (int)(other->last - other->first); if (self == other) return self; unsigned long* p = n ? (unsigned long*)malloc(n * 4) : 0; for (i = 0; i < n; ++i) p[i] = other->first[i]; free(self->first); self->first = p; self->last = self->end = p + n; return self; }
extern "C" void __fastcall Fill(Vec* self, int, unsigned long* at, unsigned int n, const unsigned long* value) { unsigned int i, had = self->last - self->first; CHECK(at == self->last && n > 0); unsigned long* p = (unsigned long*)malloc((had + n) * 4); for (i = 0; i < had + n; ++i) p[i] = i < had ? self->first[i] : *value; free(self->first); self->first = p; self->last = self->end = p + had + n; }
extern "C" unsigned long Masks[5] = { 0, 0xFF, 0xFFFF, 0xFFFFFF, 0xFFFFFFFF };
extern "C" long __fastcall Row(void* self, int, const Vec* values, long bytes, Entry* entry);
#pragma comment(linker, "/alternatename:@Row@20=?CalcBestCompressionForBlock@CRangeCompressor@@AAEJABV?$CArray@K@@JAAUCScriptEntry@1@@Z")
#pragma comment(linker, "/alternatename:??4?$vector@KV?$allocator@K@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@KV?$allocator@K@std@@@std@@QAEXPAKIABK@Z=@Fill@20")
#pragma comment(linker, "/alternatename:?BlockSizeMasks@CRangeCompressor@@0PAKA=_Masks")
enum { MOST = 40 }; static int g_n = 0; static long g_bytes = 0;
static int Bits(const unsigned long* v) { unsigned long all = 0; int i, b = 0; for (i = 0; i < g_n; ++i) all |= v[i]; while (all) { ++b; all >>= 1; } return b; }
static long Size(const unsigned long* v, const Entry& e) { long s = 2; if (e.Flags & 0x11) s += g_bytes; if (e.Flags & 2) ++s; if (e.Flags & 4) s += g_bytes; if (e.Flags & 8) s += g_bytes; return s + (g_n * Bits(v) + 31) / 32 * 4; }
static void Strip(const unsigned long* v, unsigned long* to, Entry* e)
{
    unsigned long mask = Masks[g_bytes], set = mask, clear = mask, used; int i, b, low = -1, high = -1; for (i = 0; i < g_n; ++i) { set &= v[i]; clear &= ~v[i]; } used = mask & ~(set | clear);
    for (i = 0; i < g_n; ++i) { int out = 0; to[i] = 0; for (b = 0; b < 32; ++b) if (used >> b & 1) to[i] |= (v[i] >> b & 1) << out++; }
    if (set) { e->Flags |= 8; e->Or = set; } for (b = 0; b < 32; ++b) if (used >> b & 1) { if (low < 0) low = b; high = b; } if (low < 0) return; if (used >> low != (2ul << (high - low)) - 1) { e->Flags |= 4; e->Shuffle = used; e->Flags &= ~2; } else if (low > 0) { e->Flags |= 2; e->Shift = low; }
}
static void TakeOff(const unsigned long* v, unsigned long* to, Entry* e)
{
    unsigned long low = v[0], high = v[0], bias; long slow = (long)v[0], shigh = slow; int i; for (i = 0; i < g_n; ++i) { if (v[i] < low) low = v[i]; if (v[i] > high) high = v[i]; if ((long)v[i] < slow) slow = (long)v[i]; if ((long)v[i] > shigh) shigh = (long)v[i]; }
    bias = high - low > (unsigned long)shigh - (unsigned long)slow ? (unsigned long)slow & Masks[g_bytes] : low; for (i = 0; i < g_n; ++i) to[i] = (v[i] - bias) & Masks[g_bytes]; e->Bias = bias; if (!(e->Flags & 0x10)) e->Flags |= 1;
}
static unsigned long g_random = 1; static unsigned long Any() { g_random = g_random * 1103515245 + 12345; unsigned long a = g_random >> 16; g_random = g_random * 1103515245 + 12345; return a << 16 ^ g_random >> 8; }
int main()
{
    int round, i, won[5] = { 0, 0, 0, 0, 0 }; long bytes;
    for (round = 0; round < 6000; ++round) for (bytes = 1; bytes <= 4; bytes *= 2) {
        NewHeap(); g_bytes = bytes; g_n = 1 + round % MOST; unsigned long mask = Masks[bytes], a[5][MOST], keep = Any() & (round % 3 ? Any() : 0xFFFFFFFF) & (round % 7 < 3 ? 0xFFFFFFFF : 0x3FFFul << round % 20), base = Any(); Entry e[5], got; int kind = round % 5; Vec v; v.first = (unsigned long*)malloc(g_n * 4); v.last = v.end = v.first + g_n;
        for (i = 0; i < g_n; ++i) { unsigned long x = Any(); a[0][i] = v.first[i] = mask & (kind == 0 ? x : kind == 1 ? (x & keep) | (base & ~keep) : kind == 2 ? base + (x & 15) : kind == 3 ? (base & ~keep) | (keep & x & 0xF0F0F0) : (unsigned long)((long)(x & 63) - 20)); }
        e[0].Flags = bytes == 2 ? 0x20 : bytes == 4 ? 0x40 : 0; e[1] = e[0]; Strip(a[0], a[1], &e[1]); e[2] = e[1]; TakeOff(a[1], a[2], &e[2]); e[3] = e[0]; e[3].Flags |= 0x10; TakeOff(a[0], a[3], &e[3]); e[4] = e[3]; Strip(a[3], a[4], &e[4]);
        long best = Size(a[0], e[0]); int at = 0; for (i = 1; i < 5; ++i) if (Size(a[i], e[i]) < best) { best = Size(a[i], e[i]); at = i; } ++won[at]; const Entry& w = e[at]; int live = Live();
        long r = Row(&g_n, 0, &v, bytes, &got); CHECK(r == best && got.Flags == w.Flags && got.Bits == Bits(a[at])); CHECK((!(w.Flags & 0x11) || got.Bias == w.Bias) && (!(w.Flags & 2) || got.Shift == w.Shift) && (!(w.Flags & 4) || got.Shuffle == w.Shuffle) && (!(w.Flags & 8) || got.Or == w.Or));
        CHECK(Live() == live && g_wrong == 0); for (i = 0; i < g_n; ++i) CHECK(v.first[i] == a[0][i]);
    }
    for (i = 0; i < 5; ++i) CHECK(won[i] > 20); if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f3a890_TEST PASS\n");
    return 0;
}
