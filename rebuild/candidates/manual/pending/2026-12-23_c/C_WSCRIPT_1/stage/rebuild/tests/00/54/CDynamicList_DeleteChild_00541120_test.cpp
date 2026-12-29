// Behaviour test of 0x00541120, run on the object of the row: a child that scrolls leaves the scrolling list; the selection stays on its item or on the last one, the top line does not pass it, the places are made anew once the list is set up; then the base removes the child
#define ROW "00541120"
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
static void __cdecl None() { printf("%s: an entry of the table that is not expected\n", ROW); fflush(stdout); exit(1); }
static long g_ret[0x100];                                                                        // the answer of an entry
template <int S> static long __fastcall V0(void* self, int) { Did('v', (long)self, S); return g_ret[S]; }
template <int S> static long __fastcall V1(void* self, int, long a) { Did('v', (long)self, S, a); return g_ret[S]; }
template <int S> static long __fastcall V2(void* self, int, long a, long b) { Did('v', (long)self, S, a, b); return g_ret[S]; }
template <int S> static long __fastcall V4(void* self, int, long a, long b, long c, long d) { Did('v', (long)self, S, a, b); Did('+', c, d); return g_ret[S]; }
template <int S> static long __fastcall V5(void* self, int, long a, long b, long c, long d, long e) { Did('v', (long)self, S, a, b); Did('+', c, d, e); return g_ret[S]; }
typedef long (__fastcall* P0)(void*, int); typedef long (__fastcall* P1)(void*, int, long); typedef long (__fastcall* P2)(void*, int, long, long); typedef long (__fastcall* P4)(void*, int, long, long, long, long); typedef long (__fastcall* P5)(void*, int, long, long, long, long, long);
#define SLOT(table, n, kind) { P##kind entry = V##kind<n>; table[n] = (void*)entry; }
static void Clear(void** table, int count) { for (int i = 0; i < count; ++i) table[i] = (void*)None; }
namespace NUISystem { class CDynamicList; }
namespace NUISystem { class CComponent; }
namespace NUISystem { class CDynamicList { public: virtual void RemoveChild(unsigned long a0);  friend int __cdecl ::main(); }; }
namespace NUISystem { class CComponent { public: virtual void RemoveChild(unsigned long a0);  friend int __cdecl ::main(); }; }
void NUISystem::CComponent::RemoveChild(unsigned long a0) { Did('R', (long)this, a0); }
int main()
{
    static long raw[0x80]; static void* table[0x90]; Clear(table, 0x90); SLOT(table, 142, 0); int i;
    struct SCase { int Child, Count, Selected, Top, Ready, SelectedNow, TopNow; };    // children 0 to 4 are 0x10 .. 0x50; the scrolling list holds children 1, 2, 3, 4 as far as Count goes
    static const SCase cases[] = { { 1, 4, 2, 0, 1, 1, 0 }, { 2, 4, 1, 1, 1, 1, 1 }, { 4, 4, 3, 3, 1, 2, 2 }, { 3, 4, 3, 3, 0, 2, 2 }, { 1, 1, 0, 0, 1, 0, 0 }, { 1, 1, 0, 1, 1, 0, 0 }, { 4, 4, 0, 0, 1, 0, 0 }, { 2, 2, 1, 1, 1, 0, 0 }, { 0, 4, 2, 1, 1, 2, 1 }, { 4, 3, 2, 1, 1, 2, 1 }, { 1, 4, 0, 2, 1, 0, 1 }, { 1, 1, -1, 0, 1, 0, 0 }, { 4, 4, -1, 0, 1, 2, 0 } };
    for (int c = 0; c < (int)(sizeof cases / sizeof cases[0]); ++c) {
        const SCase& q = cases[c]; long children[5][2] = { { 0x10, 1 }, { 0x20, 1 }, { 0x30, 1 }, { 0x40, 1 }, { 0x50, 1 } }, scroll[4] = { 0x20, 0x30, 0x40, 0x50 }; for (i = 0; i < 0x80; ++i) raw[i] = 0x55555555; raw[0] = (long)table;
        W(raw, 0xb0) = (long)children; W(raw, 0xb4) = (long)(children + 5); W(raw, 0x15c) = q.Ready; W(raw, 0x168) = q.Top; W(raw, 0x16c) = q.Selected; W(raw, 0x174) = (long)scroll; W(raw, 0x178) = (long)(scroll + q.Count);
        ((NUISystem::CDynamicList*)raw)->NUISystem::CDynamicList::RemoveChild(q.Child); bool in = q.Child >= 1 && q.Child <= q.Count; if (in && q.Ready) WAS 'v', (long)raw, 142, 0, 0); WAS 'R', (long)raw, q.Child); END;
        CHECK(W(raw, 0x16c) == q.SelectedNow && W(raw, 0x168) == q.TopNow && W(raw, 0x174) == (long)scroll && W(raw, 0x178) == (long)(scroll + q.Count - in)); for (i = 0; i < q.Count - in; ++i) CHECK(scroll[i] == 0x20 + 0x10 * (in && i >= q.Child - 1 ? i + 1 : i));
        if (g_bad) { printf("case %d\n", c); break; } ((NUISystem::CDynamicList*)raw)->NUISystem::CDynamicList::RemoveChild(5); ((NUISystem::CDynamicList*)raw)->NUISystem::CDynamicList::RemoveChild(0xffffffff); END;
    }
    if (g_bad) { printf("00541120 FAIL\n"); return 1; }
    printf("00541120_TEST PASS\n");
    return 0;
}
