// Behaviour test of 0x005EE365, run on the object of the row: the def of the ability on the button; a button that is not in the sorted list, below, between and above, gives a null pointer
#define ROW "005ee365"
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
static long g_def[12][2];   // counted objects: the destructor of the pointer in the row gives a reference back
class CTCInventoryAbilities;
class CHeroAbilityDef;
template <class> class CDefPointer;
enum EHeroAbility { };
class CTCInventoryAbilities { public: CDefPointer<CHeroAbilityDef const> GetSpecialAbilityPDefSetToButton(long a0) const; public: CDefPointer<CHeroAbilityDef const> GetAbilityPDef(EHeroAbility a0) const;  friend int __cdecl ::main(); };
template<> class CDefPointer<CHeroAbilityDef const> {  public: long v; CDefPointer() { } CDefPointer(const CDefPointer& o) : v(o.v) { } ~CDefPointer() { } friend int __cdecl ::main(); };
CDefPointer<CHeroAbilityDef const> CTCInventoryAbilities::GetAbilityPDef(EHeroAbility a0) const { Did('a', (long)this, a0); CDefPointer<CHeroAbilityDef const> p; p.v = (long)g_def[a0 >> 4]; g_def[a0 >> 4][1] = 100; return p; }
static long Ask(const CTCInventoryAbilities* a, long button) { return a->GetSpecialAbilityPDefSetToButton(button).v; }
int main()
{
    g_read = g_did = 0;
    long buttons[4][2] = { { 2, 0x20 }, { 5, 0x50 }, { 9, 0x90 }, { 11, 0xb0 } }; static long ui[0x80]; ui[0x5b] = (long)buttons; ui[0x5c] = (long)(buttons + 3); ui[0x5d] = (long)(buttons + 4); int i, k; const CTCInventoryAbilities* a = (const CTCInventoryAbilities*)ui;
    for (i = 0; i < 13; ++i) { long result = 0x33; FILL; result = Ask(a, i); k = i == 2 ? 0x20 : i == 5 ? 0x50 : i == 9 ? 0x90 : 0; if (k) WAS 'a', (long)ui, k); END; CHECK(result == (k ? (long)g_def[k >> 4] : 0)); }
    ui[0x5c] = (long)buttons; CHECK(Ask(a, 2) == 0); END;
    if (g_bad) { printf("005ee365 FAIL\n"); return 1; }
    printf("005ee365_TEST PASS\n");
    return 0;
}
