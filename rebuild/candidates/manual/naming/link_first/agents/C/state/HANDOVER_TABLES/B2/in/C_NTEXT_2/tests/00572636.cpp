// Behaviour test of 0x00572636, run on the object of the row: the stat for the categories 1 and 2, for 3 to 5 the ability when the pointer stands on one, nothing for the others and without a category
#define ROW "00572636"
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
namespace NInventory { class CCategory; }
namespace NInventory { class CTCInventoryBase; }
namespace NInventory { class CTCInventoryBase { public: NInventory::CCategory * GetSelectedCategory();  friend int __cdecl ::main(); }; }
class CTCInventoryExperience : public NInventory::CTCInventoryBase { public: void ProcessExperienceAction(); public: void UpdateExperienceSpendStat(); public: void UpdateExperienceSpendAbility();  friend int __cdecl ::main(); };
namespace NInventory { class CCategory { public: NInventory::EInventoryCategoryIdentifier GetCategoryIdentifier() const;  friend int __cdecl ::main(); }; }
void CTCInventoryExperience::UpdateExperienceSpendStat() { Did('S', (long)this); }
void CTCInventoryExperience::UpdateExperienceSpendAbility() { Did('A', (long)this); }
NInventory::EInventoryCategoryIdentifier NInventory::CCategory::GetCategoryIdentifier() const { Did('i', (long)this); return g_identifier; }
NInventory::CCategory * NInventory::CTCInventoryBase::GetSelectedCategory() { Did('s', (long)this); return g_category; }
int main()
{
    g_read = g_did = 0;
    static long ui[0x80]; int i, k; memset(ui, 0x55, sizeof ui);
    for (k = 0; k < 3; ++k) for (i = -1; i < 8; ++i) {
        ui[0x6e] = ui[0x70] = !k; ui[0x6f] = k == 2 ? 0x100 : k; g_category = (NInventory::CCategory*)0x2000; g_identifier = (NInventory::EInventoryCategoryIdentifier)i; FILL; ((CTCInventoryExperience*)ui)->ProcessExperienceAction();
        WAS 's', (long)ui); WAS 'i', 0x2000); if (i == 1 || i == 2 || i >= 3 && i <= 5 && !k) WAS 'S', (long)ui); else if (i >= 3 && i <= 5) WAS 'A', (long)ui); END;
    }
    g_category = 0; FILL; ((CTCInventoryExperience*)ui)->ProcessExperienceAction(); WAS 's', (long)ui); END;
    if (g_bad) { printf("00572636 FAIL\n"); return 1; }
    printf("00572636_TEST PASS\n");
    return 0;
}
