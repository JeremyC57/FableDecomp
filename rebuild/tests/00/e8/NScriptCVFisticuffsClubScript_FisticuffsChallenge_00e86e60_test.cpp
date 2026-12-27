// Behaviour test for 0x00E86E60 CV_FisticuffsClubScript::FisticuffsChallenge: runs the row's own function. Every call of the game interface in its order, what is written into the script and the entity, the predicate through the class table in the
// row's object, and every way out: at each question whether the script ends the test says yes once; then nothing more may be called and everything made must be gone.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CPredicate_And.h"
#include "engine/fable_script_def_global.h"
// The script as far as its name goes; the row's object has the function
namespace NScript {
class CV_FisticuffsClubScript { public: void FisticuffsChallenge(); };
struct Access { static void Run(void* script) { ((CV_FisticuffsClubScript*)script)->FisticuffsChallenge(); } };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static char g_log[200][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 200) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
// Strings: a cell whose first word is the text, as in the string data of the game
static int g_strings = 0; struct SCell { const char* Text; long Rest[6]; };
static const void* Str(const char* text) { static SCell cells[64]; static char texts[64][60]; int n = 0; while (cells[n].Text && std::strcmp(cells[n].Text, text)) ++n; if (n == 63) Unexpected(__LINE__); if (!cells[n].Text) { std::strcpy(texts[n], text); cells[n].Text = texts[n]; } return &cells[n]; }
static const char* Text(const CCharString& s) { return (*(const SCell* const*)&s)->Text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::~CCharString() { --g_strings; }
CCharString FABLE_FASTCALL operator+(const CCharString& left, const CCharString& right) { char s[60]; std::strcpy(s, Text(left)); std::strcat(s, Text(right)); return CCharString(s); }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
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

CScriptThing::~CScriptThing() { }
// Script objects: class table, the object behind (its own table and its name), and the count of owners
static long g_owners[3]; static void* g_thingSlots[90]; static void* g_implSlots[90]; struct SImpl { void** Table; const char* Name; };
static SImpl* Impl(const char* name) { static SImpl all[16]; static char names[16][40]; int n = 0; while (all[n].Name && std::strcmp(all[n].Name, name)) ++n; if (n == 15) Unexpected(__LINE__); if (!all[n].Name) { all[n].Table = g_implSlots; all[n].Name = std::strcpy(names[n], name); } return &all[n]; }
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = Impl(name); thing[2] = g_owners; return thing; }
static const char* Name(const CScriptThing& thing) { const SImpl* i = ((const SImpl* const*)&thing)[1]; return i ? i->Name : "nobody"; }
static const char* At(const C3DVector& at) { return ((const SImpl*)&at)->Name; }                                      // GetPos gives the object itself
static const char* Who(void* self) { return ((SImpl*)self)->Name; }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
// Questions: what is in the list is answered yes
static const char* g_fact[8]; static int g_facts; static void Fact(const char* text) { g_fact[g_facts++] = text; }
static bool Is(const char* what, const char* who, const char* by) { char s[100]; std::strcpy(s, what); if (*who) { std::strcat(s, " "); std::strcat(s, who); } if (by) { std::strcat(s, " "); std::strcat(s, by); } bool r = false; for (int i = 0; i < g_facts; ++i) if (!std::strcmp(s, g_fact[i])) r = true; Log("%s = %d", s, r); return r; }
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
static unsigned long g_entity[0x20], g_parent[0x100], g_entityWas[0x20], g_parentWas[0x100]; static void* g_hero[3]; static long g_handle[3];
static int g_threads, g_asked, g_stopAt, g_stopFrame, g_frame, g_startAt, g_numbers, g_objects, g_scene; static float g_dist[3], g_health[2]; static const char* g_exitName;
static void* Hero() { return Make(g_hero, "hero"); }
// The script and the entity: bytes that the function has written, against the last look
static void Look()
{
    for (int i = 0; i < 0x400; ++i) if (((unsigned char*)g_parent)[i] != ((unsigned char*)g_parentWas)[i]) Log("script +%x = %d", i, ((unsigned char*)g_parent)[i]);
    for (int j = 0; j < 0x80; ++j) if (((unsigned char*)g_entity)[j] != ((unsigned char*)g_entityWas)[j]) Log("entity +%x = %d", j, ((unsigned char*)g_entity)[j]);
    std::memcpy(g_parentWas, g_parent, sizeof(g_parent)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Set(int at, int value) { ((unsigned char*)g_parent)[at] = ((unsigned char*)g_parentWas)[at] = (unsigned char)value; }
static void EachFrame();
static void NextFrame() { Look(); Log("frame %d", ++g_frame); if (g_frame > 40) Unexpected(__LINE__); EachFrame(); }
static bool Ends(void* self) { CHECK(self == g_parent); Look(); ++g_asked; return g_asked == g_stopAt || (g_stopFrame && g_frame >= g_stopFrame); }
bool CScriptBase::IsActiveThreadTerminating() { return Ends((void*)this); }
// The predicate: asked, copied and destroyed through its class table
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
NScript::CIsThingAlive::~CIsThingAlive() { }
bool NScript::CIsThingAlive::operator()() const { return Is("Alive", Name(Thing), 0); }
NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(Thing); }
namespace NScript {
template <class P1, class P2> CPredicate_And<P1, P2>::CPredicate_And(const P1& p1, const P2& p2) : Predicate1(p1), Predicate2(p2) { }
template <class P1, class P2> bool CPredicate_And<P1, P2>::operator()() const { bool a = Predicate1(), b = Predicate2(); return a && b; }
template <class P1, class P2> CPredicateBase* CPredicate_And<P1, P2>::Clone() const { return new CPredicate_And(*this); }
template class CPredicate_And<CIsThingAlive, CIsThingAlive>;
}
void CScriptBase::SetPredicate(const NScript::CPredicateBase& predicate)
{
    CHECK((void*)this == g_parent); long owners = g_owners[0]; Look(); Log("predicate"); predicate();
    NScript::CPredicateBase* copy = predicate.Clone(); CHECK(g_owners[0] > owners); delete copy; CHECK(g_owners[0] == owners);
}
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); NextFrame(); }
static void __fastcall GiveThingBestEnemyTarget(void* self, int, const CScriptThing& a0, const CScriptThing& a1) { CHECK(self == g_game); Log("GiveThingBestEnemyTarget %s %s", Name(a0), Name(a1)); }
static void __fastcall EntityUnsetThingAsAllyOfThing(void* self, int, const CScriptThing& a0, const CScriptThing& a1) { CHECK(self == g_game); Log("EntityUnsetThingAsAllyOfThing %s %s", Name(a0), Name(a1)); }
static float __fastcall GetHealth(void* self, int, const CScriptThing& a0) { CHECK(self == g_game); float r = g_health[std::strcmp(Name(a0), "one") != 0]; Log("GetHealth %s = %g", Name(a0), r); return r; }
static void __fastcall ClearThingBestEnemyTarget(void* self, int, const CScriptThing& a0) { CHECK(self == g_game); Log("ClearThingBestEnemyTarget %s", Name(a0)); }
static void __fastcall EntitySetThingAsAllyOfThing(void* self, int, const CScriptThing& a0, const CScriptThing& a1) { CHECK(self == g_game); Log("EntitySetThingAsAllyOfThing %s %s", Name(a0), Name(a1)); }
CDefPointer<const CScriptDef> pGlobalScriptDef;
static unsigned char g_def[0x1000];
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 3: g_health[0] = 4.0f; break;
    case 102: g_health[1] = 4.0f; break;
    case 202: Set(0x52, 1); break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // the first fighter falls below the limit
    "predicate",
    "Alive one = 0",
    "Alive two = 0",
    "frame 1",
    "GiveThingBestEnemyTarget one two",
    "GiveThingBestEnemyTarget two one",
    "EntityUnsetThingAsAllyOfThing one two",
    "EntityUnsetThingAsAllyOfThing two one",
    "frame 2",
    "GetHealth one = 9",
    "GetHealth two = 9",
    "frame 3",
    "GetHealth one = 4",
    "GetHealth two = 9",
    "script +4f = 1",
    "ClearThingBestEnemyTarget one",
    "ClearThingBestEnemyTarget two",
    "EntitySetThingAsAllyOfThing one two",
    "EntitySetThingAsAllyOfThing two one",
    0
};
static const char* const g_expected1[] = {   // the second falls below the limit
    "predicate",
    "Alive one = 0",
    "Alive two = 0",
    "frame 1",
    "GiveThingBestEnemyTarget one two",
    "GiveThingBestEnemyTarget two one",
    "EntityUnsetThingAsAllyOfThing one two",
    "EntityUnsetThingAsAllyOfThing two one",
    "frame 2",
    "GetHealth one = 9",
    "GetHealth two = 4",
    "script +4f = 1",
    "ClearThingBestEnemyTarget one",
    "ClearThingBestEnemyTarget two",
    "EntitySetThingAsAllyOfThing one two",
    "EntitySetThingAsAllyOfThing two one",
    0
};
static const char* const g_expected2[] = {   // the hero has paid
    "predicate",
    "Alive one = 0",
    "Alive two = 0",
    "frame 1",
    "GiveThingBestEnemyTarget one two",
    "GiveThingBestEnemyTarget two one",
    "EntityUnsetThingAsAllyOfThing one two",
    "EntityUnsetThingAsAllyOfThing two one",
    "frame 2",
    "GetHealth one = 5",
    "GetHealth two = 9",
    "script +4f = 1",
    "ClearThingBestEnemyTarget one",
    "ClearThingBestEnemyTarget two",
    "EntitySetThingAsAllyOfThing one two",
    "EntitySetThingAsAllyOfThing two one",
    0
};
static const char* const g_expected3[] = {   // the fight is over before
    "predicate",
    "Alive one = 0",
    "Alive two = 0",
    "frame 1",
    "GiveThingBestEnemyTarget one two",
    "GiveThingBestEnemyTarget two one",
    "EntityUnsetThingAsAllyOfThing one two",
    "EntityUnsetThingAsAllyOfThing two one",
    "ClearThingBestEnemyTarget one",
    "ClearThingBestEnemyTarget two",
    "EntitySetThingAsAllyOfThing one two",
    "EntitySetThingAsAllyOfThing two one",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_parent, 0, sizeof(g_parent)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_startAt = g_numbers = g_facts = 0; g_owners[0] = 5; g_handle[0] = 5; g_exitName = "exit"; g_scene = scene;
    g_parent[0x10] = (unsigned long)g_game; Make((void**)(g_parent + 0x19), "one"); Make((void**)(g_parent + 0x1c), "two");
    switch (scene) {
    case 0: g_health[0] = 9.0f; g_health[1] = 9.0f; break;
    case 1: g_health[0] = 9.0f; g_health[1] = 9.0f; break;
    case 2: g_health[0] = 5.0f; g_health[1] = 9.0f; break;
    case 3: Set(0x4f, 1); break;
    }
    std::memcpy(g_parentWas, g_parent, sizeof(g_parent)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_strings == 2 * g_threads && g_owners[0] == 5 + g_threads && g_handle[0] == 5 && g_objects == 0); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); NScript::Access::Run(g_parent); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; NScript::Access::Run(g_parent); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[7] = (void*)NewScriptFrame; g_slots[451] = (void*)GiveThingBestEnemyTarget; g_slots[600] = (void*)EntityUnsetThingAsAllyOfThing; g_slots[264] = (void*)GetHealth; g_slots[452] = (void*)ClearThingBestEnemyTarget; g_slots[599] = (void*)EntitySetThingAsAllyOfThing;
    *(void**)&pGlobalScriptDef = g_def; ((CScriptDef*)g_def)->FC_MinimumFighterHealth = 5.0f;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    Run(3, g_expected3);
    *(void**)&pGlobalScriptDef = 0;
    std::printf(g_failed ? "00e86e60_TEST FAIL\n" : "00e86e60_TEST PASS\n");
    return g_failed != 0;
}
