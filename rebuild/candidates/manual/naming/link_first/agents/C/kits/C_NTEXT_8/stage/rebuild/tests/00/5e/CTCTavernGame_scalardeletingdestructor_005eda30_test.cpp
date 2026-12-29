// Behaviour test of 0x005EDA30, run on the object of the row: the destructor, then the memory only when the flag asks for it
#define ROW "005eda30"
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
class CTCTavernGame;
class CBaseIntelligentPointer;
class CEnginePrimitivePrepareInfo;
class CWideString;
class CInputEvent;
class CProcessedInput;
class CInputProcessTavernGame;
class CTCBase;
namespace NTCMessages { class CMessageBase; }
enum ETCInterfaceType { };
class CCharString;
class CTCParamsBase;
class CPersistContext;
class CEnginePrimitiveHandle;
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CThing;
class CTCTavernGame { public: virtual ~CTCTavernGame(); public: virtual void DrawBetAndMoney(CEnginePrimitivePrepareInfo const & a0, float a1, float a2, float a3, float a4, float a5, float a6); public: virtual CWideString GetTotalWinnings(); public: virtual CWideString GetPlayersMoney(); public: virtual CWideString GetBet(); public: virtual CWideString GetAdditionalInfo(); public: virtual CWideString GetWinPhrase(); public: virtual void Farewell(); public: virtual bool UpdateValues(); public: virtual void ReactionAndPayout(); public: virtual void Betting(); public: virtual void Instructions(); public: virtual void Options(); public: virtual void Greeting(); public: virtual void QuitMidGame(); public: virtual void EndRound(); public: virtual void NewRound(); public: virtual void NewGame(); public: virtual void LeaveGame(); public: virtual void EnterGame(); public: virtual void ProcessInput(CInputEvent const & a0, CProcessedInput & a1, CInputProcessTavernGame * a2); public: virtual ETCInterfaceType GetInterfaceType() const; public: virtual void DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0); public: virtual void FrameUpdate(); public: virtual bool HasFrameUpdate() const; public: virtual void OnInitialActivate(); public: virtual void OnSerialise(CPersistContext & a0, bool a1);  public: CTCTavernGame() { } friend int __cdecl ::main(); };
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseIntelligentPointer();  friend int __cdecl ::main(); };
class CWideString { public: long v; };
class CTCBase { public: virtual void HandleMessage(NTCMessages::CMessageBase const & a0); public: virtual void GlobalUpdate(bool a0); public: virtual bool IsCopyable() const; public: virtual bool IsDriver() const; public: virtual bool IsComponentSerialisable() const; public: virtual bool IsSerialisableForHeroState() const; public: virtual bool IsSerialiseCreatable() const; public: virtual bool IsFreeForDeletion() const; public: virtual bool Validate(CCharString & a0) const; public: virtual void OnSetInLimbo(bool a0); public: virtual void OnLevelUnload(); public: virtual void OnKill(); public: virtual void OnDie(); public: virtual void Copy(CTCBase const & a0); public: virtual void BulletTimeFrameUpdate(); public: virtual void RenderUpdate(float a0); public: virtual void InitialActivate(); public: virtual void OnCreate(); public: virtual void ConstructFromParams(CTCParamsBase const & a0); public: virtual void OnRemove(); public: CTCBase(CThing & a0);  friend int __cdecl ::main(); };
namespace std { template<> class vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> > { public: void resize(unsigned int a0);  friend int __cdecl ::main(); }; }
CTCTavernGame::~CTCTavernGame() { Did('t', (long)this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() { }
void __cdecl operator delete(void * a0) { Did('d', (long)a0); }
void CTCTavernGame::DrawBetAndMoney(CEnginePrimitivePrepareInfo const & a0, float a1, float a2, float a3, float a4, float a5, float a6) { }
CWideString CTCTavernGame::GetTotalWinnings() { return *(CWideString*)0; }
CWideString CTCTavernGame::GetPlayersMoney() { return *(CWideString*)0; }
CWideString CTCTavernGame::GetBet() { return *(CWideString*)0; }
CWideString CTCTavernGame::GetAdditionalInfo() { return *(CWideString*)0; }
CWideString CTCTavernGame::GetWinPhrase() { return *(CWideString*)0; }
void CTCTavernGame::Farewell() { }
bool CTCTavernGame::UpdateValues() { return (bool)0; }
void CTCTavernGame::ReactionAndPayout() { }
void CTCTavernGame::Betting() { }
void CTCTavernGame::Instructions() { }
void CTCTavernGame::Options() { }
void CTCTavernGame::Greeting() { }
void CTCTavernGame::QuitMidGame() { }
void CTCTavernGame::EndRound() { }
void CTCTavernGame::NewRound() { }
void CTCTavernGame::NewGame() { }
void CTCTavernGame::LeaveGame() { }
void CTCTavernGame::EnterGame() { }
void CTCTavernGame::ProcessInput(CInputEvent const & a0, CProcessedInput & a1, CInputProcessTavernGame * a2) { }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const & a0) { }
void CTCBase::GlobalUpdate(bool a0) { }
bool CTCBase::IsCopyable() const { return (bool)0; }
bool CTCBase::IsDriver() const { return (bool)0; }
bool CTCBase::IsComponentSerialisable() const { return (bool)0; }
ETCInterfaceType CTCTavernGame::GetInterfaceType() const { return (ETCInterfaceType)0; }
bool CTCBase::IsSerialisableForHeroState() const { return (bool)0; }
bool CTCBase::IsSerialiseCreatable() const { return (bool)0; }
bool CTCBase::IsFreeForDeletion() const { return (bool)0; }
bool CTCBase::Validate(CCharString & a0) const { return (bool)0; }
void CTCBase::OnSetInLimbo(bool a0) { }
void CTCBase::OnLevelUnload() { }
void CTCBase::OnKill() { }
void CTCBase::OnDie() { }
void CTCBase::Copy(CTCBase const & a0) { }
void CTCTavernGame::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const & a0) { }
void CTCBase::BulletTimeFrameUpdate() { }
void CTCTavernGame::FrameUpdate() { }
bool CTCTavernGame::HasFrameUpdate() const { return (bool)0; }
void CTCBase::RenderUpdate(float a0) { }
void CTCTavernGame::OnInitialActivate() { }
void CTCBase::InitialActivate() { }
void CTCBase::OnCreate() { }
void CTCBase::ConstructFromParams(CTCParamsBase const & a0) { }
void CTCBase::OnRemove() { }
void CTCTavernGame::OnSerialise(CPersistContext & a0, bool a1) { }
void std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >::resize(unsigned int a0) { }
CTCBase::CTCBase(CThing & a0) { }
int main()
{
    static long memory[0x400]; CTCTavernGame* p;
    for (int i = 0; i < 2; ++i) {
        memset(memory, 0, sizeof memory); p = new (memory) CTCTavernGame;
        if (i) delete p; else p->~CTCTavernGame();
        WAS 't', (long)memory); if (i) WAS 'd', (long)memory); END;
    }
    if (g_bad) { printf("005eda30 FAIL\n"); return 1; }
    printf("CLandscapeBackgroundPatch_005eda30_TEST PASS\n");
    return 0;
}
