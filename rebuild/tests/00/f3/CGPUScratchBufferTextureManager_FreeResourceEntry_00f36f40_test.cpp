// Links the row's object: CGPUScratchBufferTextureManager::FreeResourceEntry(index). The index goes on the list of free slots at +0x34, the entry (0x2C bytes, array at +0x4) loses its texture (Uninitialise, then operator
// delete) and its surface (table entry 0 with 1), and the index leaves the list of its page (0x1C bytes, array at +0x10). Uninitialise is bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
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
struct Longs { long *first, *last, *end; };
struct Entry { unsigned long Used; void* Texture; void* Surface; long Page; unsigned long Rest[7]; };
struct Page { unsigned long a; Longs List; unsigned long Rest[3]; };
struct Manager { void* Table; Entry *Entries, *EntriesLast, *EntriesEnd; Page *Pages, *PagesLast, *PagesEnd; unsigned long Mid[6]; Longs Free; unsigned long After; };
static char g_log[8]; static int g_logs = 0; static void* g_texture = 0; static void Log(char c) { if (g_logs < 7) g_log[g_logs++] = c; g_log[g_logs] = 0; }
extern "C" void __fastcall Uninit(void* self, int) { CHECK(self == g_texture); Log('U'); }
void __cdecl operator delete(void* p) { CHECK(p == g_texture); Log('D'); }
static void* __fastcall EndSurface(void* self, int, unsigned int flags) { CHECK(flags == 1); Log('S'); return self; }
static void* g_table[1] = { (void*)EndSurface }; static struct { void** Table; } g_surface = { g_table };
extern "C" void __fastcall Row(Manager* self, int, long index);
#pragma comment(linker, "/alternatename:@Row@12=?FreeResourceEntry@CGPUScratchBufferTextureManager@@AAEXJ@Z")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=@Uninit@8")
int main()
{
    int bits, n, at, full, i, k;                                                      // n: indices in the page's list, at: the place of the freed one (n: not there)
    for (bits = 0; bits < 4; ++bits) for (n = 0; n < 5; ++n) for (at = 0; at <= n; ++at) for (full = 0; full < 3; ++full) {
        NewHeap(); g_logs = 0; g_log[0] = 0; static Entry entries[4]; static Page pages[3]; Manager m; int texture; long list[6]; std::memset(&m, 0x5A, sizeof(m)); std::memset(entries, 0x5A, sizeof(entries)); std::memset(pages, 0x5A, sizeof(pages));
        g_texture = &texture; m.Entries = entries; m.Pages = pages; entries[2].Texture = bits & 1 ? g_texture : 0; entries[2].Surface = bits & 2 ? &g_surface : 0; entries[2].Page = 1; entries[2].Used = 1;
        for (i = 0; i < 6; ++i) list[i] = i == at ? 2 : 100 + i; if (at == n) list[n] = 2; pages[1].List.first = list; pages[1].List.last = list + n; pages[1].List.end = list + 6;
        m.Free.first = full == 2 ? 0 : (long*)malloc(12); m.Free.last = full == 2 ? 0 : m.Free.first + (full ? 3 : 1); m.Free.end = full == 2 ? 0 : m.Free.first + 3; if (full < 2) for (i = 0; i < 3; ++i) m.Free.first[i] = 7 + i;
        Entry e[4]; Page p[3]; std::memcpy(e, entries, sizeof(e)); std::memcpy(p, pages, sizeof(p)); Row(&m, 0, 2); int had = full == 2 ? 0 : full ? 3 : 1;
        CHECK(std::strcmp(g_log, bits == 3 ? "UDS" : bits == 1 ? "UD" : bits == 2 ? "S" : "") == 0);
        e[2].Used = 0; e[2].Texture = e[2].Surface = 0; if (at < n) --p[1].List.last; CHECK(std::memcmp(e, entries, sizeof(e)) == 0 && std::memcmp(p, pages, sizeof(p)) == 0);
        for (i = k = 0; i < n; ++i) if (i != at) CHECK(list[k++] == 100 + i);
        CHECK(m.Free.last - m.Free.first == had + 1 && m.Free.first[had] == 2 && Live() == 1 && g_wrong == 0); for (i = 0; i < had; ++i) CHECK(m.Free.first[i] == 7 + i); if (full) CHECK(m.Free.end - m.Free.first == (had ? 2 * had : 1));
        CHECK(m.Table == (void*)0x5A5A5A5A && m.After == 0x5A5A5A5A && m.Mid[0] == 0x5A5A5A5A && m.Mid[5] == 0x5A5A5A5A);
    }
    { static Entry entries[1]; static Page pages[1]; Manager m; std::memset(&m, 0, sizeof(m)); m.Entries = entries; m.Pages = pages; m.Free.end = (long*)40; Row(&m, 0, 0); CHECK(m.Free.last == (long*)4); }         // a place at address 0 takes nothing
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f36f40_TEST PASS\n");
    return 0;
}
