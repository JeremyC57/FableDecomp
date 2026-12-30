// Behaviour test of 0x0077D190, run on the object of the row: while the hive moves, its animation gets one frame of time; it stops when there is no animation or it has ended
#define ROW "0077d190"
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
static long* g_animation;
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
class CTCCreatureHive;
class CMainGameComponent;
class CAnimateThing;
class CAnimateThingUpdate;
class CTCAnimationComplex;
class CTCCreatureHive { private: void UpdateAnimation();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CAnimateThing { public: void Update(CAnimateThingUpdate const & a0);  friend int __cdecl ::main(); };
class CTCAnimationComplex { public: CAnimateThing & GetAnimation();  friend int __cdecl ::main(); };
long CMainGameComponent::ConstantFPS;
void CAnimateThing::Update(CAnimateThingUpdate const & a0) { const long* u = (const long*)&a0; Did('u', (long)this, u[0], u[1], u[2]); }
CAnimateThing & CTCAnimationComplex::GetAnimation() { Did('a', (long)this); return *(CAnimateThing*)g_animation; }
int main()
{
    g_read = g_did = 0;
    static long thing[0x80], animation[0x20]; long hive[5]; int k; Thing(thing, 0x5a, 0x99); g_animation = animation; CMainGameComponent::ConstantFPS = 25; for (k = 0; k < 8; ++k) {
        memset(hive, 0x55, sizeof hive); hive[1] = (long)thing; ((char*)hive)[0xc] = k & 1; animation[1] = 0x100; animation[2] = k & 2 ? 0x100 : 0x102; animation[3] = 0x104; animation[0x14] = k & 4 ? 0x0200 : (long)0xfffffdff; FILL; ((CTCCreatureHive*)hive)->UpdateAnimation(); if (k & 1) { WAS 'a', 0x99); WAS 'u', (long)animation, 0x3d23d70a, 0, 0); } END;
        CHECK(hive[3] == (k == 1 ? 0x55555501 : 0x55555500) && hive[2] == 0x55555555 && hive[4] == 0x55555555); }
    CMainGameComponent::ConstantFPS = 4; g_pairs[1][0] = 0x5b; g_pairs[2][0] = 0x5c; ((char*)hive)[0xc] = 1; FILL; ((CTCCreatureHive*)hive)->UpdateAnimation(); WAS 'a', 0x13); WAS 'u', (long)animation, 0x3e800000, 0, 0); END; thing[0x12] = (long)(g_pairs + 1); ((char*)hive)[0xc] = 1; FILL; ((CTCCreatureHive*)hive)->UpdateAnimation(); WAS 'a', 0x99); g_read = 2; END;
    if (g_bad) { printf("0077d190 FAIL\n"); return 1; }
    printf("0077d190_TEST PASS\n");
    return 0;
}
