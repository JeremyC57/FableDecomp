// Behaviour test of 0x006E5690, run on the object of the row: every living speaker with a targeting component (type 8) loses the thing he looks at; with the flag the talk component (type 15) of each stops; the dead, the missing and speakers without the component are passed over
#define ROW "006e5690"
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
class CScriptConversation;
class CBaseIntelligentPointer;
class CBaseObject;
class CTCTalk;
class CTCTargetingBase;
class CThing;
class CScriptConversation { public: void OnCleanup(bool a0);  friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: CBaseObject * GetPItem() const;  friend int __cdecl ::main(); };
class CTCTalk { public: void StopCurrentSpeech();  friend int __cdecl ::main(); };
class CTCTargetingBase { public: void SetPScriptOverrideInterestingThing(CThing * a0);  friend int __cdecl ::main(); };
CBaseObject * CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((const long*)this)[1]; }
void CTCTalk::StopCurrentSpeech() { Did('s', (long)this); }
void CTCTargetingBase::SetPScriptOverrideInterestingThing(CThing * a0) { Did('t', (long)this, (long)a0); }
int main()
{
    g_read = g_did = 0;
    static long thing[5][0x80]; long pairs[4][2] = { { 7, 0x11 }, { 8, 0x80 }, { 9, 0x12 }, { 15, 0xf0 } }, end[6][2]; int i, k; long people[5][2]; long c[5] = { 0x51, 0, (long)people, (long)(people + 5), 0 };
    for (i = 0; i < 5; ++i) { people[i][0] = 0x55; people[i][1] = (long)thing[i]; thing[i][0x11] = (long)pairs; thing[i][0x12] = (long)(pairs + 4); thing[i][8] = 1 << 8 | 1 << 15; } people[1][1] = 0; ((char*)thing[2])[0x91] = 1; ((char*)thing[0])[0x91] = (char)0xfe; thing[3][8] = ~(1 << 8 | 1 << 15); thing[4][8] = 1 << 15;
    for (k = 0; k < 2; ++k) { FILL; ((CScriptConversation*)c)->OnCleanup(k != 0); for (i = 0; i < 5; ++i) { if (i == 0) WAS 't', 0x80, 0); if (k && (i == 0 || i == 4)) WAS 's', 0xf0); } END; }
    memset(end, 0, sizeof end); end[0][0] = 9; end[0][1] = 0x91; end[1][0] = 16; end[1][1] = 0x92; end[2][1] = 0x93; thing[0][0x11] = (long)end; thing[0][0x12] = (long)(end + 2); c[3] = (long)(people + 1); FILL; ((CScriptConversation*)c)->OnCleanup(true); WAS 't', 0x93, 0); WAS 's', 0x93); END; c[3] = c[2]; FILL; ((CScriptConversation*)c)->OnCleanup(true); END;
    if (g_bad) { printf("006e5690 FAIL\n"); return 1; }
    printf("006e5690_TEST PASS\n");
    return 0;
}
