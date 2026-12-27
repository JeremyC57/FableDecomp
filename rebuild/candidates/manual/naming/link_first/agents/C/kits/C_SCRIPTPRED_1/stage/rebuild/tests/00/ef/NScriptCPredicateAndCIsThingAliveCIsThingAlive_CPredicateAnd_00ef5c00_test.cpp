// Behaviour test for 0x00EF5C00, the copy constructor of CPredicate_And<CIsThingAlive, CIsThingAlive>: runs the row's own function. The copy has both script objects, one owner more for each, the class tables of the row's object
// (it is asked, copied and destroyed through them), and the original is unchanged.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
// The predicate with its copy constructor declared only, so that the test calls the one of the row's object
namespace NScript {
template <> class CPredicate_And<CIsThingAlive, CIsThingAlive> : public CPredicateBase {
public:
    CPredicate_And(const CPredicate_And&);
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CPredicate_And() { }
    CIsThingAlive Predicate1, Predicate2;
};
}
using namespace NScript;
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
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

static long g_owners[2][3]; static int g_asked[4], g_questions = 0;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
CScriptThing::~CScriptThing() { long** p = (long**)this; if (p[2]) --*p[2]; p[2] = 0; }
CIsThingAlive::~CIsThingAlive() { }
bool CIsThingAlive::operator()() const { int i = ((long* const*)&Thing)[2] == g_owners[0] ? 0 : 1; CHECK(((long* const*)&Thing)[2] == g_owners[i]); if (g_questions < 4) g_asked[g_questions] = i; ++g_questions; return i == 0; }
CPredicateBase* CIsThingAlive::Clone() const { std::exit(1); return 0; }
typedef CPredicate_And<CIsThingAlive, CIsThingAlive> TAnd;
bool TAnd::operator()() const { bool a = Predicate1(), b = Predicate2(); return a && b; }
CPredicateBase* TAnd::Clone() const { return new TAnd(*this); }
int main()
{
    static unsigned long original[9], before[9], copy[11]; static int impl[2]; typedef char Size[sizeof(TAnd) == 0x24 ? 1 : -1];
    for (int i = 0; i < 9; ++i) original[i] = 0x11110000 + i;                                    // the class tables of the original are not read
    for (int k = 0; k < 2; ++k) { g_owners[k][0] = 3; original[3 + 4 * k] = (unsigned long)&impl[k]; original[4 + 4 * k] = (unsigned long)g_owners[k]; }
    std::memcpy(before, original, sizeof(original)); std::memset(copy, 0xcc, sizeof(copy));
    TAnd* p = new (&copy[1]) TAnd(*(const TAnd*)original);
    CHECK((void*)p == &copy[1] && copy[0] == 0xcccccccc && copy[10] == 0xcccccccc && !std::memcmp(before, original, sizeof(original)));
    for (int n = 0; n < 2; ++n) CHECK(copy[1 + 3 + 4 * n] == (unsigned long)&impl[n] && copy[1 + 4 + 4 * n] == (unsigned long)g_owners[n] && copy[1 + 2 + 4 * n] == original[2 + 4 * n] && g_owners[n][0] == 4);
    CHECK(copy[2] == copy[6] && copy[1] != copy[2] && copy[1] != original[0] && copy[2] != original[1]);        // one table for both terms, another for the whole
    const CPredicateBase& base = *p; CHECK(!base() && g_questions == 2 && g_asked[0] == 0 && g_asked[1] == 1);
    const CPredicateBase& first = *(const CPredicateBase*)&copy[2]; CHECK(first() && g_questions == 3);
    CPredicateBase* second = base.Clone(); CHECK(g_owners[0][0] == 5 && g_owners[1][0] == 5 && !(*second)()); delete second; CHECK(g_owners[0][0] == 4 && g_owners[1][0] == 4);
    p->~TAnd(); CHECK(g_owners[0][0] == 3 && g_owners[1][0] == 3);
    std::printf(g_failed ? "00ef5c00_TEST FAIL\n" : "00ef5c00_TEST PASS\n");
    return g_failed != 0;
}
