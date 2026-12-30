// Behaviour test of 0x0068B2E0, run on the object of the row: every action number up to 0x11f for a pressed, a released, a held and no button, with and without a map and with a manager that is observed: the event, the movement of the map or the game event, and whether it is marked as done
#define ROW "0068b2e0"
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
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
static long g_hero[0x80], g_manager[0x40], g_event[8], g_screen[8]; static int g_button, g_action; static float g_wheel; static bool g_observed;
static bool Asked(const void* screen, const void* event, int button) { if (screen != g_screen || event != g_event) ++g_bad; return button == g_button; }
static void __fastcall SetEvent(void* self, int, long event) { Did('e', (long)self, event); }
static bool __fastcall IsExclusivelyObserved(void* self, int) { if (self != g_manager) ++g_bad; return g_observed; }
static void __fastcall SetRightStickForce(void* self, int, const long* force) { Did('f', (long)self, force[0], force[1]); }
static void __fastcall GetPInventory(void* self, int) { Did('i', (long)self); }
static const long ONE = 0x3f800000, MINUS = 0xbf800000;
class CInputProcessInventoryExperienceScreen;
class CInputEvent;
class CProcessedInput;
class CMainGameComponent;
namespace NUISystem { class CManager; }
class CTCInventoryMap;
class C2DVector;
class CInputProcessGameBase;
class CGameEvent;
class CPlayerManager;
enum EGameAction { };
class CPlayer;
class CThingPlayerCreature;
class CInputProcessInventoryExperienceScreen { public: virtual void ProcessInput(CInputEvent const & a0, CProcessedInput & a1);  friend int __cdecl ::main(); };
class CInputEvent { public: float GetMouseWheelMovement() const;  friend int __cdecl ::main(); };
class CProcessedInput { public: void SetAsPerformedEvent();  friend int __cdecl ::main(); };
class CMainGameComponent { public: void AddGameEvent(CGameEvent const & a0); protected: static CMainGameComponent * PMainGameComponent;  friend int __cdecl ::main(); };
namespace NUISystem { class CManager { public: void ScrollMenu(long a0); public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
class CTCInventoryMap { public: void PanMap(C2DVector a0);  friend int __cdecl ::main(); };
class C2DVector {  public: long X, Y; C2DVector(const C2DVector& o) : X(o.X), Y(o.Y) { } friend int __cdecl ::main(); };
class CInputProcessGameBase { protected: bool IsEventButtonHeld(CInputEvent const & a0) const; protected: bool IsEventButtonReleased(CInputEvent const & a0) const; public: bool IsEventGameAction(EGameAction a0, CInputEvent const & a1) const; protected: bool IsEventButtonPressed(CInputEvent const & a0) const;  friend int __cdecl ::main(); };
class CPlayerManager { public: long GetMainPlayerNumber() const;  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
CMainGameComponent * CMainGameComponent::PMainGameComponent;
void CProcessedInput::SetAsPerformedEvent() { Did('p', (long)this); }
void NUISystem::CManager::ScrollMenu(long a0) { Did('w', (long)this, a0); }
float CInputEvent::GetMouseWheelMovement() const { if ((long*)this != g_event) ++g_bad; return g_wheel; }
void CTCInventoryMap::PanMap(C2DVector a0) { Did('m', (long)this, a0.X, a0.Y); }
bool CInputProcessGameBase::IsEventButtonHeld(CInputEvent const & a0) const { return Asked(this, &a0, 3); }
void CMainGameComponent::AddGameEvent(CGameEvent const & a0) { const unsigned char* e = (const unsigned char*)&a0; Did('g', (long)this, *(const long*)e, e[4], e[0x25] | e[0x26] << 8 | e[0x27] << 16); }
long CPlayerManager::GetMainPlayerNumber() const { if ((long)this != 0x7100) ++g_bad; return 3; }
bool CInputProcessGameBase::IsEventButtonReleased(CInputEvent const & a0) const { return Asked(this, &a0, 2); }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { return (NUISystem::CManager*)g_manager; }
bool CInputProcessGameBase::IsEventGameAction(EGameAction a0, CInputEvent const & a1) const { Asked(this, &a1, 0); return a0 == g_action; }
bool CInputProcessGameBase::IsEventButtonPressed(CInputEvent const & a0) const { return Asked(this, &a0, 1); }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { if ((long)this != 0x7200) ++g_bad; return (CThingPlayerCreature*)g_hero; }
int main()
{
    g_read = g_did = 0;
    static long processed; void* table[40]; memset(table, 0, sizeof table); table[0] = (void*)SetEvent; table[8] = (void*)IsExclusivelyObserved; table[38] = (void*)SetRightStickForce; g_manager[0] = (long)table; void* own[10] = { 0 }; own[9] = (void*)GetPInventory; g_screen[0] = (long)own; g_screen[6] = 0x7200;
    static long game[16]; game[7] = 0x7100; CInputProcessInventoryExperienceScreen* s = (CInputProcessInventoryExperienceScreen*)g_screen; int a, b, k, e;
    static const long events[3][4] = { { 0x1a, 5, 6, 7 }, { 0x1c, 0x1d, -1, -1 }, { 0x1f, 0x20, 6, 7 } };   // select, unselect, up, down for a pressed, released and held button
    CMainGameComponent::PMainGameComponent = (CMainGameComponent*)game; g_event[3] = 0x1111; g_event[4] = 0x2222;
    for (k = 0; k < 4; ++k) for (b = 0; b < 5; ++b) for (a = 0; a < 0x120; ++a) {
        Thing(g_hero, 0x1b, 0x99); if (k & 1) g_hero[8] = ~g_hero[8]; g_observed = (k & 2) != 0; g_button = b; g_action = a; g_wheel = k & 1 ? -300.0f : 130.0f; long* m = g_manager; m[0x2c] = m[0x2d] = 0x55; bool done = true;
        FILL; s->CInputProcessInventoryExperienceScreen::ProcessInput(*(CInputEvent*)g_event, *(CProcessedInput*)&processed); 
        if (b >= 1 && b <= 3) {
            e = a == 0x19 ? events[b - 1][0] : a == 0x4c ? events[b - 1][1] : a == 0x58 ? events[b - 1][2] : a == 0x59 ? events[b - 1][3] : -1;
            if (b == 1 && a >= 0x25 && a <= 0x28) e = a == 0x25 ? 0 : a == 0x26 ? 1 : a == 0x27 ? 5 : 4;
            if (e >= 0) { if (!(g_observed && b == 1 && (a == 0x27 || a == 0x28))) WAS 'e', (long)m, e); }
            else if (b == 2 && a == 0x48 && !g_observed) WAS 'g', (long)game, 0x1b, 3, 0x000100);
            else if (b == 3 && a == 0x67) { WAS 'f', (long)m, ONE, ONE); WAS 'e', (long)m, 0xc); } else if (b == 3 && a == 0x66) { WAS 'f', (long)m, MINUS, MINUS); WAS 'e', (long)m, 0xd); }
            else if (b == 3 && a >= 0x68 && a <= 0x6b) { if (!(k & 1)) WAS 'm', 0x99, a == 0x68 ? MINUS : a == 0x69 ? ONE : 0, a == 0x6a ? ONE : a == 0x6b ? MINUS : 0); }
            else done = false;
        } else if (a == 0x47) { WAS 'e', (long)m, 0x19); CHECK(m[0x2c] == 0x1111 && m[0x2d] == 0x2222); } else if (a == 0x65) WAS 'w', (long)m, k & 1 ? -3 : 1); else done = false;
        if (done) WAS 'p', (long)&processed); END; if (b >= 1 && b <= 3 || a != 0x47) CHECK(m[0x2c] == 0x55);
    }
    Thing(g_hero, 0x1b, 0x99); g_pairs[1][0] = 0x1a; g_pairs[2][0] = 0x1c; g_button = 3; g_action = 0x69; FILL; s->CInputProcessInventoryExperienceScreen::ProcessInput(*(CInputEvent*)g_event, *(CProcessedInput*)&processed); WAS 'm', 0x13, ONE, 0); WAS 'p', (long)&processed); END;
    if (g_bad) { printf("0068b2e0 FAIL\n"); return 1; }
    printf("0068b2e0_TEST PASS\n");
    return 0;
}
