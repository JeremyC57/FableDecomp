// Behaviour test of 0x0053B321, run on the object of the row: a child of the scrolling list scrolls out, its state and its visibility go with it, the others are watched and woken again; any other child leaves its list; the base removes it; an empty list ends itself and wakes the one before; the arrows get the new numbers
#define ROW "0053b321"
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

struct L { L* Next; L* Prev; long Value; };
static L* Ring() { L* n = (L*)malloc(sizeof(L)); n->Next = n->Prev = n; n->Value = 0x55555555; return n; }
static L* Add(L* ring, long value) { L* n = (L*)malloc(sizeof(L)); n->Value = value; n->Next = ring; n->Prev = ring->Prev; ring->Prev->Next = n; ring->Prev = n; return n; }
static bool Holds(L* ring, int count, long a = 0, long b = 0, long c = 0, long d = 0, long e = 0)    // these values in this order, both ways, and no more
{
    long v[5] = { a, b, c, d, e }; L* n = ring->Next; int i; for (i = 0; i < count; ++i, n = n->Next) if (n == ring || n->Value != v[i] || n->Next->Prev != n || n->Prev->Next != n) return false;
    return n == ring && ring->Value == 0x55555555;
}
static long g_manager; static long* g_def; static long* g_self;
static void __fastcall Select(void* self, int, long n) { Did('s', (long)self, n); W(self, 0x15c) = n; }
static void __fastcall End(void* self, int, long kind, void*) { Did('v', (long)self, 62, kind); }
static void* __fastcall Definition(void* self, int, long** answer) { Did('D', (long)self); ++g_def[1]; *answer = g_def; return answer; }
namespace NUISystem { class CList; }
namespace NUISystem { class CComponent; }
template <class> class CCountedPointer;
namespace NUISystem { class CUIState; }
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace NUISystem { class CDeletion; }
namespace NUISystem { class CManager; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace std { template<> class list<NUISystem::CList *, std::allocator<NUISystem::CList *> > {  public: void* Node; friend int __cdecl ::main(); }; }
namespace NUISystem { class CList { public: virtual void RemoveChild(unsigned long a0); protected: static std::list<NUISystem::CList *, std::allocator<NUISystem::CList *> > GPreviousSelected;  friend int __cdecl ::main(); }; }
namespace NUISystem { class CComponent { public: virtual void RemoveChild(unsigned long a0);  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NUISystem::CComponent> { public: void ReleaseData();  friend int __cdecl ::main(); };
namespace std { template<> struct pair<unsigned long const, NUISystem::CUIState> { }; }
namespace std { template<> struct _Select1st<std::pair<unsigned long const, NUISystem::CUIState> > { }; }
namespace std { template<> struct less<unsigned long> { }; }
namespace std { template<> class _Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > { public: std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > & operator=(std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > const & a0);  friend int __cdecl ::main(); }; }
namespace NUISystem { class CDeletion { public: CDeletion(NUISystem::CDeletion const & a0); public: CDeletion();  friend int __cdecl ::main(); }; }
namespace NUISystem { class CManager { public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<bool, std::allocator<bool> > { public: bool * erase(bool * a0);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> > { public: NUISystem::CComponent ** erase(NUISystem::CComponent ** a0);  friend int __cdecl ::main(); }; }
void CCountedPointer<NUISystem::CComponent>::ReleaseData() { long* p = (long*)this; Did('r', p[0], *(long*)p[1]); }
std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > & std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > >::operator=(std::_Rb_tree<unsigned long, std::pair<unsigned long const, NUISystem::CUIState>, std::_Select1st<std::pair<unsigned long const, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState> > > const & a0) { memcpy(this, &a0, 12); return *this; }
void __cdecl operator delete(void * a0) { }
std::list<NUISystem::CList *, std::allocator<NUISystem::CList *> > NUISystem::CList::GPreviousSelected;
NUISystem::CDeletion::CDeletion(NUISystem::CDeletion const & a0) { ((long*)this)[0] = *(const long*)&a0; ((long*)this)[1] = (long)Ring(); }
NUISystem::CDeletion::CDeletion() { ((long*)this)[0] = 0; ((long*)this)[1] = (long)Ring(); }
void NUISystem::CComponent::RemoveChild(unsigned long a0) { Did('R', (long)this, a0); }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { Did('M'); return (NUISystem::CManager*)g_manager; }
bool * std::vector<bool, std::allocator<bool> >::erase(bool * a0) { unsigned char** p = (unsigned char**)this; Did('B', (long)this, (long)a0); memmove(a0, a0 + 1, p[1] - (unsigned char*)a0 - 1); --p[1]; return a0; }
NUISystem::CComponent ** std::vector<NUISystem::CComponent *, std::allocator<NUISystem::CComponent *> >::erase(NUISystem::CComponent ** a0) { char** p = (char**)this; Did('E', (long)this, (long)a0); memmove(a0, a0 + 1, p[1] - (char*)a0 - 4); p[1] -= 4; return a0; }
int main()
{
    static long raw[0x90], comps[5][0x10], up[1], down[1], manager[1], before[1]; static void* tl[0xb8]; static void* tc[0x31]; static void* to[4]; static void* ta[0x98]; static void* tm[3]; static void* td[2]; int c, i;
    Clear(tl, 0xb8); SLOT(tl, 165, 5); tl[161] = (void*)Select; SLOT(tl, 181, 1); tl[62] = (void*)End; tl[108] = (void*)Definition; SLOT(tl, 48, 1); Clear(tc, 0x31); SLOT(tc, 48, 1); Clear(to, 4); SLOT(to, 3, 1); Clear(ta, 0x98); SLOT(ta, 150, 1); Clear(tm, 3); SLOT(tm, 2, 1); Clear(td, 2); SLOT(td, 1, 0);
    up[0] = down[0] = (long)ta; manager[0] = (long)tm; before[0] = (long)tl; g_manager = (long)manager; for (i = 0; i < 5; ++i) { comps[i][0] = (long)tc; comps[i][1] = (long)to; }
    // children 0 .. 4; the first Scroll of them scroll, 3 does not scroll, 4 stands in no list. Front: the list stands first among the selected ones. Refs: the owners of the definition
    struct SCase { int Child, Scroll, Selected, SelectedNow; bool Up, Down, Front, Style, More; int Refs; }; static const SCase cases[] = {
        { 1, 3, 0, 0, true, true, false, false, false, 2 }, { 0, 3, 0, 0, false, true, false, false, false, 0 }, { 1, 3, 2, 1, true, false, false, false, false, 2 }, { 0, 3, 1, 1, false, false, false, false, false, 2 }, { 2, 3, 1, 1, true, true, false, false, false, 2 }, { 3, 2, 1, 1, true, true, false, false, false, 2 }, { 4, 2, 1, 1, false, true, false, false, false, 2 },
        { 0, 1, 0, 0, true, true, true, true, true, 2 }, { 0, 1, 0, 0, true, true, true, false, false, 2 }, { 0, 1, 0, 0, false, false, false, true, true, 2 }, { 0, 1, 0, 0, false, false, true, false, true, 0 } };
    for (c = 0; c < (int)(sizeof cases / sizeof cases[0]); ++c) {
        const SCase& q = cases[c]; for (i = 0; i < 0x90; ++i) raw[i] = 0x55555555; raw[0] = (long)tl; static long def[0x100]; def[0] = (long)td; def[1] = q.Refs; ((char*)def)[0x221] = q.Style; W(def, 0x13c) = 2; g_def = def; g_self = raw;
        long info[5][3], children[5][2], scroll[5] = { 0 }, still[2], states[4][3], empty[4]; unsigned char seen[4] = { 0x10, 0x11, 0x12, 0x13 }; for (i = 0; i < 5; ++i) { info[i][0] = 1; children[i][0] = (long)comps[i]; children[i][1] = (long)info[i]; } for (i = 0; i < q.Scroll; ++i) scroll[i] = (long)comps[i]; still[0] = 0x30; still[1] = (long)comps[3];
        for (i = 0; i < 4; ++i) { long* m = (long*)malloc(0x40); m[0] = m[1] = 0; m[2] = m[3] = (long)m; empty[i] = (long)m; states[i][0] = (long)m; states[i][1] = 0; states[i][2] = 0x100 * i + 1; } W(raw, 0xb0) = (long)children; W(raw, 0xb4) = (long)(children + 5); W(raw, 0x15c) = q.Selected; W(raw, 0x164) = (long)scroll; W(raw, 0x168) = (long)(scroll + q.Scroll); W(raw, 0x170) = (long)still; W(raw, 0x174) = (long)(still + 2);
        W(raw, 0x17c) = (long)states; W(raw, 0x180) = (long)(states + q.Scroll); W(raw, 0x1c8) = (long)seen; W(raw, 0x1cc) = (long)(seen + q.Scroll); W(raw, 0x1e0) = q.Up ? (long)up : 0; W(raw, 0x1e4) = q.Down ? (long)down : 0;
        L* ring = Ring(); Add(ring, q.Front ? (long)raw : (long)before); if (q.More) Add(ring, (long)before); *(L**)&NUISystem::CList::GPreviousSelected = ring;
        ((NUISystem::CList*)raw)->NUISystem::CList::RemoveChild(q.Child); bool in = q.Child < q.Scroll; int count = q.Scroll - in;
        if (in) {
            WAS 'v', (long)raw, 165, q.Child, q.Scroll - 1); WAS '+', 0, 0, 1); if (q.Selected == 0 || q.Selected == q.Scroll - 1) WAS 's', (long)raw, q.SelectedNow); WAS 'E', (long)raw + 0x164, (long)(scroll + q.Child)); WAS 'B', (long)raw + 0x1c8, (long)(seen + q.Child));
            if (count) { WAS 'v', (long)((long*)scroll[q.SelectedNow]), 48, 3, 0); for (i = 0; i < count; ++i) { long x = scroll[i]; WAS 'M'); WAS 'v', (long)manager, 2, x + 4, 0); WAS 'v', x + 4, 3, 0x19, 0); } for (i = 2; i < 6; ++i) WAS 'v', (long)((long*)scroll[q.SelectedNow] + 1), 3, i, 0); } WAS 'v', (long)raw, 181, 1, 0);
        } else if (q.Child == 3) WAS 'E', (long)raw + 0x170, (long)(still + 1)); WAS 'R', (long)raw, q.Child);
        if (!count) { WAS 'v', (long)raw, 62, 1); if (q.Front) { WAS 'D', (long)raw); if (!q.Refs) WAS 'v', (long)def, 1, 0, 0); WAS 'v', (long)raw, 48, q.Style ? 0 : 6, 0); if (q.More) WAS 'v', (long)before, 48, 3, 0); } }
        if (q.Up) WAS 'v', (long)up, 150, count, 0); if (q.Down) { WAS 'D', (long)raw); WAS 'v', (long)down, 150, count - 3, 0); if (!q.Refs) WAS 'v', (long)def, 1, 0, 0); } WAS 'r', (long)comps[q.Child], 2); END;
        CHECK(W(raw, 0x15c) == q.SelectedNow && def[1] == q.Refs && W(raw, 0x168) == (long)(scroll + count) && W(raw, 0x180) == (long)(states + count) && W(raw, 0x174) == (long)(still + (q.Child == 3 ? 1 : 2)));
        for (i = 0; i < count; ++i) { int from = in && i >= q.Child ? i + 1 : i; CHECK(scroll[i] == (long)comps[from] && states[i][0] == empty[from] && states[i][1] == 0 && states[i][2] == 0x100 * from + 1 && seen[i] == 0x10 + from); }
        CHECK(Holds(*(L**)&NUISystem::CList::GPreviousSelected, !count && q.Front ? q.More : 1 + q.More, !count && q.Front || !q.Front ? (long)before : (long)raw, (long)before)); if (g_bad) { printf("case %d\n", c); break; }
    }
    if (g_bad) { printf("0053b321 FAIL\n"); return 1; }
    printf("0053b321_TEST PASS\n");
    return 0;
}
