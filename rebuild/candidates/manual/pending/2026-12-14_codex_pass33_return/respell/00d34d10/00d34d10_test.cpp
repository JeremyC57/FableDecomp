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

struct ScriptVectorProbe {
    static void FABLE_FASTCALL unexpected(void*) { abort(); }

    static void run(unsigned n, unsigned first, bool live)
    {
        union Storage { double align; unsigned char bytes[34 * sizeof(CScriptThing)]; } raw;
        memset(raw.bytes, 0xa5, sizeof raw.bytes);
        CScriptThing* p = reinterpret_cast<CScriptThing*>(raw.bytes) + first;
        CScriptThing marker;
        CCPPointerInfo info(1, unexpected, 0);
        CScriptThing src;
        CScriptThing copy(marker);
        if (copy.PImp.Data || copy.PImp.Info) abort();
        if (live) {
            src.PImp.Info = &info;
            src.PImp.Data = &marker;
            ++info.RefCount;
        }
        if (std::uninitialized_fill_n(p, n, src) != p+n) abort();
        if (info.RefCount != (live ? 2+n : 1)) abort();
        for (unsigned j=0; j<sizeof raw.bytes; ++j)
            if ((j < first*sizeof(*p) || j >= (first+n)*sizeof(*p)) && raw.bytes[j]!=0xa5) abort();
        for (unsigned i=0; i<n; ++i) {
            if (p[i].PImp.Data!=src.PImp.Data || p[i].PImp.Info!=src.PImp.Info) abort();
            p[i].~CScriptThing();
        }
        if (info.RefCount != (live ? 2U : 1U)) abort();
    }
};

int main()
{
    for (unsigned n=0; n<=32; ++n)
        for (unsigned first=0; first<=2; ++first)
            for (unsigned live=0; live<2; ++live)
                ScriptVectorProbe::run(n, first, live!=0);
    puts("00d34d10_TEST PASS 198 cases");
    return 0;
}
