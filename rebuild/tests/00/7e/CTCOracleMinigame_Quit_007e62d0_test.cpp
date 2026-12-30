// Behaviour test of 0x007E62D0, run on the object of the row: the stage is the last one, the mode of the game goes when it is on, the waiting symbols are freed, the time to wait is set, the two displays are told, the text of the result comes and the level is the score; without the component the word on the stack (the frames of a second) is asked
#define ROW "007e62d0"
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
class CPlayerGui; template <class> class CCountedPointer; template<> class CCountedPointer<CPlayerGui> { public: void* Data; long* Count; };
static long* g_hero; static long g_mode;
static long g_pairs[4][2];
static void Thing(long* thing, long type, long component)
{
    memset(thing, 0, 0x200); long p[4][2] = { { type - 1, 0x11 }, { type, component }, { type + 1, 0x12 }, { 0, 0x13 } }; memcpy(g_pairs, p, sizeof p); thing[0x11] = (long)g_pairs; thing[0x12] = (long)(g_pairs + 3); thing[0x13] = (long)(g_pairs + 4); thing[8 + type / 32] = 1l << type % 32;
}
extern "C" void __cdecl free(void* p) { Did('f', (long)p); }
class CTCOracleMinigame;
class CMainGameComponent;
class CPlayerGui;
template <class> class CCountedPointer;
template <class> class CTBaseSingletonNoDefaultAlloc;
class CTCHeroOnlineScoreboard;
class CPlayer;
class CThingPlayerCreature;
class CPlayerManager;
class CCharString;
class CSubtitleRenderer;
namespace NPlayerGui { class CDrawQuestInfo; }
enum EMiniGameType { };
class CWorld;
enum EPlayerMode { };
class CTCBase;
class CTCBase { protected: CPlayerManager & GetPlayerManager();  friend int __cdecl ::main(); };
class CTCOracleMinigame : public CTCBase { public: void Quit(); public: void SetText(unsigned long a0);  friend int __cdecl ::main(); };
class CMainGameComponent { protected: static CMainGameComponent * PMainGameComponent; protected: static long ConstantFPS;  friend int __cdecl ::main(); };
template<> class CTBaseSingletonNoDefaultAlloc<CPlayerGui> { private: static CCountedPointer<CPlayerGui> PClass;  friend int __cdecl ::main(); };
class CTCHeroOnlineScoreboard { public: enum EOnlineScoreboardActivity { }; public: void UpdateScoreForActivity(CTCHeroOnlineScoreboard::EOnlineScoreboardActivity a0, float a1, bool a2);  friend int __cdecl ::main(); };
class CPlayer { public: CThingPlayerCreature * GetPControlledCreature() const; public: void RemoveMode(EPlayerMode a0); public: EPlayerMode GetCurrentMode() const;  friend int __cdecl ::main(); };
class CPlayerManager { public: CPlayer const & GetMainPlayer() const; public: CPlayer & GetMainPlayer();  friend int __cdecl ::main(); };
class CCharString { public: ~CCharString(); public: CCharString(char const * a0, long a1);  public: long v; friend int __cdecl ::main(); };
class CSubtitleRenderer { public: void SetButton2OverrideText(CCharString const & a0);  friend int __cdecl ::main(); };
namespace NPlayerGui { class CDrawQuestInfo { public: void DisplayMiniGameInfo(bool a0, EMiniGameType a1, long a2);  friend int __cdecl ::main(); }; }
class CWorld { public: static long __fastcall GetFrame();  friend int __cdecl ::main(); };
CMainGameComponent * CMainGameComponent::PMainGameComponent;
long CMainGameComponent::ConstantFPS;
CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass;
void CTCHeroOnlineScoreboard::UpdateScoreForActivity(CTCHeroOnlineScoreboard::EOnlineScoreboardActivity a0, float a1, bool a2) { Did('u', (long)this, a0, *(long*)&a1, a2); }
CThingPlayerCreature * CPlayer::GetPControlledCreature() const { Did('c', (long)this); return (CThingPlayerCreature*)g_hero; }
CPlayer const & CPlayerManager::GetMainPlayer() const { if ((long)this == 0x71) { Did('m', (long)this); return *(CPlayer*)0x72; } Did('M', (long)this); return *(CPlayer*)0x73; }
void CTCOracleMinigame::SetText(unsigned long a0) { Did('t', (long)this, a0); }
CCharString::~CCharString() { }
void CSubtitleRenderer::SetButton2OverrideText(CCharString const & a0) { Did('b', (long)this, *(const char*)a0.v); }
CCharString::CCharString(char const * a0, long a1) { v = (long)a0; if (a1 != -1) ++g_bad; }
void NPlayerGui::CDrawQuestInfo::DisplayMiniGameInfo(bool a0, EMiniGameType a1, long a2) { Did('d', (long)this, a0, a1, a2); }
long __fastcall CWorld::GetFrame() { return 1000; }
void CPlayer::RemoveMode(EPlayerMode a0) { Did('x', (long)this, a0); }
EPlayerMode CPlayer::GetCurrentMode() const { Did('q', (long)this); return (EPlayerMode)g_mode; }
CPlayer & CPlayerManager::GetMainPlayer() { if ((long)this == 0x71) { Did('m', (long)this); return *(CPlayer*)0x72; } Did('M', (long)this); return *(CPlayer*)0x73; }
CPlayerManager & CTCBase::GetPlayerManager() { Did('p', (long)this); return *(CPlayerManager*)0x70; }
int main()
{
    g_read = g_did = 0;
    static long gui[0xc0], hero[0x80], game[0x3c], def[0x18], main_game[16]; long head[3], node[2][3]; int k; g_hero = hero; *(void**)&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = gui; gui[0x72] = 0x1c80; CMainGameComponent::PMainGameComponent = (CMainGameComponent*)main_game; main_game[7] = 0x71; CMainGameComponent::ConstantFPS = 25;
    F(def, 0x28) = 1.5f; F(def, 0x24) = F(def, 0x2c) = 9; def[0x11] = 0x44; def[0x12] = 0x48; def[0x13] = 0x4c; def[0x10] = 0x40;
    for (k = 0; k < 4; ++k) {
        memset(game, 0x55, sizeof game); game[4] = 6 + k; ((char*)game)[0xa8] = k & 1; game[0x38] = (long)head; game[0x3a] = (long)def; head[0] = (long)(k & 2 ? node[0] : head); head[1] = (long)(k & 2 ? node[1] : head); node[0][0] = (long)node[1]; node[1][0] = (long)head; g_mode = k & 2 ? 0x29 : 0x28 + 2 * (k & 1); Thing(hero, 0x10d, 0x99); gui[0x3e] = 0x55555555;
        FILL; ((CTCOracleMinigame*)game)->Quit(); WAS 'p', (long)game); WAS 'M', 0x70); WAS 'q', 0x73); if (k & 2) { WAS 'x', 0x73, 0x29); WAS 'f', (long)node[0]); WAS 'f', (long)node[1]); } WAS 'd', 0x1c80, 0, 7, 0); WAS 'b', (long)gui + 0x18, 0); WAS 't', (long)game, k & 1 ? 0x48 : 0x44); WAS 'm', 0x71); WAS 'c', 0x72); float score = (float)(6 + k); WAS 'u', 0x99, 0x15, *(long*)&score, 0); END;
        CHECK(game[5] == 5 && game[7] == 1037 && game[6] == 0x55555555 && game[8] == 0x55555555 && head[0] == (long)head && head[1] == (long)head && gui[0x3e] == 0x55555500);
    }
    g_pairs[1][0] = 0x10e; g_pairs[2][0] = 0x10f; FILL; ((CTCOracleMinigame*)game)->Quit(); g_read = g_did - 1; CHECK(g_calls[g_read].A[0] == 0x13); ++g_read; END; hero[0x12] = (long)(g_pairs + 1); FILL; ((CTCOracleMinigame*)game)->Quit(); g_read = g_did - 1; CHECK(g_calls[g_read].A[0] == 0x99); ++g_read; END; hero[16] = ~hero[16]; FILL; ((CTCOracleMinigame*)game)->Quit(); g_read = g_did - 1; CHECK(g_calls[g_read].A[0] == 25); ++g_read; END;
    if (g_bad) { printf("007e62d0 FAIL\n"); return 1; }
    printf("007e62d0_TEST PASS\n");
    return 0;
}
