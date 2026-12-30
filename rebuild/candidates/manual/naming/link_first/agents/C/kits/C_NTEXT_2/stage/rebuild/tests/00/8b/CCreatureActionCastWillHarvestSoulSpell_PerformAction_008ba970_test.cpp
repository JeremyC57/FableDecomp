// Behaviour test of 0x008BA970, run on the object of the row: a living target is killed and the special abilities of the caster get its soul; a dead or missing target: nothing; without the component the word on the stack (the action) is asked
#define ROW "008ba970"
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
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
class CCreatureAction_CastWillHarvestSoulSpell;
class CBaseIntelligentPointer;
class CBaseObject;
class CTCSpecialAbilities;
class CThing;
class CCreatureAction_CastWillHarvestSoulSpell { public: virtual void PerformAction();  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CTCSpecialAbilities { public: void AddHarvestedSoul();  friend int __cdecl ::main(); };
class CThing { public: void Kill(bool a0);  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)W((void*)this, 4); }
void CTCSpecialAbilities::AddHarvestedSoul() { Did('s', (long)this); }
void CThing::Kill(bool a0) { Did('k', (long)this, a0); }
int main()
{
    g_read = g_did = 0;
    static long target[0x80], caster[0x80], action[0x40]; typedef CCreatureAction_CastWillHarvestSoulSpell A; int k; for (k = 0; k < 4; ++k) { memset(target, 0xff, sizeof target); ((char*)target)[0x91] = k & 1 ? 1 : (char)0xfe; W(action, 0xac) = k & 2 ? 0 : (long)target; Thing(caster, 0xa7, 0x99); W(action, 0xc) = (long)caster; FILL; ((A*)action)->CCreatureAction_CastWillHarvestSoulSpell::PerformAction(); if (!k) { WAS 'k', (long)target, 1); WAS 's', 0x99); } END; }
    ((char*)target)[0x91] = 0; W(action, 0xac) = (long)target; g_pairs[1][0] = 0xa8; g_pairs[2][0] = 0xa9; FILL; ((A*)action)->CCreatureAction_CastWillHarvestSoulSpell::PerformAction(); WAS 'k', (long)target, 1); WAS 's', 0x13); END; caster[0x12] = (long)(g_pairs + 1); FILL; ((A*)action)->CCreatureAction_CastWillHarvestSoulSpell::PerformAction(); WAS 'k', (long)target, 1); WAS 's', 0x99); END; caster[13] = ~caster[13]; FILL; ((A*)action)->CCreatureAction_CastWillHarvestSoulSpell::PerformAction(); WAS 'k', (long)target, 1); WAS 's', (long)action); END;
    if (g_bad) { printf("008ba970 FAIL\n"); return 1; }
    printf("008ba970_TEST PASS\n");
    return 0;
}
