// Behaviour test of 0x0056F30B, run on the object of the row: the scene is drawn again from this frame, the two sound groups get their volume back, every tutorial sound stops, the exit sound plays, the screen closes, the message goes out
#define ROW "0056f30b"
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
static long g_world, g_profile, g_manager; static long* g_def;
static void __fastcall Gain(void* self, int, long group, long volume, long seconds) { Did('g', (long)self, group, volume, seconds); }
static void* __fastcall MiscDef(void* self, int, long** answer) { Did('q', (long)self); ++g_def[1]; *answer = g_def; return answer; }    // the answer holds the definition
class CTCInventoryExperience;
class CMainGameComponent;
class CWorld;
namespace NUISystem { class CManager; }
class CMessageEventManager;
class CMessageEvent;
enum EMessageEventType { };
class C3DVector;
class CThing;
class CUserProfileManager;
class CASoundManager;
class CTCBase;
class CTCInventoryExperience { public: virtual void CloseInventory();  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent; protected: static long ConstantFPS;  friend int __cdecl ::main(); };
class CWorld { public: static long __fastcall GetFrame();  friend int __cdecl ::main(); };
namespace NUISystem { class CManager { public: static void __fastcall OnCloseMenus(); public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
class CMessageEventManager { public: CMessageEvent * AddMessage(EMessageEventType a0, unsigned long a1, C3DVector const & a2, CThing * a3, CThing * a4, float a5, float a6, long a7);  friend int __cdecl ::main(); };
class CUserProfileManager { public: static CUserProfileManager & __fastcall Get();  friend int __cdecl ::main(); };
class CTCBase { protected: CWorld & GetWorld() const;  friend int __cdecl ::main(); };
CMainGameComponent * CMainGameComponent::PMainGameComponent;
long CMainGameComponent::ConstantFPS;
long __fastcall CWorld::GetFrame() { Did('f'); return 0x1234; }
void __fastcall NUISystem::CManager::OnCloseMenus() { Did('o'); }
CMessageEvent * CMessageEventManager::AddMessage(EMessageEventType a0, unsigned long a1, C3DVector const & a2, CThing * a3, CThing * a4, float a5, float a6, long a7) { const long* p = (const long*)&a2; Did('a', (long)this, a0, a1, p[0] | p[1] | p[2]); Did('A', (long)a3, (long)a4, *(long*)&a5 | *(long*)&a6, a7); return 0; }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { Did('m'); return (NUISystem::CManager*)g_manager; }
CUserProfileManager & __fastcall CUserProfileManager::Get() { Did('p'); return *(CUserProfileManager*)g_profile; }
CASoundManager * PSoundManager;
CWorld & CTCBase::GetWorld() const { Did('w', (long)this); return *(CWorld*)g_world; }
int main()
{
    static long raw[0xc0], world[0x40], game[0x10], display[0x10], engine[2], sound[2], emitter[2], profile[0x40], manager[2], def[0x100]; static void* te[0x60]; static void* ts[0x60]; static void* tm[0x40]; static void* tx[0x60]; static void* td[4]; static void* tr[0x60]; int k, n;
    Clear(te, 0x60); SLOT(te, 76, 1); SLOT(te, 56, 2); Clear(ts, 0x60); ts[46] = (void*)Gain; SLOT(ts, 9, 0); g_ret[9] = (long)emitter; Clear(tx, 0x60); SLOT(tx, 9, 1); Clear(tm, 0x40); SLOT(tm, 40, 2); tm[42] = (void*)MiscDef; Clear(td, 4); SLOT(td, 1, 0); Clear(tr, 0x60); SLOT(tr, 89, 1);
    engine[0] = (long)te; sound[0] = (long)ts; emitter[0] = (long)tx; manager[0] = (long)tm; def[0] = (long)td; raw[0] = (long)tr; game[10] = (long)display; display[11] = (long)engine; world[0x18] = 0x660; g_world = (long)world; g_profile = (long)profile; g_manager = (long)manager; g_def = def;
    CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; CMainGameComponent::ConstantFPS = 30; F(profile, 0x24) = 0.25f; F(profile, 0xe4) = 0.75f; W(raw, 0x134) = (long)&h;
    for (k = 0; k < 5; ++k) {
        N* order[6] = { &a, &b, &c, &d, &e, &f }; if (k == 1) Empty(); else Build(0); for (n = 0; n < 6; ++n) order[n]->Value[0] = 0x100 + n; PSoundManager = k == 2 ? 0 : (CASoundManager*)sound; profile[3] = k == 3 ? 0x100 : 1; if (k == 4) profile[3] = 0x80; def[1] = k == 3 ? 0 : 3; world[0x23] = 0;
        ((CTCInventoryExperience*)raw)->CTCInventoryExperience::CloseInventory(); long volume = k == 3 ? 0x3e800000 : 0x3f400000;
        WAS 'v', (long)engine, 76, 1, 0); WAS 'w', (long)raw); WAS 'f'); if (k != 2) { WAS 'p'); WAS 'g', (long)sound, 0x10, volume, 0); WAS 'p'); WAS 'g', (long)sound, 0x80, volume, 0); if (k != 1) for (n = 0; n < 6; ++n) { WAS 'v', (long)sound, 9, 0, 0); WAS 'v', (long)emitter, 9, 0x100 + n, 0); } }
        WAS 'm'); WAS 'm'); WAS 'q', (long)manager); WAS 'v', (long)manager, 40, (long)def + 0x1a8, 1); if (k == 3) WAS 'v', (long)def, 1, 0, 0); WAS 'v', (long)raw, 89, 1, 0); WAS 'v', (long)engine, 56, 0, 0); WAS 'w', (long)raw); WAS 'a', 0x660, 0x4a, 300, 0); WAS 'A', 0, 0, 0, 0); WAS 'o'); END;
        CHECK(world[0x23] == 0x1234 && def[1] == (k == 3 ? 0 : 3));
    }
    if (g_bad) { printf("0056f30b FAIL\n"); return 1; }
    printf("0056f30b_TEST PASS\n");
    return 0;
}
