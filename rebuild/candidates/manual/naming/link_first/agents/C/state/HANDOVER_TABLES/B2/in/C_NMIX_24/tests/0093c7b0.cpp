// Behaviour test of 0x0093C7B0, run on the object of the row: the creature walks to the place where the enemy was seen last, again and again while the seek can go on; when it can not, or the way is cut short, the group ends
#define ROW "0093c7b0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static long g_run, g_moves, g_last;
class CAIStateGroup_StealthSeekEnemy;
class CTCPerceiveThing;
class CAIStateGroupBase;
enum EAIActionReturn { };
enum EAIActionRepeat { };
class C3DVector;
enum EMovementType { };
class CThing;
class CAIStateGroup_StealthSeekEnemy { private: void MoveTowardsEnemy(CTCPerceiveThing const * a0); private: bool IsStillRunnable(CTCPerceiveThing const & a0) const;  friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void Terminate(); protected: EAIActionReturn AIAction_MoveToPosProximity(EAIActionRepeat a0, C3DVector a1, float a2, bool & a3, EMovementType a4, bool a5, bool a6, bool a7, CThing const * a8, bool a9, float a10);  friend int __cdecl ::main(); };
class C3DVector {  public: float v[3]; friend int __cdecl ::main(); };
void CAIStateGroupBase::Terminate() { Did('t', (long)this); }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPosProximity(EAIActionRepeat a0, C3DVector a1, float a2, bool & a3, EMovementType a4, bool a5, bool a6, bool a7, CThing const * a8, bool a9, float a10) { Did('M', (long)this, (long)a0, (long)a4, a5 + a6 * 2 + a7 * 4); Did('v', (long)a1.v[0], (long)a1.v[1], (long)a1.v[2], (long)(a2 * 4)); a3 = true; if (a2 != 1.5f || a8 || !a9 || a10 != 0) ++g_bad; long r = --g_moves ? 4 : g_last; return *(EAIActionReturn*)&r; }
bool CAIStateGroup_StealthSeekEnemy::IsStillRunnable(CTCPerceiveThing const & a0) const { Did('i', (long)this, (long)&a0); return g_run-- > 0; }
int main()
{
    static long self[8], perceive[0x10]; F(perceive, 0x20) = 1; F(perceive, 0x24) = 2; F(perceive, 0x28) = 3; long me = (long)self, p = (long)perceive; CAIStateGroup_StealthSeekEnemy* s = (CAIStateGroup_StealthSeekEnemy*)self;
    #define STEP WAS 'i', me, p); WAS 'M', me, 2, 3, 5); WAS 'v', 1, 2, 3, 6)
    g_moves = 1; g_last = 2; g_run = 9; (Dirty(), s)->MoveTowardsEnemy((const CTCPerceiveThing*)perceive); STEP; END; g_moves = 3; g_last = 1; (Dirty(), s)->MoveTowardsEnemy((const CTCPerceiveThing*)perceive); STEP; STEP; STEP; WAS 't', me); END; g_moves = 9; g_run = 2; (Dirty(), s)->MoveTowardsEnemy((const CTCPerceiveThing*)perceive); STEP; STEP; WAS 'i', me, p); WAS 't', me); END; g_run = 1; g_moves = 1; g_last = 3; (Dirty(), s)->MoveTowardsEnemy((const CTCPerceiveThing*)perceive); STEP; END;
    if (g_bad) { printf("0093c7b0 FAIL\n"); return 1; }
    printf("0093c7b0_TEST PASS\n");
    return 0;
}
