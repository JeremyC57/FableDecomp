// Behaviour test for 0x00EF6EC0, the deleting destructor of a CPredicate_And: runs the row's own function on a block of memory. The two parts must be destroyed from the last to the first, each at its
// place, the class tables must be the base's afterwards, the memory is freed only when bit 0 of the flags is set, and the function returns its object. ~CIsThingAlive (0x00E241B0) is a stand-in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@RowFunction@12=??_G?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CIsThingAlive@NScript@@UAE@XZ=@EndPredicate@8")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:??R?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ=_Never")
#pragma comment(linker, "/alternatename:?Clone@?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UBEPAVCPredicateBase@2@XZ=_Never")
extern "C" void* __fastcall RowFunction(void* self, int, unsigned int flags);
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
enum { SIZE = 0x74, LEFT = 0x1000 };
static unsigned long g_block[SIZE / 4 + 2]; static int g_order[16], g_count, g_freed; static bool g_tablesAtFree;
static char* const g_self = (char*)(g_block + 1);
static const int g_expected[] = { 0x64, 0x54, 0x44, 0x34, 0x24, 0x14 }; static const int g_tables[] = { 0x0, 0x4, 0x8, 0xc, 0x10 };
enum { PARTS = sizeof(g_expected) / sizeof(g_expected[0]), TABLES = sizeof(g_tables) / sizeof(g_tables[0]) };
static bool BaseTables()       // every joined predicate has the base's class table by now, one and the same, and it is not the one from the start
{
    for (int i = 0; i < TABLES; ++i) if (*(unsigned long*)(g_self + g_tables[i]) != *(unsigned long*)g_self || *(unsigned long*)g_self == 0xcccccccc) return false;
    return true;
}
extern "C" void __cdecl Never() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" void __fastcall EndPredicate(void* self, int) { CHECK(g_count < 16); g_order[g_count++] = (int)((char*)self - g_self); }
extern "C" void __fastcall EndLeft(void* self, int) { CHECK(g_count < 16); g_order[g_count++] = (int)((char*)self - g_self) | LEFT; }
void __cdecl operator delete(void* block) { if (block != g_self) { std::free(block); return; } CHECK(g_count == PARTS); g_tablesAtFree = BaseTables(); ++g_freed; }
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        std::memset(g_block, 0xcc, sizeof(g_block)); g_count = g_freed = 0; g_tablesAtFree = false;
        CHECK(RowFunction(g_self, 0, flags) == g_self);
        CHECK(g_count == PARTS && g_freed == (int)(flags & 1) && g_tablesAtFree == (g_freed != 0) && BaseTables());
        for (int i = 0; i < PARTS && i < g_count; ++i) CHECK(g_order[i] == g_expected[i]);
        CHECK(g_block[0] == 0xcccccccc && g_block[SIZE / 4 + 1] == 0xcccccccc);
        for (int at = 4; at < SIZE; at += 4) { bool table = false; for (int t = 0; t < TABLES; ++t) if (g_tables[t] == at) table = true; if (!table) CHECK(*(unsigned long*)(g_self + at) == 0xcccccccc); }
    }
    std::printf(g_failed ? "00ef6ec0_TEST FAIL\n" : "00ef6ec0_TEST PASS\n");
    return g_failed != 0;
}
