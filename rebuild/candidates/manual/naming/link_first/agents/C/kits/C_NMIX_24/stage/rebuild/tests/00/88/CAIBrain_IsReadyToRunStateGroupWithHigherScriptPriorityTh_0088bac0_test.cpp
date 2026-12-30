// Behaviour test of 0x0088BAC0, run on the object of the row: when the frame of the creature is due, the first group with a higher priority that can run; it becomes the active one if there is none
#define ROW "0088bac0"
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
static long g_frame; static void* g_zone; static void __fastcall Start(void* self, int) { Did('S', (long)self); }
class CAIBrain;
class CAIStateGroupBase;
class CMainGameComponent;
class CBrainUpdateZone;
class CAIBrain { public: bool IsReadyToRunStateGroupWithHigherScriptPriorityThan(long a0, long a1); private: CBrainUpdateZone const * GetUpdateZone(long a0) const;  friend int __cdecl ::main(); };
class CAIStateGroupBase { public: void ClearTerminateFlag(); public: bool IsRunnableMain();  friend int __cdecl ::main(); };
class CMainGameComponent { public: long GetCurrentWorldFrame() const;  friend int __cdecl ::main(); };
void CAIStateGroupBase::ClearTerminateFlag() { Did('c', (long)this); }
bool CAIStateGroupBase::IsRunnableMain() { Did('r', (long)this); return ((long*)this)[1] != 0; }
long CMainGameComponent::GetCurrentWorldFrame() const { if ((long)this != 0x70) ++g_bad; return g_frame; }
CBrainUpdateZone const * CAIBrain::GetUpdateZone(long a0) const { Did('z', (long)this, a0); return (const CBrainUpdateZone*)g_zone; }
int main()
{
    static long brain[0x2a], creature[8], group[3][4], zone[3]; static void* table[8]; table[2] = (void*)Start; long map[6] = { 0, (long)group[0], 0, (long)group[1], 0, (long)group[2] }; for (int i = 0; i < 3; ++i) { group[i][0] = (long)table; group[i][2] = i + 3; } brain[5] = 0x70; brain[6] = (long)creature; brain[10] = (long)map; brain[11] = (long)(map + 6); long me = (long)brain, g1 = (long)group[1], g2 = (long)group[2];
    CAIBrain* b = (CAIBrain*)brain; g_frame = 7; brain[14] = 0x99; group[2][1] = 1; CHECK((Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(3, 55)); WAS 'z', me, 55); WAS 'r', g1); WAS 'r', g2); END; CHECK(brain[14] == 0x99 && brain[0x28] == 0); brain[14] = 0; CHECK((Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(3, 55)); WAS 'z', me, 55); WAS 'r', g1); WAS 'r', g2); WAS 'c', g2); WAS 'S', g2); END; CHECK(brain[14] == g2);
    CHECK(!(Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(5, 0)); WAS 'z', me, 0); END; group[2][1] = 0; CHECK(!(Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); WAS 'z', me, 0); WAS 'r', g2); END; group[2][1] = 1; g_zone = zone; zone[0] = 2; zone[1] = 4; zone[2] = 10; CHECK(!(Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); WAS 'z', me, 0); END; CHECK(brain[0x28] == (long)zone);
    creature[6] = 3; CHECK((Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); g_did = 0; creature[6] = 7; creature[7] = 1; CHECK((Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); g_did = 0; creature[7] = 2; CHECK(!(Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); g_did = 0; creature[6] = -4; creature[7] = 0; CHECK(!(Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); g_did = 0; creature[6] = -1; CHECK(!(Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); creature[6] = -3; CHECK((Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(4, 0)); g_did = 0;
    brain[11] = (long)map; CHECK(!(Dirty(), b)->IsReadyToRunStateGroupWithHigherScriptPriorityThan(0, 0)); WAS 'z', me, 0); END;
    if (g_bad) { printf("0088bac0 FAIL\n"); return 1; }
    printf("0088bac0_TEST PASS\n");
    return 0;
}
