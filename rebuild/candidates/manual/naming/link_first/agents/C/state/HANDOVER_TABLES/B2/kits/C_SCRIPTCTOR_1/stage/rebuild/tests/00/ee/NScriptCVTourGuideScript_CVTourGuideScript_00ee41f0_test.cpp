// Behaviour test for 0x00EE41F0 CV_TourGuideScript::CV_TourGuideScript: runs the row's own constructor from the row's object: calls, every byte written or left alone, each function of the class table, and the destructor behind it.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"

#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CV_TourGuideScript.h"
inline CScriptThing::CScriptThing() { }
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
// The log: the calls made outside the row's object, in their order
static char g_log[4000];
static void Log(const char* format, ...) { char s[200]; va_list v; va_start(v, format); _vsnprintf(s, 199, format, v); s[199] = 0; va_end(v); if (std::strlen(g_log) > 3700) Unexpected(__LINE__); if (*g_log) std::strcat(g_log, ", "); std::strcat(g_log, s); }
static bool Same(const char* what, const char* expected) { bool r = !std::strcmp(g_log, expected); if (!r) { ++g_failed; std::printf("LOG %s|%s\n", what, g_log); } *g_log = 0; return r; }
static const char g_empty[] = "";
CCharString::CCharString() { Log("string"); *(const void**)this = g_empty; }
CCharString::~CCharString() { Log("~string"); }
static unsigned long g_memory[0x100], g_parent[0x40], g_data[2], g_impl[2], g_info[4]; static void* g_thing[3];
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots }; static int g_timer = 0;
static long __fastcall RegisterTimer(void* self, int) { CHECK(self == g_game); ++g_timer; Log("RegisterTimer"); return 1000 + g_timer; }
static void __fastcall DeregisterTimer(void* self, int, int timer) { CHECK(self == g_game); Log("DeregisterTimer %d", timer); }
static long __fastcall GetWorldFrame(void* self, int) { CHECK(self == g_game); Log("GetWorldFrame"); return 777; }
void operator delete(void* p) { if (p == g_memory) Log("delete"); else std::free(p); }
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

CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CScriptBase::CScriptBase() { Log("CScriptBase()"); }
CScriptBase::~CScriptBase() { Log("~CScriptBase"); }
void CScriptBase::RegisterMain() { Log("CScriptBase::RegisterMain"); }
void CScriptBase::Main() { Log("CScriptBase::Main"); }
void CScriptBase::Init() { Log("CScriptBase::Init"); }
void CScriptBase::OnPersist(CPersistContext&) { Log("CScriptBase::OnPersist"); }
void NScript::CV_TourGuideScript::OnPersist(CPersistContext&) { Log("CV_TourGuideScript::OnPersist"); }
void NScript::CV_TourGuideScript::Init() { Log("CV_TourGuideScript::Init"); }
void NScript::CV_TourGuideScript::Main() { Log("CV_TourGuideScript::Main"); }
void NScript::CV_TourGuideScript::RegisterMain() { Log("CV_TourGuideScript::RegisterMain"); }
// One word of the object: cc = left alone, else what stands there (game, data, parent, the two words of the script object, "" = a string, new = memory)
static void Word(unsigned long v)
{
    const unsigned char* b = (const unsigned char*)&v; char s[40]; int left = 0; for (int i = 0; i < 4; ++i) left += b[i] == 0xcc;
    if (v == (unsigned long)g_empty) std::strcpy(s, "\"\""); else if (v == (unsigned long)g_game) std::strcpy(s, "game"); else if (v == (unsigned long)g_data) std::strcpy(s, "data"); else if (v == (unsigned long)g_parent) std::strcpy(s, "parent");
    else if (v == (unsigned long)g_impl) std::strcpy(s, "impl"); else if (v == (unsigned long)g_info) std::strcpy(s, "info");
    else if (left == 4) std::strcpy(s, "cc"); else if (left) std::sprintf(s, "%02x.%02x.%02x.%02x", b[0], b[1], b[2], b[3]); else if (v < 0x10000) std::sprintf(s, "%d", (int)v); else std::strcpy(s, "ptr");
    Log("%s", s);
}
static void* Call(int slot) { return (*(void* (__fastcall***)(void*, int))g_memory)[slot](g_memory, 0); }
static void* Call(int slot, int argument) { return (*(void* (__fastcall***)(void*, int, int))g_memory)[slot](g_memory, 0, argument); }
static void Reset() { std::memset(g_memory, 0xcc, sizeof(g_memory)); g_timer = 0; g_info[0] = 5; }
static const char* const g_expected[] = {
    "CScriptBase(), string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string, string",
    "cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, cc, game, data, \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", cc, cc, \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", \"\", cc, ptr, 0, 0, cc",
    "CV_TourGuideScript::RegisterMain, CV_TourGuideScript::Main, CV_TourGuideScript::Init, CV_TourGuideScript::OnPersist",
    "~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~CScriptBase",
    "~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~string, ~CScriptBase, delete",
};
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[87] = (void*)RegisterTimer; g_slots[88] = (void*)DeregisterTimer; g_slots[653] = (void*)GetWorldFrame;
    Reset(); void* made = new ((void*)g_memory) NScript::CV_TourGuideScript((CScriptDataBase*)g_data, *(CGameScriptInterfaceBase*)g_game);
    CHECK(made == g_memory); Same("calls", g_expected[0]);
    int size = sizeof(NScript::CV_TourGuideScript); CHECK(size % 4 == 0); for (int w = 1; w < size / 4; ++w) Word(g_memory[w]);
    Same("words", g_expected[1]); for (int k = size / 4; k < 0x100; ++k) CHECK(g_memory[k] == 0xcccccccc);       // nothing behind the object
    Call(1); Call(2); Call(3); Call(4, 0); Same("slots", g_expected[2]);
    CHECK(Call(0, 0) == g_memory); Same("destroy", g_expected[3]);
    Reset(); new ((void*)g_memory) NScript::CV_TourGuideScript((CScriptDataBase*)g_data, *(CGameScriptInterfaceBase*)g_game); *g_log = 0; CHECK(Call(0, 1) == g_memory); Same("delete", g_expected[4]);
    std::printf(g_failed ? "00ee41f0_TEST FAIL\n" : "00ee41f0_TEST PASS\n");
    return g_failed;
}
