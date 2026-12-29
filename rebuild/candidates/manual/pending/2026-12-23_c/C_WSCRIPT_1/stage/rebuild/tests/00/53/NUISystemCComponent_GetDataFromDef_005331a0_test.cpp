// Behaviour test of 0x005331A0, run on the object of the row: the definition gives the action on destruction, kind, flags and layer, one state for each of its states in their order, one child for each of its children and the shapes; everything taken on the way is let go
#define ROW "005331a0"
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

struct N { unsigned char Color; unsigned char Pad[3]; N* Parent; N* Left; N* Right; long Key; long Value[11]; };
static N h, a, b, c, d, e, f, g;                      // the header and the nodes 10 20 30 40 50 60; g is spare
static long g_tree[2];                                // the header pointer and the number of nodes
static void Link(N* n, N* parent, N* left, N* right, long key) { memset(n, 0, sizeof *n); n->Color = 1; n->Parent = parent; n->Left = left; n->Right = right; n->Key = key; }
static void Build(long bias)
{
    Link(&h, &d, &a, &f, 0x55555555); h.Color = 0; Link(&d, &h, &b, &f, 40 + bias); Link(&b, &d, &a, &c, 20 + bias); Link(&a, &b, 0, 0, 10 + bias);
    Link(&c, &b, 0, 0, 30 + bias); Link(&f, &d, &e, 0, 60 + bias); Link(&e, &f, 0, 0, 50 + bias); Link(&g, 0, 0, 0, 0); g_tree[0] = (long)&h; g_tree[1] = 6;
}
static void Empty() { Link(&h, 0, &h, &h, 0x55555555); h.Color = 0; g_tree[0] = (long)&h; g_tree[1] = 0; }
static long* g_def; static long g_action, g_info, g_new, g_id, g_actionInfo[3], g_child[16]; static bool g_keep;
static void State(long* to, const long* from) { for (int i = 0; i < 9; ++i) to[i] = from[i] * 3 + i; }                    // what the test's CUIState takes from its definition
static N* Next(N* x) { if (x->Right) { x = x->Right; while (x->Left) x = x->Left; return x; } N* y = x->Parent; while (x == y->Right) { x = y; y = y->Parent; } return x->Right != y ? y : x; }
static void __fastcall EndAction(void* data) { Did('x', (long)data); }
static void* __fastcall Definition(void* self, int, long** answer) { Did('D', (long)self); ++g_def[1]; *answer = g_def; return answer; }
static void __fastcall Destruction(void* self, int, long* action) { CHECK(*(long*)action[0] == ((long*)g_def)[0xd4 / 4]); Did('X', (long)self, action[0], *(long*)action[0]); }
static void __fastcall Child(void* self, int, long* child) { long* info = (long*)child[1]; Did('c', (long)self, child[0], info ? info[0] : 0); if (info) { CHECK(info[2] == child[0]); g_child[g_id] = (long)info; if (g_keep) ++info[0]; } }
namespace NUISystem { class CComponent; }
template <class> class CCountedPointer;
namespace std { template <class> class _Rb_global; }
namespace std { struct _Rb_tree_node_base; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
namespace NUISystem { class CManager; }
namespace NUISystem { class CUIState; }
namespace NUISystem { class CUIStateDef; }
namespace NUISystem { class CAction; }
namespace NUISystem { class CComponent { public: void GetDataFromDef();  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NUISystem::CComponent> { public: static void __fastcall DeleteData(void * a0);  friend int __cdecl ::main(); };
namespace std { template<> class _Rb_global<bool> { public: static void __cdecl _Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<unsigned long, std::allocator<unsigned long> > { public: std::vector<unsigned long, std::allocator<unsigned long> > & operator=(std::vector<unsigned long, std::allocator<unsigned long> > const & a0);  friend int __cdecl ::main(); }; }
namespace NUISystem { class CManager { public: NUISystem::CComponent * CreateComponent(long a0); public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
namespace NUISystem { class CUIState { public: CUIState(NUISystem::CUIStateDef const & a0);  friend int __cdecl ::main(); }; }
namespace NUISystem { class CAction { public: CAction();  friend int __cdecl ::main(); }; }
template<> class CCountedPointer<NUISystem::CAction> { public: CCountedPointer(NUISystem::CAction * a0);  friend int __cdecl ::main(); };
void __fastcall CCountedPointer<NUISystem::CComponent>::DeleteData(void * a0) { Did('z', (long)a0); }
void * __cdecl operator new(unsigned int a0) { Did('n', a0); g_new = (long)malloc(a0); return (void*)g_new; }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
void __cdecl std::_Rb_global<bool>::_Rebalance(std::_Rb_tree_node_base * a0, std::_Rb_tree_node_base *& a1) { *(unsigned char*)a0 = 1; Did('b'); }
std::vector<unsigned long, std::allocator<unsigned long> > & std::vector<unsigned long, std::allocator<unsigned long> >::operator=(std::vector<unsigned long, std::allocator<unsigned long> > const & a0) { Did('e', (long)this, (long)&a0); return *this; }
NUISystem::CComponent * NUISystem::CManager::CreateComponent(long a0) { Did('C', (long)this, a0); g_id = a0; return (NUISystem::CComponent*)(a0 ? 0x100 + a0 : 0); }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { Did('M'); return (NUISystem::CManager*)0x990; }
NUISystem::CUIState::CUIState(NUISystem::CUIStateDef const & a0) { Did('S', (long)&a0); State((long*)this, (const long*)&a0); }
CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction * a0) { Did('P', (long)a0); g_info = (long)g_actionInfo; g_actionInfo[0] = 1; g_actionInfo[1] = (long)EndAction; g_actionInfo[2] = (long)a0; ((long*)this)[0] = (long)a0; ((long*)this)[1] = (long)g_actionInfo; }
NUISystem::CAction::CAction() { g_action = (long)this; memset(this, 0x55, 0x10); Did('A', (long)this); }
int main()
{
    static long raw[0x80], def[0x100], states[4][0x7c / 4], children[3] = { 7, 0, 9 }; static void* table[0x90]; static void* gone[2]; Clear(table, 0x90); table[108] = (void*)Definition; table[130] = (void*)Destruction; table[59] = (void*)Child; Clear(gone, 2); SLOT(gone, 1, 0); int k, i, n, bit;
    static const int at[8] = { 0x1f8, 0xbf, 0x1dc, 0x188, 0xbc, 0x208, 0x209, 0xbd }; static const int flag[8] = { 0x80, 0x40, 0x20, 0x100, 0x200, 0x4000, 0x8000, 0 };     // the switches of the definition, their bits in Flags and FlagsSetTwo; the last one has none
    for (n = 0; n < 4; ++n) for (i = 0; i < 0x7c / 4; ++i) states[n][i] = 0x1000 * (n + 1) + i;
    for (k = 0; k < 12; ++k) {
        for (i = 0; i < 0x80; ++i) raw[i] = 0x55555555; for (i = 0; i < 0x100; ++i) def[i] = 0; raw[0] = (long)table; def[0] = (long)gone; def[1] = k == 1 ? 0 : 2; g_def = def; Empty(); W(raw, 0x24) = (long)&h; W(raw, 0x28) = 0; W(raw, 0x12c) = 0x77001177;
        long action = k & 1 ? 0x7d6 : 0, kind = k * 0x25 + 3; int stateCount = k % 5, childCount = k % 4; W(def, 0xd4) = action; W(def, 0x3c) = kind; W(def, 0xb4) = 0x11111180 + k; W(def, 0x40) = (long)states[0]; W(def, 0x44) = (long)states[stateCount]; W(def, 0x70) = (long)children; W(def, 0x74) = (long)(children + childCount);
        int bits = 0; for (bit = 0; bit < 8; ++bit) if (k == bit || k == 8 || k == 9 && (bit & 1)) { ((char*)def)[at[bit]] = 1; bits |= flag[bit]; } g_keep = k == 10;
        ((NUISystem::CComponent*)raw)->GetDataFromDef(); WAS 'D', (long)raw);
        if (action) { WAS 'n', 0x10); WAS 'A', g_action); WAS 'P', g_action); WAS 'X', (long)raw, g_action, action); WAS 'x', g_action); WAS 'd', g_info); }
        for (i = 0; i < stateCount; ++i) { WAS 'S', (long)states[i]); WAS 'b'); }
        for (i = 0; i < childCount; ++i) { long id = children[i], child = id ? 0x100 + id : 0; WAS 'M'); WAS 'C', 0x990, id); if (id) WAS 'n', 12); WAS 'c', (long)raw, child, id ? 1 : 0); if (id && !g_keep) { WAS 'z', child); WAS 'd', g_child[id]); } }
        WAS 'e', (long)raw + 0xe4, (long)def + 0x214); if (k == 1) WAS 'v', (long)def, 1, 0, 0); END; CHECK(def[1] == (k == 1 ? 0 : 2));
        CHECK(W(raw, 0x12c) == (long)((((kind & 0x1f) | (bits & 0xff)) & 0xff) | (kind & 0xff) << 8 | ((bits >> 8 & 0xff) << 16) | (unsigned long)(0x80 + k) << 24));
        CHECK(W(raw, 0x28) == stateCount); N* x = h.Left; for (i = 0; i < stateCount; ++i, x = Next(x)) { CHECK(x != &h && x->Key == i); long want[9]; State(want, states[i]); CHECK(!memcmp(x->Value, want, 0x21)); } CHECK(x == &h);
        if (g_bad) { printf("case %d\n", k); break; }
    }
    if (g_bad) { printf("005331a0 FAIL\n"); return 1; }
    printf("005331a0_TEST PASS\n");
    return 0;
}
