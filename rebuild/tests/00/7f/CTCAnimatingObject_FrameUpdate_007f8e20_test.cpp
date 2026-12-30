// Behaviour test of 0x007F8E20, run on the object of the row: an ended animation is over; when none runs, the first queued one starts and its node goes; the animation gets one frame of time, less while the time is slow and the thing is touched by it; without the component the word on the stack is asked
#define ROW "007f8e20"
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
static long* g_animation; static long g_world[0x20]; static bool g_affected;
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
extern "C" void __cdecl free(void* p) { Did('f', (long)p); }
class CTCAnimatingObject;
class CMainGameComponent;
class CAnimateThing;
class CAnimateThingUpdate;
class CBulletTimeManager;
class CThing;
class CTCBase;
class CWorld;
class CAnimInit;
class CTCAnimationComplex;
class CTCAnimatingObject { public: virtual void FrameUpdate(); private: void PlayAnimation(CAnimInit const & a0, long a1);  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CAnimateThing { public: void Update(CAnimateThingUpdate const & a0);  friend int __cdecl ::main(); };
class CBulletTimeManager { public: float GetBulletTimeSlowdownMultiplier() const;  friend int __cdecl ::main(); };
class CThing { public: bool IsAffectedByBulletTime() const;  friend int __cdecl ::main(); };
class CTCBase { protected: CWorld const & PeekWorld() const;  friend int __cdecl ::main(); };
class CTCAnimationComplex { public: CAnimateThing & GetAnimation();  friend int __cdecl ::main(); };
long CMainGameComponent::ConstantFPS;
void CAnimateThing::Update(CAnimateThingUpdate const & a0) { const long* u = (const long*)&a0; Did('u', (long)this, u[0], u[1], u[2]); }
float CBulletTimeManager::GetBulletTimeSlowdownMultiplier() const { Did('s', (long)this); return 2.0f; }
bool CThing::IsAffectedByBulletTime() const { Did('?', (long)this); return g_affected; }
CWorld const & CTCBase::PeekWorld() const { Did('w', (long)this); return *(const CWorld*)g_world; }
void CTCAnimatingObject::PlayAnimation(CAnimInit const & a0, long a1) { Did('P', (long)this, (long)&a0, a1); }
CAnimateThing & CTCAnimationComplex::GetAnimation() { Did('a', (long)this); return *(CAnimateThing*)g_animation; }
int main()
{
    g_read = g_did = 0;
    static long thing[0x80], animation[0x20]; long object[7], head[4], node[2][4], slow[8]; int k; g_animation = animation; g_world[0x1a] = (long)slow; CMainGameComponent::ConstantFPS = 25;
    for (k = 0; k < 256; ++k) {
        bool running = (k & 1) != 0, none = (k & 2) != 0, ended = (k & 4) != 0; int queued = k >> 3 & 1; bool forced = (k & 16) != 0, other = (k & 32) != 0; g_affected = (k & 64) != 0; bool two = (k & 128) != 0; if (two && !queued) continue;
        Thing(thing, 0x5a, 0x99); memset(object, 0x55, sizeof object); object[1] = (long)thing; ((char*)object)[0xc] = running; object[5] = (long)head; head[0] = head[1] = (long)head; if (queued) { head[0] = head[1] = (long)node[0]; node[0][0] = node[0][1] = (long)head; } if (two) { node[0][0] = head[1] = (long)node[1]; node[1][0] = (long)head; node[1][1] = (long)node[0]; }
        animation[1] = 0x100; animation[2] = none ? 0x100 : 0x102; animation[3] = 0x104; animation[0x14] = ended ? 0x0200 : (long)0xfffffdff; memset(slow, 0, sizeof slow); slow[0] = 0x66; slow[2] = 0x67; ((char*)slow)[0xc] = forced; ((char*)slow)[0xd] = !forced; slow[1] = other;
        FILL; ((CTCAnimatingObject*)object)->CTCAnimatingObject::FrameUpdate(); bool still = running && !none && !ended;
        WAS 'a', 0x99); if (!still && queued) { WAS 'P', (long)object, (long)(node[0] + 2), -1); WAS 'f', (long)node[0]); } WAS 'w', (long)object); if (forced || other) { WAS '?', (long)thing); if (g_affected) { WAS 'w', (long)object); WAS 's', (long)slow); } } WAS 'u', (long)animation, (forced || other) && g_affected ? 0x3ca3d70a : 0x3d23d70a, 0, 0); END;
        CHECK(object[3] == (still ? 0x55555501 : 0x55555500)); if (!still && queued) CHECK(head[0] == (long)(two ? node[1] : head) && head[1] == (long)(two ? node[1] : head)); if (!still && two) CHECK(node[1][1] == (long)head && node[1][0] == (long)head); if (still && queued) CHECK(head[0] == (long)node[0]);
    }
    head[0] = head[1] = (long)head; Thing(thing, 0x5a, 0x99); g_pairs[1][0] = 0x5b; g_pairs[2][0] = 0x5c; slow[3] = slow[1] = 0; FILL; ((CTCAnimatingObject*)object)->CTCAnimatingObject::FrameUpdate(); WAS 'a', 0x13); WAS 'w', (long)object); g_read = 3; END; thing[0x12] = (long)(g_pairs + 1); FILL; ((CTCAnimatingObject*)object)->CTCAnimatingObject::FrameUpdate(); WAS 'a', 0x99); g_read = 3; END;
    thing[10] = ~thing[10]; FILL; ((CTCAnimatingObject*)object)->CTCAnimatingObject::FrameUpdate(); WAS 'a', 0x5a5a5a5a); g_read = 3; END;
    if (g_bad) { printf("007f8e20 FAIL\n"); return 1; }
    printf("007f8e20_TEST PASS\n");
    return 0;
}
