// Behaviour test of 0x00691130, run on the object of the row: every action number up to 0x11f for a pressed, a released, a held and no button, while the screen is open; nothing when it is closed, is closing or is missing
#define ROW "00691130"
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
class CInputProcessQuestCompletionUI;
class CInputEvent;
class CProcessedInput;
namespace NUISystem { class CManager; }
class CInputProcessGameBase;
class CTCQuestCompletionUI;
enum EGameAction { };
class CPlayer;
class CThingPlayerCreature;
class CInputProcessQuestCompletionUI { public: virtual void ProcessInput(CInputEvent const & a0, CProcessedInput & a1);  friend int __cdecl ::main(); };
class CInputEvent { public: float GetMouseWheelMovement() const;  friend int __cdecl ::main(); };
class CProcessedInput { public: void SetAsPerformedEvent();  friend int __cdecl ::main(); };
namespace NUISystem { class CManager { public: void ScrollMenu(long a0); public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
class CInputProcessGameBase { protected: bool IsEventButtonHeld(CInputEvent const & a0) const; protected: bool IsEventButtonReleased(CInputEvent const & a0) const; public: bool IsEventGameAction(EGameAction a0, CInputEvent const & a1) const; protected: bool IsEventButtonPressed(CInputEvent const & a0) const;  friend int __cdecl ::main(); };
class CTCQuestCompletionUI { public: void Deactivate();  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const;  friend int __cdecl ::main(); };
void NUISystem::CManager::ScrollMenu(long a0) { Did('w', (long)this, a0); }
float CInputEvent::GetMouseWheelMovement() const { if ((long*)this != g_event) ++g_bad; return g_wheel; }
bool CInputProcessGameBase::IsEventButtonHeld(CInputEvent const & a0) const { return Asked(this, &a0, 3); }
bool CInputProcessGameBase::IsEventButtonReleased(CInputEvent const & a0) const { return Asked(this, &a0, 2); }
void CTCQuestCompletionUI::Deactivate() { Did('q', (long)this); }
void CProcessedInput::SetAsPerformedEvent() { Did('p', (long)this); }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { return (NUISystem::CManager*)g_manager; }
bool CInputProcessGameBase::IsEventGameAction(EGameAction a0, CInputEvent const & a1) const { Asked(this, &a1, 0); return a0 == g_action; }
bool CInputProcessGameBase::IsEventButtonPressed(CInputEvent const & a0) const { return Asked(this, &a0, 1); }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { if ((long)this != 0x7200) ++g_bad; return (CThingPlayerCreature*)g_hero; }
int main()
{
    g_read = g_did = 0;
    static long processed; void* table[40]; memset(table, 0, sizeof table); table[0] = (void*)SetEvent; table[8] = (void*)IsExclusivelyObserved; table[38] = (void*)SetRightStickForce; g_manager[0] = (long)table; void* own[10] = { 0 }; own[9] = (void*)GetPInventory; g_screen[0] = (long)own; g_screen[6] = 0x7200;
    static long game[16]; game[7] = 0x7100; CInputProcessQuestCompletionUI* s = (CInputProcessQuestCompletionUI*)g_screen; int a, b, k, e;
    static const long events[3][4] = { { 0x1a, 5, 6, 7 }, { 0x1c, 0x1d, -1, -1 }, { 0x1f, 0x20, 6, 7 } };   // select, unselect, up, down for a pressed, released and held button
    long ui[12]; g_event[3] = 0x1111; g_event[4] = 0x2222;
    for (k = 0; k < 7; ++k) for (b = 0; b < 5; ++b) for (a = 0; a < 0x120; ++a) {
        Thing(g_hero, 0xfc, (long)ui); memset(ui, 0, sizeof ui); ((char*)ui)[0xc] = k != 4; ((char*)ui)[0x1c] = k == 5; ui[8] = k; if (k == 6) g_hero[0xf] = ~g_hero[0xf]; bool open = k < 4; g_button = b; g_action = a; g_wheel = k & 1 ? -300.0f : 130.0f; long* m = g_manager; m[0x2c] = m[0x2d] = 0x55; bool done = open;
        FILL; s->CInputProcessQuestCompletionUI::ProcessInput(*(CInputEvent*)g_event, *(CProcessedInput*)&processed); (void)game;
        if (open) {
            if (b >= 1 && b <= 3) { e = a == 0x19 ? events[b - 1][0] : a == 0x4c ? events[b - 1][1] : a == 0x58 ? events[b - 1][2] : a == 0x59 ? events[b - 1][3] : -1; if (e >= 0) WAS 'e', (long)m, e); else if (b == 1 && a == 0x48) { if (k < 2) WAS 'q', (long)ui); } else done = false; }
            else if (a == 0x47) { WAS 'e', (long)m, 0x19); CHECK(m[0x2c] == 0x1111 && m[0x2d] == 0x2222); } else if (a == 0x65) WAS 'w', (long)m, k & 1 ? -3 : 1); else done = false;
        }
        if (done) WAS 'p', (long)&processed); END;
    }
    if (g_bad) { printf("00691130 FAIL\n"); return 1; }
    printf("00691130_TEST PASS\n");
    return 0;
}
