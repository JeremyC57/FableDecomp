// Links the row's object: std::vector<CHeroSoulsRoundDef>::_M_allocate_and_copy(n, first, last). A block for n elements of 0x38 bytes (none for n = 0) with copies of [first, last) in order. _Construct is bound here.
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
struct Element { unsigned long Words[14]; };
static int g_made = 0; static Element* g_to = 0; static const Element* g_from = 0;
extern "C" void __fastcall Construct(Element* at, const Element* value) { if (g_made == 0) g_to = at; CHECK(at == g_to + g_made && value == g_from + g_made); ++g_made; *at = *value; }
extern "C" Element* __fastcall Row(void* self, int, unsigned int n, const Element* first, const Element* last);
#pragma comment(linker, "/alternatename:@Row@20=??$_M_allocate_and_copy@PBVCHeroSoulsRoundDef@@@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@IAEPAVCHeroSoulsRoundDef@@IPBV2@0@Z")
#pragma comment(linker, "/alternatename:?_Construct@std@@YIXPAVCHeroSoulsRoundDef@@ABV2@@Z=@Construct@8")
int main()
{
    int have, n, i; static Element from[5]; for (i = 0; i < 5 * 14; ++i) from[0].Words[i] = 0x100 + i;
    for (have = 0; have <= 5; ++have) for (n = have; n < 8; ++n) {
        NewHeap(); g_made = 0; g_from = from; Element* r = Row(0, 0, n, from, from + have);
        CHECK(g_made == have && Live() == (n ? 1 : 0) && (n ? SizeOf(r) == n * sizeof(Element) : r == 0) && (!have || (g_to == r && std::memcmp(r, from, have * sizeof(Element)) == 0)));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00f27440_TEST PASS\n");
    return 0;
}
