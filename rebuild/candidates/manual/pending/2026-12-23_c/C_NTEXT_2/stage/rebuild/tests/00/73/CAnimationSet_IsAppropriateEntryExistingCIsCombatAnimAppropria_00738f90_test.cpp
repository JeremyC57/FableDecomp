// Behaviour test of 0x00738F90, run on the object of the row: the entries are asked in order; a chain without a number (-999) or with another number never fits; the next stage fits; the last stage (-888) fits while the place in the chain is not behind the last stage
#define ROW "00738f90"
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
static long (*g_chain)[4]; static long (*g_entry)[5];
class CAnimationSet;
class CIsCombatAnimAppropriateFollowingCombo;
class CAnimationEntry;
class CAnimComponentCombatComboChain;
class CAnimationSet { public: template <class A0> bool IsAppropriateEntryExisting(CIsCombatAnimAppropriateFollowingCombo const & a0) const;  friend int __cdecl ::main(); };
class CAnimationEntry { public: template <class A0> void GetComponent(CAnimComponentCombatComboChain const ** a0) const;  friend int __cdecl ::main(); };
template<> void CAnimationEntry::GetComponent<CAnimComponentCombatComboChain>(CAnimComponentCombatComboChain const ** a0) const { int k = (int)(((const long*)this - 1 - g_entry[0]) / 5); Did('g', k); *a0 = (const CAnimComponentCombatComboChain*)g_chain[k]; }
int main()
{
    g_read = g_did = 0;
    long chain[3][4], entry[3][5], want[4] = { 0, 0, 2, 7 }, set[2] = { (long)entry, (long)(entry + 3) }, predicate[3] = { (long)want, 5, 5 }; int i; g_chain = chain; g_entry = entry; const CIsCombatAnimAppropriateFollowingCombo& p = *(const CIsCombatAnimAppropriateFollowingCombo*)predicate; long all[3]; all[0] = 0x55; all[1] = 0x56; (void)all; const CAnimationSet& s = *(const CAnimationSet*)set;
    #define RESET for (i = 0; i < 3; ++i) { chain[i][2] = 9; chain[i][3] = 7; }
    RESET; CHECK(!s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); WAS 'g', 0); WAS 'g', 1); WAS 'g', 2); END; chain[1][2] = 3; CHECK(s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); WAS 'g', 0); WAS 'g', 1); END; chain[1][3] = 8; CHECK(!s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); g_read = 3; END; chain[1][3] = -999; want[3] = -999; chain[0][3] = chain[2][3] = 7; CHECK(!s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); g_read = 3; END;
    want[3] = 7; RESET; chain[0][2] = 2; CHECK(!s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); g_read = 3; END; chain[0][2] = 4; CHECK(!s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); g_read = 3; END; RESET; chain[2][2] = -888; CHECK(s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); g_read = 3; END; predicate[1] = 6; CHECK(!s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); g_read = 3; END; predicate[1] = 4; CHECK(s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); g_read = 3; END;
    set[1] = set[0]; CHECK(!s.IsAppropriateEntryExisting<CIsCombatAnimAppropriateFollowingCombo>(p)); END;
    if (g_bad) { printf("00738f90 FAIL\n"); return 1; }
    printf("00738f90_TEST PASS\n");
    return 0;
}
