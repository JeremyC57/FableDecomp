// Behaviour test of 0x00857B70, run on the object of the row: after the last strike and a third of a second a push of the hero turns with his angle, and after 0.4 seconds the action ends and the chain of blows starts again; without the component the word on the stack (the pointer to the creature) is asked
#define ROW "00857b70"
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
extern const float DELTA_NOTIONAL_ZERO; const float DELTA_NOTIONAL_ZERO = 0.0001f;
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
static bool g_over; static bool __fastcall Over(void* self, int) { Did('o', (long)self); return g_over; }
static void __fastcall End(void* self, int) { Did('e', (long)self); }
class CCombatActionBase;
class CMainGameComponent;
class CBaseIntelligentPointer;
class CBaseObject;
class CTCCombat;
class C3DVector;
class CThingPlayerCreature;
class CCombatActionBase { protected: void ProcessPlayerControl();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CTCCombat { public: void ResetComboChainPos();  friend int __cdecl ::main(); };
class C3DVector { public: void RotateXY(float a0);  friend int __cdecl ::main(); };
class CThingPlayerCreature { public: float GetCurrentRelativeMovementAngleXY() const;  friend int __cdecl ::main(); };
long CMainGameComponent::ConstantFPS;
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)W((void*)this, 4); }
void CTCCombat::ResetComboChainPos() { Did('c', (long)this); }
void C3DVector::RotateXY(float a0) { if (a0 != 0.5f) ++g_bad; Did('r', ((long*)this)[0], ((long*)this)[1], ((long*)this)[2]); }
float CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() const { Did('a', (long)this); return 0.5f; }

int main()
{
    g_read = g_did = 0;
    static long hero[0x80], action[0x60]; void* table[24]; memset(table, 0, sizeof table); table[17] = (void*)Over; table[4] = (void*)End; action[0] = (long)table; W(action, 0xc) = (long)hero; CMainGameComponent::ConstantFPS = 30; CCombatActionBase* a = (CCombatActionBase*)action; int k;
    struct SCase { bool Over; long Total, Running; float X, Y, Z; int Turns, Ends; } cases[] = { { 1, 21, 24, 1, 2, 3, 1, 1 }, { 0, 21, 24, 1, 2, 3, 0, 0 }, { 1, 20, 24, 1, 2, 3, 1, 1 }, { 1, 19, 24, 1, 2, 3, 0, 0 }, { 1, 21, 23, 1, 2, 3, 1, 1 }, { 1, 21, 22, 1, 2, 3, 1, 0 }, { 1, 21, 24, 0, 0, 0, 0, 0 }, { 1, 21, 24, 0.0002f, 0, 0, 1, 1 }, { 1, 21, 24, 0, 0.0002f, 0, 1, 1 }, { 1, 21, 24, 0, 0, 0.0002f, 1, 1 }, { 1, 21, 24, 0.00005f, 0.00005f, 0.00005f, 0, 0 } };
    for (k = 0; k < 11; ++k) { SCase& c = cases[k]; Thing(hero, 0x30, 0x99); F(hero, 0x1c0) = c.X; F(hero, 0x1c4) = c.Y; F(hero, 0x1c8) = c.Z; W(hero, 0x1bc) = W(hero, 0x1cc) = 0x41000000; W(action, 0x10) = c.Total; W(action, 0x1c) = c.Running; W(action, 0xc0) = 9; g_over = c.Over;
        FILL; a->ProcessPlayerControl(); WAS 'o', (long)action); if (c.Turns) { WAS 'a', (long)hero); WAS 'r', *(long*)&c.X, *(long*)&c.Y, *(long*)&c.Z); } if (c.Ends) { WAS 'e', (long)action); WAS 'c', 0x99); } END; }
    W(action, 0x10) = 21; W(action, 0x1c) = 24; F(hero, 0x1c0) = 1; g_pairs[1][0] = 0x31; g_pairs[2][0] = 0x32; FILL; a->ProcessPlayerControl(); g_read = 4; WAS 'c', 0x13); END; hero[0x12] = (long)(g_pairs + 1); FILL; a->ProcessPlayerControl(); g_read = 4; WAS 'c', 0x99); END; hero[9] = ~hero[9]; FILL; a->ProcessPlayerControl(); g_read = 4; WAS 'c', (long)action + 8); END;
    if (g_bad) { printf("00857b70 FAIL\n"); return 1; }
    printf("00857b70_TEST PASS\n");
    return 0;
}
