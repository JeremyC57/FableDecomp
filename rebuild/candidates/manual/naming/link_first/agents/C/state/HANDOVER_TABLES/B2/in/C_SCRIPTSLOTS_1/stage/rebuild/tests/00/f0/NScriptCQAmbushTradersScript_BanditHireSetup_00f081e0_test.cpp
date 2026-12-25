// Behaviour test for 0x00F081E0 CQ_AmbushTradersScript::BanditHireSetup: runs the row's own function: a living bandit speaks first, the hire is counted, the watcher thread gets its own copy of the bandit.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
class CCharString { public: void* PStringData; CCharString(const char* text, long length = -1); ~CCharString(); };
static int g_strings = 0;
CCharString::CCharString(const char* text, long) : PStringData((void*)text) { ++g_strings; }
CCharString::~CCharString() { --g_strings; }
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
static void ClearSlots() { for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
const CCharString& CScriptThing::GetName() const { Unexpected(__LINE__); return *(const CCharString*)0; }
CCharString CScriptThing::GetDefName() const { Unexpected(__LINE__); return GetDefName(); }
CCharString CScriptThing::GetDataString() const { Unexpected(__LINE__); return GetDataString(); }
void CScriptThing::SetDataString(const CCharString& a0) STUB
C3DVector CScriptThing::GetFocalPos() const { Unexpected(__LINE__); return GetFocalPos(); }
const C3DVector& CScriptThing::GetPos() const { Unexpected(__LINE__); return *(const C3DVector*)0; }
C3DVector CScriptThing::GetHomePos() const { Unexpected(__LINE__); return GetHomePos(); }
CCharString CScriptThing::GetCurrentMapName() const { Unexpected(__LINE__); return GetCurrentMapName(); }
CCharString CScriptThing::GetHomeMapName() const { Unexpected(__LINE__); return GetHomeMapName(); }
float CScriptThing::GetAngleXY() const STUBR(0)
CThing* CScriptThing::GetPThing() const STUBR(0)
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { Unexpected(__LINE__); return GetPThingUniqueID(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { Unexpected(__LINE__); return GetCurrentStateGroupType(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { Unexpected(__LINE__); return GetCurrentScriptPriority(); }
bool CScriptThing::IsSneaking() const STUBR(0)
bool CScriptThing::IsAwareOfHero() const STUBR(0)
bool CScriptThing::MsgIsTriggeredBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKilledBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKilledMe() const { Unexpected(__LINE__); return MsgWhoKilledMe(); }
bool CScriptThing::MsgIsUsedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString& a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& a0, float& a1) const STUBR(0)
CScriptThing CScriptThing::MsgWhoHitMe() const { Unexpected(__LINE__); return MsgWhoHitMe(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { Unexpected(__LINE__); return MsgWhoTalkedToMe(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { Unexpected(__LINE__); return MsgWhoExpressedToMe(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const STUBR(0)
bool CScriptThing::MsgIsKnockedOutBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { Unexpected(__LINE__); return MsgWhoKnockedMeOut(); }
bool CScriptThing::MsgReceivedMoney(long& a0) const STUBR(0)
bool CScriptThing::MsgIsPresentedWithItem(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgReceivedInventoryItem() const STUBR(0)
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility a0) const STUBR(0)
bool CScriptThing::MsgPerformedAnySpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgOpenedChest() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithBareHands() const STUBR(0)
bool CScriptThing::MsgHitFriendWithBareHands() const STUBR(0)
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgTalkedToAnyone() const STUBR(0)
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >& a0) const STUBR(0)
bool CScriptThing::MsgPerformedFlourish() const STUBR(0)
bool CScriptThing::MsgPerformedSuccessfulFlourish() const STUBR(0)
bool CScriptThing::MsgOnMoralityChanged(long& a0) const STUBR(0)
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKicked() const STUBR(0)
bool CScriptThing::IsUnconscious() const STUBR(0)
bool CScriptThing::IsUsable() const STUBR(0)
bool CScriptThing::IsBeingCarriedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::IsOpenDoor() const STUBR(0)
bool CScriptThing::IsSummonedCreature() const STUBR(0)
void CScriptThing::SetAsUsable(bool a0) STUB
void CScriptThing::SetFriendsWithEverythingFlag(bool a0) STUB
bool CScriptThing::GetActivationTriggerStatus() const STUBR(0)
void CScriptThing::SetActivationTriggerStatus(bool a0) STUB
void CScriptThing::SetToKillOnLevelUnload(bool a0) STUB
void CScriptThing::UpdateThingAttachment() STUB
void CScriptThing::IncrementScriptCounter() STUB
void CScriptThing::DecrementScriptCounter() STUB
long CScriptThing::GetScriptCounter() STUBR(0)
bool CScriptThing::IsAlive() const STUBR(0)
bool CScriptThing::IsDead() const STUBR(0)
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

static int g_frame, g_stopAt, g_speakFrames, g_spoken, g_added, g_bars; static float g_health; static int g_hero, g_impl[2]; static void* g_this = 0; static long g_bandit[3];
class CScriptBase { public: bool IsActiveThreadTerminating(); void AddSpawnedFunction(CSpawnedFuncBase* func, const CCharString& name); };
bool CScriptBase::IsActiveThreadTerminating() { CHECK((void*)this == g_this); return g_frame >= g_stopAt; }
class CScriptGameResourceObjectScriptedThingBase;
namespace NScript { class CQ_AmbushTradersScript : public CScriptBase { public:
    void WatchForBanditSpeechMarkers(CScriptThing bandit); long AddBanditHealthBar(const CScriptThing& bandit);
    long BanditHireSetup(const CScriptThing& bandit, CScriptGameResourceObjectScriptedThingBase& banditObject); };
}
typedef NScript::CQ_AmbushTradersScript Script; typedef CSpawnedFunc1<Script, CScriptThing> Watcher;
void Script::WatchForBanditSpeechMarkers(CScriptThing) STUB
long Script::AddBanditHealthBar(const CScriptThing& bandit) { ++g_bars; CHECK((void*)this == g_this && (const void*)&bandit == g_bandit && g_added == g_bars); return 77; }
template <> void Watcher::SuspendableProcess() STUB
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CASuspendableProcess::CASuspendableProcess(bool, long, float) { }
CASuspendableProcess::~CASuspendableProcess() { }
CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool a, long b, float c) : CASuspendableProcess(a, b, c) { }
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() { }
CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name, unsigned long id) : CSuspendableProcessMicrothread(false, 0, 0.0f), Name(""), AssociatedRegionName("") { g_strings -= 2;   // the thread keeps its two names
    CHECK(!std::strcmp((const char*)name.PStringData, "WatchForBanditSpeechMarkers") && id == 0); }
void CASuspendableProcess::SuspendableProcess() STUB
void CSuspendableProcessMicrothread::Restart() STUB
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() STUBR(false)
void CSuspendableProcessMicrothread::RunSuspendableProcess() STUB
template <> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer() { }
void CSpawnedFuncBase::OnPredicateFail() STUB
void CSpawnedFuncBase::OnInterrupted() STUB
void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* func, const CCharString& name)
{
    ++g_added; long* w = (long*)func; CHECK((void*)this == g_this && !std::strcmp((const char*)name.PStringData, ""));
    CHECK(w[13] != 0 && (void*)w[14] == g_this && w[16] == g_bandit[1] && w[17] == g_bandit[2] && ((long*)g_bandit[2])[0] == 2);   // the thread has a copy of its own
}
static void __fastcall NewScriptFrame(void*, int) { ++g_frame; }
static void* __fastcall GetHero(void*, int) { return &g_hero; }
static float __fastcall GetHealth(void*, int, void** thing) { CHECK(thing[1] == g_impl); return g_health; }
static void* __fastcall GetScriptThing(void*, int, void** result) { result[0] = 0; result[1] = g_impl; result[2] = 0; return result; }
static void __fastcall Speak(void*, int, void* listener, const char* text, int method, int a, int b, int c) { ++g_spoken; CHECK(listener == &g_hero && !std::strcmp(text, "TEXT_QST_003_BANDIT_HIRE_CONFIRM") && method == 2 && !(a & 0xff) && (b & 0xff) == 1 && !(c & 0xff)); }
static bool __fastcall IsPerforming(void*, int) { return g_frame < g_speakFrames; }
int main()
{
    ClearSlots(); g_slots[7] = (void*)NewScriptFrame; g_slots[70] = (void*)GetHero; g_slots[264] = (void*)GetHealth;
    static void* object[30]; object[12] = (void*)GetScriptThing; object[13] = (void*)Speak; object[26] = (void*)IsPerforming; void* bandit[1] = { object };
    static long info[3], data[0x40]; static unsigned char script[0x50]; g_this = script; *(void**)(script + 0x40) = g_game; *(void**)(script + 0x44) = data; g_bandit[1] = (long)g_impl; g_bandit[2] = (long)info;
    struct Run { static long Go(void* self, void* object, float health, int speak, int stop) { g_health = health; g_speakFrames = speak; g_stopAt = stop; g_frame = 0;
        return ((Script*)self)->BanditHireSetup(*(const CScriptThing*)g_bandit, *(CScriptGameResourceObjectScriptedThingBase*)object); } };
    info[0] = 1; CHECK(Run::Go(script, bandit, 5.0f, 2, 1000) == 77 && g_spoken == 1 && g_frame == 2 && data[0x34] == 1 && g_added == 1 && g_bars == 1 && g_strings == 0 && info[0] == 2);
    info[0] = 1; CHECK(Run::Go(script, bandit, 0.0f, 2, 1000) == 77 && g_spoken == 1 && g_frame == 0 && data[0x34] == 2 && g_added == 2 && info[0] == 2);    // a dead one says nothing
    info[0] = 1; CHECK(Run::Go(script, bandit, 5.0f, 9, 3) == 0 && g_spoken == 2 && g_frame == 3 && data[0x34] == 2 && g_added == 2 && info[0] == 1);       // stopped while he speaks: not hired
    CHECK(Run::Go(script, bandit, 5.0f, 0, 0) == 0 && data[0x34] == 2 && g_added == 2 && g_strings == 0);
    std::printf(g_failed ? "00f081e0_TEST FAIL\n" : "00f081e0_TEST PASS\n");
    return g_failed;
}
