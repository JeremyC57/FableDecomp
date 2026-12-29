// Behaviour test of 0x006359C0, run on the object of the row: the mode of the question is set, both input processes join the interface; a living character stops its ability
#define ROW "006359c0"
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
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void* g_item;
static bool __fastcall Add(void* self, int, long target) { Did('a', (long)self, target); return true; }
class CPlayer;
enum EPlayerMode { };
class CProcessedInput;
class CBaseIntelligentPointer;
class CBaseObject;
class CTCSpecialAbilities;
class CPlayer { private: void InitModeYesNoQuestion(EPlayerMode a0, CProcessedInput * a1);  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CTCSpecialAbilities { public: void CancelCurrentMutexAbility();  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { Did('g', (long)this); return (CBaseObject*)g_item; }
void CTCSpecialAbilities::CancelCurrentMutexAbility() { Did('c', (long)this); }
int main()
{
    static long m[0x180 / 4], yes[0x30 / 4], look[1], thing[0xa0 / 4]; static void* table[2] = { 0, (void*)Add }; long entries[4][2] = { { 0x20, 0x555 }, { 0xa7, 0x111 }, { 0xb0, 0x666 }, { 0xa7, 0x222 } }; CPlayer* p = (CPlayer*)m; long self = (long)m;
    yes[0] = look[0] = (long)table; m[0x144 / 4] = (long)yes; m[0x170 / 4] = (long)look; m[0x0c / 4] = 0x77; thing[0x44 / 4] = (long)entries; thing[0x48 / 4] = (long)entries[3]; thing[0x4c / 4] = (long)entries;
#define INIT(mode) p->InitModeYesNoQuestion((EPlayerMode)mode, 0); CHECK(yes[0x28 / 4] == mode); WAS 'a', (long)yes, 0x77); WAS 'a', (long)look, 0x77); WAS 'g', self + 0x34)
    INIT(5); END; g_item = thing; INIT(6); WAS 'g', self + 0x34); WAS 'g', self + 0x34); END;           // no character, one without the abilities
    thing[0x34 / 4] = 0x80; INIT(7); WAS 'g', self + 0x34); WAS 'g', self + 0x34); WAS 'c', 0x111); END;
    entries[1][0] = 0xa9; INIT(7); WAS 'g', self + 0x34); WAS 'g', self + 0x34); WAS 'c', 0x222); END;   // a larger kind: not found, the entry at the end
    entries[1][0] = 0x21; entries[2][0] = 0x30; INIT(7); WAS 'g', self + 0x34); WAS 'g', self + 0x34); WAS 'c', 0x222); END;
    ((char*)thing)[0x91] = 1; INIT(8); WAS 'g', self + 0x34); END; ((char*)thing)[0x91] = 2; thing[0x34 / 4] = ~0x80; INIT(8); WAS 'g', self + 0x34); WAS 'g', self + 0x34); END;
    if (g_bad) { printf("006359c0 FAIL\n"); return 1; }
    printf("006359c0_TEST PASS\n");
    return 0;
}
