// NScript::CIsThingAlive::~CIsThingAlive() -- this class's vtable (0x012C32F0), the CScriptThing member at +4 destroyed inline (its vtable 0x01238C8C, the counted block at +0xc released: destroy and delete at zero, both words cleared, CBaseClass::~CBaseClass @ 0x0099A2E0), then the functor base's vtable (0x012C2FF4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E241B0, length 84 bytes.
// Leaf: ??1CIsThingAlive@NScript@@UAE@XZ
// Identity (naming wave 26, c693 queue): Ego_r.pdb + FableWin.pdb ??1CIsThingAlive@NScript@@UAE@XZ (labels_naming_wave9 / labels_chunk571);
//   engine/CIsThingAlive.h (vtable 0x012C32F0: operator() 0x00CDF120, Clone 0x00CDF130, scalar deleting dtor 0x00CDF160 -> this body); the
//   final store is NScript::CPredicateBase's vtable 0x012C2FF4 (engine/CPredicateBase.h, inline destructor).
// Port (park50 P50PRED, 2026-12-03; GOTCHAS nf86 / nf88, the SFX 0x00884B60 form): the body is the header's inline destructor
//   (engine/CIsThingAlive.h, FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50, the GuardChatter 0x00DA71E0 block) over the engine CScriptThing
//   (inline empty ~CScriptThing, FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31) and CCountedPointer models, so this object emits it as the
//   same pick-any COMDAT every includer emits (0x00DA71E0, 0x00D6A360 and the other header-inline script rows). It was an out-of-line
//   definition over a row-local CScriptThing / CCountedPointer model: a NoDuplicates COMDAT that those pick-any copies clash with at link
//   (LNK2005).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"

namespace {
// Fidelity: scaffolding, not retail: a non-virtual (qualified) call of the header's inline destructor, so this object emits the
// destructor out of line as a pick-any COMDAT (retail's 0x00E241B0). Internal to this TU; never called.
void ReferenceIsThingAliveDestructor(NScript::CIsThingAlive& predicate)
{
    predicate.NScript::CIsThingAlive::~CIsThingAlive();
}
}

// ---- Behaviour test (R-WFM4-1): the row text above verbatim on the engine headers. The predicate is destroyed through its virtual
// destructor (the deleting slot calls this body) and by a direct call; the CScriptThing member's counted pointer is released inline
// (destroy + free at zero, both words cleared), then the CScriptThing / CBaseClass destructors run, in that order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
static char seq[64];
static int failures;
static void check(bool ok, int line) { if (!ok) { if (failures < 5) printf("failure line %d seq=%s\n", line, seq); ++failures; } }
#define CHECK(x) check((x), __LINE__)
static void mark(char c) { size_t n = strlen(seq); if (n + 1 < sizeof(seq)) { seq[n] = c; seq[n + 1] = 0; } }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() { mark('B'); }
CScriptThing::CScriptThing() {}
CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) {}
NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}   // retail expands it in its callers
bool NScript::CIsThingAlive::operator()() const { abort(); }
NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { abort(); }
static int object;
static void* destroyed;
static void FABLE_FASTCALL destroyThing(void* raw) { destroyed = raw; mark('D'); }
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
static void run(int references, bool viaDelete) {
    seq[0] = 0; destroyed = 0;
    CCPPointerInfo* info = new CCPPointerInfo(references, destroyThing, &object);
    CScriptThing handle;
    handle.PImp.Data = (CScriptThing*)&object; handle.PImp.Info = info;
    info->RefCount = references;                                        // the handle above shares the predicate's count
    {
        NScript::CIsThingAlive* predicate = new NScript::CIsThingAlive(handle);
        CHECK(info->RefCount == (unsigned long)references + 1);
        if (viaDelete) {
            NScript::CPredicateBase* base = predicate;
            delete base;                                                // scalar deleting slot -> ~CIsThingAlive
        } else {
            predicate->NScript::CIsThingAlive::~CIsThingAlive();       // this body, then the storage by hand
            operator delete(predicate);
        }
    }
    // The member's release: count back to `references`, the thing not destroyed while the handle still holds it.
    CHECK(info->RefCount == (unsigned long)references && destroyed == 0 && !strcmp(seq, "B"));
    seq[0] = 0;
    handle.PImp.Data = 0; handle.PImp.Info = 0;
    // Last reference: a predicate holding the only count destroys the thing and frees the block, then clears the pointer.
    CScriptThing alone;
    CCPPointerInfo* only = new CCPPointerInfo(0, destroyThing, &object);
    alone.PImp.Data = (CScriptThing*)&object; alone.PImp.Info = only;
    NScript::CIsThingAlive* last = new NScript::CIsThingAlive(alone);  // count 1, held by the predicate only
    alone.PImp.Data = 0; alone.PImp.Info = 0;
    CHECK(only->RefCount == 1);
    if (viaDelete) { NScript::CPredicateBase* base = last; delete base; }
    else { last->NScript::CIsThingAlive::~CIsThingAlive(); operator delete(last); }
    CHECK(destroyed == &object && !strcmp(seq, "DB"));
    delete info;
}
int main() {
    for (int references = 1; references <= 3; ++references) { run(references, true); run(references, false); }
    if (failures) { printf("00e241b0_TEST FAIL (%d)\n", failures); return 1; }
    printf("00e241b0_TEST PASS\n");
    return 0;
}
