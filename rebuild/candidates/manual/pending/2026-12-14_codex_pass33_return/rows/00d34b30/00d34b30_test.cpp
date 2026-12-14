#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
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
struct ScriptVectorProbe;
#define private private: friend struct ::ScriptVectorProbe; private
#include "engine/CScriptThing.h"
#undef private
#include "stlport/fable_containers.h"

#include "fable_string.h"
#include "engine/C3DVector.h"

inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsEqualTo(const CScriptThing &) const { abort(); }
#endif
inline bool CScriptThing::IsOpenDoor() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsSneaking() const { abort(); }
#endif
inline bool CScriptThing::IsSummonedCreature() const { abort(); }
inline bool CScriptThing::IsUnconscious() const { abort(); }
inline bool CScriptThing::IsUsable() const { abort(); }
inline bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
inline bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
#endif
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKicked() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
inline bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
inline bool CScriptThing::MsgOpenedChest() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
#endif
inline bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedFlourish() const { abort(); }
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
inline bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
inline bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
inline bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
#endif
inline CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
inline void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetAsUsable(bool) { abort(); }
#endif
inline void CScriptThing::SetDataString(const CCharString&) { abort(); }
inline void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
inline void CScriptThing::UpdateThingAttachment() { abort(); }
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
inline CCharString CScriptThing::GetDefName() const { abort(); }
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
inline const CCharString& CScriptThing::GetName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CThing* CScriptThing::GetPThing() const { abort(); }
#endif
inline FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
inline long CScriptThing::GetScriptCounter() { abort(); }
inline void CScriptThing::IncrementScriptCounter() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsAwareOfHero() const { abort(); }
#endif
inline bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsDead() const { abort(); }
#endif
inline bool CScriptThing::IsNull() const { abort(); }
inline bool CScriptThing::IsAlive() const { abort(); }
inline CCharString CScriptThing::GetDataString() const { abort(); }
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
namespace std {
template<> inline CScriptThing* FABLE_FASTCALL uninitialized_fill_n(
    CScriptThing* position, unsigned int count, const CScriptThing& value)
{
    for (; 0 < count; --count, ++position) new (position) CScriptThing(value);
    return position;
}
}
#endif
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
template<> inline void vector<CScriptThing>::_M_insert_overflow(CScriptThing* position, const CScriptThing& x,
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
    void requireOverflow() {
        void (std::vector<CScriptThing>::*method)(CScriptThing*,const CScriptThing&,const std::__false_type&,size_type,bool) = &FixtureVector::_M_insert_overflow;
        check(method != 0);
    }
    using std::vector<CScriptThing>::_M_start;
    using std::vector<CScriptThing>::_M_finish;
    using std::vector<CScriptThing>::_M_end_of_storage;
};

struct ScriptVectorProbe {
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
    value.requireOverflow();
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

};

int main()
{
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
    CScriptThing empty;
    CScriptThing* none = 0;
    check(std::uninitialized_fill_n(none, 0U, empty) == none);
#endif
    for (unsigned int length=0; length<=6; ++length)
        for (unsigned int space=0; space<=5; ++space)
            for (unsigned int pos=0; pos<=length; ++pos)
                for (unsigned int count=0; count<=6; ++count)
                    for (unsigned int source=0; source<=length; ++source)
                        for (unsigned int shift=0; shift<3; ++shift)
                            ScriptVectorProbe::run(length,space,pos,count,source,shift);
    if (failures) { printf("%u failures in %u checks\n",failures,checks); return 1; }
    printf("00d34b30_TEST PASS\n%u cases, %u checks\n",cases,checks);
    return 0;
}
