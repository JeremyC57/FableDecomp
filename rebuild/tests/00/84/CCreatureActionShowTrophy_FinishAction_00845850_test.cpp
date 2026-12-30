// Behaviour test of 0x00845850, run on the object of the row: a living light is killed; a living trophy is told of the end with the creature; then the base function; without the component the word on the stack (the action) is asked
#define ROW "00845850"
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
class CCreatureAction_ShowTrophy;
class CBaseIntelligentPointer;
class CBaseObject;
class CCreatureActionBase;
class CTCTrophy;
class CThing;
class CCreatureAction_ShowTrophy { public: virtual void FinishAction();  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CCreatureActionBase { public: virtual void FinishAction();  friend int __cdecl ::main(); };
class CTCTrophy { public: void OnShowTrophyFinishAction(CThing & a0);  friend int __cdecl ::main(); };
class CThing { public: void Kill(bool a0);  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)W((void*)this, 4); }
void CCreatureActionBase::FinishAction() { Did('b', (long)this); }
void CTCTrophy::OnShowTrophyFinishAction(CThing & a0) { Did('t', (long)this, (long)&a0); }
void CThing::Kill(bool a0) { Did('k', (long)this, a0); }
int main()
{
    g_read = g_did = 0;
    static long light[0x80], trophy[0x80]; static long action[0x40]; int k; W(action, 0xb9) = (long)light; W(action, 0xac) = (long)trophy; W(action, 0xc) = 0x44;
    for (k = 0; k < 16; ++k) { memset(light, 0xff, sizeof light); Thing(trophy, 0x39, 0x99); ((char*)light)[0x91] = k & 1 ? 1 : (char)0xfe; ((char*)trophy)[0x91] = k & 2 ? 1 : (char)0xfe; W(action, 0xb9) = k & 4 ? 0 : (long)light; W(action, 0xac) = k & 8 ? 0 : (long)trophy;
        FILL; ((CCreatureAction_ShowTrophy*)action)->CCreatureAction_ShowTrophy::FinishAction(); if (!(k & 5)) WAS 'k', (long)light, 1); if (!(k & 10)) WAS 't', 0x99, 0x44); WAS 'b', (long)action); END; }
    Thing(trophy, 0x39, 0x99); W(action, 0xb9) = 0; W(action, 0xac) = (long)trophy; g_pairs[1][0] = 0x3a; g_pairs[2][0] = 0x3b; FILL; ((CCreatureAction_ShowTrophy*)action)->CCreatureAction_ShowTrophy::FinishAction(); WAS 't', 0x13, 0x44); WAS 'b', (long)action); END; trophy[0x12] = (long)(g_pairs + 1); FILL; ((CCreatureAction_ShowTrophy*)action)->CCreatureAction_ShowTrophy::FinishAction(); WAS 't', 0x99, 0x44); g_read = 2; END;
    trophy[9] = ~trophy[9]; FILL; ((CCreatureAction_ShowTrophy*)action)->CCreatureAction_ShowTrophy::FinishAction(); WAS 't', (long)action, 0x44); WAS 'b', (long)action); END;
    if (g_bad) { printf("00845850 FAIL\n"); return 1; }
    printf("00845850_TEST PASS\n");
    return 0;
}
