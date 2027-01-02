// Behaviour test of 0x007D2260, std::vector<CShoveHaPennyRegionDef>::erase(first, last), run on the row's own object.
// Expected from the code of Fable.exe: the elements from last on are assigned down to first on, one after the other; then the elements behind them are destroyed, each through slot 0 of its class table with flag 0,
// then the finish is set and first is returned. An assignment takes +0x04 to +0x23, the three lowest bits of +0x24, +0x28 and +0x2C; the class table, the other bits of +0x24 and the bytes +0x25 to +0x27 stay.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
struct Region { void** Table; long Words[8]; unsigned char Bits; unsigned char Pad[3]; long Start; long Score; };   // 0x30 bytes
struct Regions { Region* First; Region* Last; Region* End; };
extern "C" Region* __fastcall Erase(Regions* self, int, Region* first, Region* last);
#pragma comment(linker, "/alternatename:@Erase@16=?erase@?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@QAEPAVCShoveHaPennyRegionDef@@PAV3@0@Z")
static Region g_regions[18]; static Region g_want[18]; static Regions g_vectors[3]; static Regions* const g_self = &g_vectors[1]; static Region* g_next; static Region* g_last;
static void* __fastcall Destroy(Region* self, int, unsigned int flag) { CHECK(flag == 0 && self == g_next && g_self->Last == g_last); CHECK(!memcmp(g_regions, g_want, sizeof g_want)); ++g_next; return 0; }
static void* g_tables[18][1]; static unsigned int g_seed = 5;
static unsigned char Any() { g_seed = g_seed * 1103515245 + 12345; return (unsigned char)(g_seed >> 16); }
static void Run(int size, int first, int last)
{
    int i; for (i = 0; i < (int)sizeof g_regions; ++i) ((unsigned char*)g_regions)[i] = Any(); for (i = 0; i < 18; ++i) { g_tables[i][0] = (void*)Destroy; g_regions[i].Table = g_tables[i]; }
    memcpy(g_want, g_regions, sizeof g_want); Region* block = g_regions + 1; int left = size - (last - first);
    for (i = 0; i < size - last; ++i) { Region* to = g_want + 1 + first + i; Region* from = g_want + 1 + last + i; memcpy(to->Words, from->Words, 32); to->Bits = (to->Bits & 0xF8) | (from->Bits & 7); to->Start = from->Start; to->Score = from->Score; }
    memset(g_vectors, 0x5A, sizeof g_vectors); g_self->First = block; g_self->Last = g_last = block + size; g_self->End = block + 16; g_next = block + left;
    char* level = (char*)_alloca(16); Region* got = Erase(g_self, 0, block + first, block + last); CHECK(level - (char*)_alloca(16) == 16);
    CHECK(got == block + first && g_next == block + size && g_self->First == block && g_self->Last == block + left && g_self->End == block + 16); CHECK(!memcmp(g_regions, g_want, sizeof g_want));
    for (i = 0; i < 3; ++i) CHECK(((long*)&g_vectors[0])[i] == 0x5A5A5A5A && ((long*)&g_vectors[2])[i] == 0x5A5A5A5A);
}
int main()
{
    for (int size = 0; size <= 14; ++size) for (int first = 0; first <= size; ++first) for (int last = first; last <= size; ++last) Run(size, first, last);
    printf(g_fails ? "007d2260_TEST FAIL\n" : "007d2260_TEST PASS\n"); return g_fails ? 1 : 0;
}
