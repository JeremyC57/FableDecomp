#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00d34b30.cpp"
#else
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_BATTLE_MINION_MEMBERS
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#endif
#include "fable_string.h"
#include "engine/C3DVector.h"

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CScriptThing::~CScriptThing() {}

template<> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>& other)
{
    if (Info != other.Info) {
        if (Info) --Info->RefCount;
        Data = other.Data;
        Info = other.Info;
        if (Info) ++Info->RefCount;
    }
    return *this;
}

bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
bool CScriptThing::IsEqualTo(const CScriptThing &) const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
bool CScriptThing::IsSneaking() const { abort(); }
bool CScriptThing::IsSummonedCreature() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKicked() const { abort(); }
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
void CScriptThing::SetAsUsable(bool) { abort(); }
void CScriptThing::SetDataString(const CCharString&) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
void CScriptThing::UpdateThingAttachment() { abort(); }
void CScriptThing::DecrementScriptCounter() { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
CCharString CScriptThing::GetDefName() const { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
const CCharString& CScriptThing::GetName() const { abort(); }
CThing* CScriptThing::GetPThing() const { abort(); }
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
bool CScriptThing::IsAwareOfHero() const { abort(); }
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
bool CScriptThing::IsDead() const { abort(); }
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsAlive() const { abort(); }
CCharString CScriptThing::GetDataString() const { abort(); }
const C3DVector& CScriptThing::GetPos() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }

static unsigned int failures, checks, cases, overflowCalls, overflowCount;
static CScriptThing* overflowPosition;
static const CScriptThing* overflowValue;
static bool overflowAtEnd;
static void check(bool ok)
{
    ++checks;
    if (!ok) ++failures;
}

namespace std {
template<> void vector<CScriptThing>::_M_insert_overflow(CScriptThing* position, const CScriptThing& x,
    const __false_type&, size_type fillLength, bool atEnd)
{
    ++overflowCalls;
    overflowPosition = position;
    overflowValue = &x;
    overflowCount = fillLength;
    overflowAtEnd = atEnd;
}
}

static void __fastcall destroyNothing(void*) { abort(); }

class FixtureVector : public std::vector<CScriptThing> {
public:
    using std::vector<CScriptThing>::_M_start;
    using std::vector<CScriptThing>::_M_finish;
    using std::vector<CScriptThing>::_M_end_of_storage;
};

static void run(unsigned int length, unsigned int space, unsigned int position,
                unsigned int count, unsigned int sourceIndex, unsigned int shift)
{
    union AlignedStorage {
        unsigned long align;
        unsigned char bytes[16 * sizeof(CScriptThing)];
    } raw;
    memset(&raw, 0xa5, sizeof(raw));
    CScriptThing* begin = reinterpret_cast<CScriptThing*>(raw.bytes);
    CScriptThing markers[3];
    CCPPointerInfo info[] = { CCPPointerInfo(1, destroyNothing, 0), CCPPointerInfo(1, destroyNothing, 0),
                              CCPPointerInfo(1, destroyNothing, 0) };
    int id[16], assignment;
    unsigned int i;
    for (i = 0; i < length; ++i) {
        new (begin + i) CScriptThing();
        id[i] = (i + shift) % 3;
        if (id[i]) {
            begin[i].PImp.Data = &markers[id[i]];
            begin[i].PImp.Info = &info[id[i]];
            ++info[id[i]].RefCount;
        }
    }
    CScriptThing& external = markers[2];
    external.PImp.Data = &markers[2];
    external.PImp.Info = &info[2];
    ++info[2].RefCount;
    const CScriptThing* source = sourceIndex < length ? begin + sourceIndex : &external;
    assignment = sourceIndex < length ? id[sourceIndex] : 2;
    const unsigned int size = count <= space ? length + count : length;
    unsigned int expectedRefs[] = {1, 1, 2};
    ++cases;
    overflowCalls = 0;
    FixtureVector value;
    value._M_start = begin;
    value._M_finish = begin + length;
    value._M_end_of_storage._M_data = begin + length + space;
    value._M_fill_insert(begin + position, count, *source);
    check(overflowCalls == (count > space ? 1U : 0U));
    if (overflowCalls) {
        check(overflowPosition == begin + position && overflowValue == source);
        check(overflowCount == count && !overflowAtEnd);
    }
    check(value._M_start == begin && value._M_finish == begin + size);
    check(value._M_end_of_storage._M_data == begin + length + space);
    for (i = 0; i < size; ++i) {
        int key;
        if (count > space || i < position) key = id[i];
        else if (i < position + count) key = assignment;
        else key = id[i-count];
        check(begin[i].PImp.Info == (key ? &info[key] : 0));
        check(begin[i].PImp.Data == (key ? &markers[key] : 0));
        if (key) ++expectedRefs[key];
    }
    for (i = 0; i < 3; ++i) check(info[i].RefCount == expectedRefs[i]);
    for (i = size * sizeof(CScriptThing); i < sizeof(raw.bytes); ++i) check(raw.bytes[i] == 0xa5);
    value._M_finish = value._M_start = value._M_end_of_storage._M_data = 0;
    for (i = 0; i < size; ++i) begin[i].~CScriptThing();
    check(info[1].RefCount == 1 && info[2].RefCount == 2);
    external.PImp.Data = 0;
    external.PImp.Info = 0;
}

int main()
{
    for (unsigned int length=0; length<=6; ++length)
        for (unsigned int space=0; space<=5; ++space)
            for (unsigned int pos=0; pos<=length; ++pos)
                for (unsigned int count=0; count<=6; ++count)
                    for (unsigned int source=0; source<=length; ++source)
                        for (unsigned int shift=0; shift<3; ++shift)
                            run(length,space,pos,count,source,shift);
    if (failures) { printf("%u failures in %u checks\n",failures,checks); return 1; }
    printf("00d34b30_TEST PASS\n%u cases, %u checks\n",cases,checks);
    return 0;
}
