// Behaviour test of 0x0056E674, run on the object of the row: the entry with the category and the button is found; without a category the search is for 0; without an entry the word behind the table is read
#define ROW "0056e674"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
namespace NInventory { class CCategory; enum EInventoryCategoryIdentifier { }; }
static NInventory::CCategory* g_category; static NInventory::EInventoryCategoryIdentifier g_identifier;
class CTCInventoryExperience;
enum EHeroAbility { };
struct STrainableEntry { long Result, Category, Button; };
namespace NInventory { class CCategory; }
namespace NInventory { class CTCInventoryBase; }
namespace NInventory { class CTCInventoryBase { public: NInventory::CCategory * GetSelectedCategory();  friend int __cdecl ::main(); }; }
class CTCInventoryExperience : public NInventory::CTCInventoryBase { public: EHeroAbility GetHeroTrainableAbilityType(long a0);  friend int __cdecl ::main(); };
namespace NInventory { class CCategory { public: NInventory::EInventoryCategoryIdentifier GetCategoryIdentifier() const;  friend int __cdecl ::main(); }; }
STrainableEntry g_TrainableAbilityTable[21];
NInventory::EInventoryCategoryIdentifier NInventory::CCategory::GetCategoryIdentifier() const { Did('i', (long)this); return g_identifier; }
NInventory::CCategory * NInventory::CTCInventoryBase::GetSelectedCategory() { Did('s', (long)this); return g_category; }
int main()
{
    g_read = g_did = 0;
    int i; for (i = 0; i < 20; ++i) { g_TrainableAbilityTable[i].Result = 100 + i; g_TrainableAbilityTable[i].Category = i / 4; g_TrainableAbilityTable[i].Button = i % 4; } g_TrainableAbilityTable[20].Result = 777;
    CTCInventoryExperience* ui = (CTCInventoryExperience*)0x1000; g_category = (NInventory::CCategory*)0x2000;
    for (i = 0; i < 20; ++i) { g_identifier = (NInventory::EInventoryCategoryIdentifier)(i / 4); CHECK(ui->GetHeroTrainableAbilityType(i % 4) == 100 + i); WAS 's', 0x1000); WAS 'i', 0x2000); END; }
    CHECK(ui->GetHeroTrainableAbilityType(4) == 777); g_identifier = (NInventory::EInventoryCategoryIdentifier)5; CHECK(ui->GetHeroTrainableAbilityType(0) == 777); g_read = 4; END;
    g_category = 0; CHECK(ui->GetHeroTrainableAbilityType(3) == 103); WAS 's', 0x1000); END;
    if (g_bad) { printf("0056e674 FAIL\n"); return 1; }
    printf("0056e674_TEST PASS\n");
    return 0;
}
