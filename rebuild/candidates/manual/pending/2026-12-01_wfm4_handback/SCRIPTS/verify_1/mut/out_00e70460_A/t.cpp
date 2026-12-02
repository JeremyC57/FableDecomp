// 00e70460 NScript::CV_DemonDoorsScript::CDF_BeEvil::Main
// Leaf: ?Main@CDF_BeEvil@CV_DemonDoorsScript@NScript@@EAEXXZ
// Flags:
#define FABLE_RETAIL_DEMON_DOORS_REGISTRATION_PASS29
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_WHITE_BALVERINE_GUARDS_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CISTHINGCONSCIOUS_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_GUARD_PASS27
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
// Header binding correction: NScript expands the conversion and calls GetString at 0x00415D70.
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR

// Inline-budget: shared pause constructor expands at both dialogue sites as in the adjacent DoDamage::Main.
#define FABLE_RETAIL_BE_EVIL_MORALITY_PASS29
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"
extern CDefPointer<const CScriptDef> pGlobalScriptDef;

#include "engine/CQ_SunnyvaleMasterData.h"

#include "engine/ECutsceneBehaviour.h"
#include "engine/C3DVector.h"

#include "engine/CV_DemonDoorsScript.h"

void NScript::CV_DemonDoorsScript::CDF_BeEvil::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    SetPredicate(CIsThingAlive(Me));

    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
            return;
        }
    }
    if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
            return;
        }
    Game.SetThingPersistent(Me, true);
    Game.EntitySetAsDamageable(Me, false);
    Game.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    Game.EntitySetAsKillable(Me, false, false);
    CScriptThing region_exit = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
    Game.SetRegionExitAsActive(region_exit, false);
    EvilEnough = false;
    for (; true; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), (float)pGlobalScriptDef->DemonDoor_BeEvil_TriggerDistance)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        float initial_morality = Game.GetHeroMorality();
        for (; true; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            bool at_max_morality = Game.GetHeroMoralityCategory() == MORALITY_SUPER_EVIL;
            if (at_max_morality || initial_morality - Game.GetHeroMorality() >= pGlobalScriptDef->DemonDoor_BeEvil_EvilnessNeeded) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                EvilEnough = true;
            }
            if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), (float)pGlobalScriptDef->DemonDoor_BeEvil_TriggerDistance))
                break;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                if (EvilEnough) {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (!at_max_morality) {
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_OPENING", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                            }
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                    } else {
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_ALREADY_EVIL_OPENING", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                            }
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                    }
                    ParentClass.FadeOutFaceAndOpenDoor(Me, "DD_BeEvil");
                    Game.SetRegionExitAsActive(region_exit, true);
                    return;
                } else {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) >= 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_INTRO", GROUP_SELECT_NONE, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                }
            }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }

}

// ---------------------------------------------------------------------------------------------------------------------------------
// Behaviour test for NScript::CV_DemonDoorsScript::CDF_BeEvil::Main (0x00E70460). The row text above is pasted verbatim (its own
// defines and engine headers). Everything below drives that body on the real engine classes: the externals it calls are defined
// here as instrumented stubs that follow the retail forwarding the headers document (a CScriptThing / scripted-thing handle
// forwards each slot to its PImp implementation; IsValid reads PImp; the pause object is the header's inline class), and the game
// interface is a table of the CGameScriptInterfaceBase slots the body uses. An independent reference of the script (ref_main)
// gives the expected call trace for every scenario and every stop point of IsActiveThreadTerminating.
// ---------------------------------------------------------------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

static long failures;
static void check(bool ok, int line) {
    if (!ok) {
        if (failures < 8) printf("check failed at line %d\n", line);
        ++failures;
    }
}
#define CHECK(c) check((c), __LINE__)

// --- trace -----------------------------------------------------------------------------------------------------------------------
struct Trace {
    char text[4096];
    int used;
    void add(char c) { if (used + 1 >= (int)sizeof(text)) abort(); text[used++] = c; text[used] = 0; }
    void add(const char* s) { while (*s) add(*s++); }
};
static Trace actual, expected;
static bool logging;
static void event(char c) { if (logging) actual.add(c); }

// --- scenario: one answer stream per kind of query, shared by the stubs and by the reference ---------------------------------------
enum Kind { K_NEAR, K_MORALITY, K_CATEGORY, K_FAR, K_TALK, K_HEALTH, K_BUSY, K_COUNT };
struct Scenario { unsigned seed; int claim_failures; bool stale_handle; long stop_at; };
static Scenario scene;
static unsigned mix(unsigned kind, unsigned n) {
    unsigned x = scene.seed * 2654435761u ^ (kind + 1) * 40503u ^ (n + 1) * 2246822519u;
    x ^= x >> 15; x *= 2246822519u; x ^= x >> 13; x *= 3266489917u; x ^= x >> 16;
    return x;
}
struct Streams {
    int n[K_COUNT];
    unsigned next(Kind k) { return mix(k, n[k]++); }
    bool near_hero() { return next(K_NEAR) % 2 == 0; }
    float morality() { return (float)(long)(next(K_MORALITY) % 6); }
    bool super_evil() { return next(K_CATEGORY) % 4 == 0; }
    bool far_away() { return next(K_FAR) % 4 == 0; }
    bool talked_to() { return next(K_TALK) % 2 == 0; }
    float health() { return (float)((long)(next(K_HEALTH) % 3) - 1); }
    bool busy() { return next(K_BUSY) % 2 == 0; }
};
static Streams answers, reference;

// --- engine classes: out-of-line members the row body needs ------------------------------------------------------------------------
static int live_strings;
static const char* chars(const CCharString& str) {
    CCharStringData* data; memcpy(&data, &str, sizeof(data)); return data ? data->Data.PeekData() : "";
}
CCharString::CCharString(const char* text, long length) : PStringData(0) {
    if (!text) return;
    if (length < 0) length = (long)strlen(text);
    PStringData = (CCharStringData*)malloc(sizeof(CCharStringData)); memset(PStringData, 0, sizeof(CCharStringData));
    char* copy = (char*)malloc(length + 1); memcpy(copy, text, length); copy[length] = 0;
    memcpy(PStringData, &copy, sizeof(copy)); memcpy((char*)PStringData + 4, &length, sizeof(length));
    long one = 1; memcpy((char*)PStringData + sizeof(CBasicString<char>), &one, sizeof(one)); ++live_strings;
}
static long change_references(CCharStringData* p, long delta) {
    char* field = (char*)p + sizeof(CBasicString<char>); long n; memcpy(&n, field, sizeof(n)); n += delta; memcpy(field, &n, sizeof(n)); return n;
}
CCharString::~CCharString() {
    if (PStringData && change_references(PStringData, -1) == 0) { free((void*)PStringData->Data.PeekData()); free(PStringData); --live_strings; }
}

CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }

// CBaseObject: every scripted resource handle the body declares is born and dies here. The first one born in a run is seh_me,
// later ones are the speech movies.
static void* handle_object;
static void* movie_object;
static int live_objects;
CBaseObject::CBaseObject() : IntelligentPointer(0) {
    if (!logging) return;
    ++live_objects;
    if (!handle_object) { handle_object = this; event('b'); }
    else { CHECK(!movie_object); movie_object = this; event('m'); }
}
CBaseObject::~CBaseObject() {
    if (!logging) return;
    --live_objects;
    if (this == movie_object) { movie_object = 0; event('M'); }
    else if (this == handle_object) { event('B'); }
    else CHECK(false);
}
void CBaseObject::Validate() const { abort(); }
CScriptGameResourceObjectMovieBase::CScriptGameResourceObjectMovieBase() { }   // declared out of line by the row's opt-in
CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase() { }

// CScriptThing: a handle; each slot forwards to the PImp implementation (retail slot bodies, e.g. IsAlive / GetPos in the header).
CScriptThing::CScriptThing() { }
CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
void CScriptThing::SetImplementation(CCountedPointer<CScriptThing> imp) {
    PImp.ReleaseData(); PImp.Data = imp.Data; PImp.Info = imp.Info; if (PImp.Info) ++PImp.Info->RefCount;
}
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { return PImp.IsNull() ? 0 : PImp->GetPThingUniqueID(); }
bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString& name) const { return !PImp.IsNull() && PImp->MsgIsTalkedToBy(name); }
const CCharString& CScriptThing::GetName() const { abort(); }
CCharString CScriptThing::GetDefName() const { abort(); }
CCharString CScriptThing::GetDataString() const { abort(); }
void CScriptThing::SetDataString(const CCharString&) { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
const C3DVector& CScriptThing::GetPos() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CThing* CScriptThing::GetPThing() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
bool CScriptThing::IsSneaking() const { abort(); }
bool CScriptThing::IsAwareOfHero() const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgIsKicked() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
bool CScriptThing::IsSummonedCreature() const { abort(); }
void CScriptThing::SetAsUsable(bool) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
void CScriptThing::UpdateThingAttachment() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
void CScriptThing::DecrementScriptCounter() { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
bool CScriptThing::IsDead() const { abort(); }
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }

// The things behind the handles: Me (id 1), the hero (id 2), the region exit (id 3).
struct Thing : CScriptThing {
    long id;
    explicit Thing(long n) : id(n) { }
    virtual FableNScriptUInt64 GetPThingUniqueID() const { return id; }
    virtual bool IsAlive() const { return id == 1; }
    virtual bool MsgIsTalkedToBy(const CCharString& name) const {
        CHECK(id == 1 && !strcmp(chars(name), "SCRIPT_NAME_HERO")); event('t'); return answers.talked_to();
    }
};
static Thing me_thing(1), hero_thing(2), exit_thing(3);
static long released_things;
static void FABLE_FASTCALL release_thing(void* thing) {
    CHECK(thing == &me_thing || thing == &hero_thing || thing == &exit_thing); ++released_things;
}
static long id_of(const CScriptThing& thing) { return (long)thing.GetPThingUniqueID(); }
static CCPPointerInfo* attach(CScriptThing& handle, Thing& thing) {
    CCountedPointer<CScriptThing> imp; imp.Data = &thing; imp.Info = new CCPPointerInfo(1, release_thing, &thing);
    CCPPointerInfo* info = imp.Info;
    handle.SetImplementation(imp);
    return info;
}

// Scripted-thing handle: each slot forwards to the PImp implementation (header: `mov ecx,[ecx+8]; test ecx,ecx; je; jmp [..]`).
bool CScriptGameResourceObjectScriptedThingBase::IsValid() const {
    event('v'); return scene.stale_handle || !PImp.IsNull();
}
void CScriptGameResourceObjectScriptedThingBase::Release() { event('r'); PImp.ReleaseData(); }
static long released_actors;
static void FABLE_FASTCALL release_actor(void*) { ++released_actors; }
void CScriptGameResourceObjectScriptedThingBase::SetImplementation(CScriptGameResourceObjectScriptedThingBase* imp) {
    PImp.ReleaseData(); PImp.Data = imp; PImp.Info = imp ? new CCPPointerInfo(1, release_actor, imp) : 0;
}
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { return PImp.IsNull() ? CScriptThing() : PImp->GetScriptThing(); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& to, const char* text, ETextGroupSelectionMethod method, bool a, bool b, bool c) {
    CHECK(!PImp.IsNull()); if (!PImp.IsNull()) PImp->Speak(to, text, method, a, b, c);
}
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { return !PImp.IsNull() && PImp->IsPerformingScriptTask(); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing&, float, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing&) { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing&, unsigned long, ETextGroupSelectionMethod, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&, const CCharString&, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }

static bool paused;
static CScriptThing* hero;
static CCPPointerInfo* me_info;
static long me_refs;                    // handles to Me that the script holds between statements
// The scripted entity the game hands out in StartScriptingEntity.
struct Actor : CScriptGameResourceObjectScriptedThingBase {
    CScriptThing body;
    explicit Actor(const CScriptThing& thing) : body(thing) { }
    virtual CScriptThing GetScriptThing() const { return body; }
    virtual void Speak(const CScriptThing& to, const char* text, ETextGroupSelectionMethod method, bool interrupt, bool wait, bool type) {
        CHECK(&to == hero && paused && movie_object && method == GROUP_SELECT_NONE && !interrupt && wait && !type);
        CHECK((long)me_info->RefCount == me_refs + 1);   // + the stored predicate; the health argument is gone
        char code = 0;
        if (!strcmp(text, "TEXT_QST_088_BE_EVIL_INTRO")) code = 'I';
        if (!strcmp(text, "TEXT_QST_088_BE_EVIL_OPENING")) code = 'R';
        if (!strcmp(text, "TEXT_QST_088_BE_EVIL_ALREADY_EVIL_OPENING")) code = 'H';
        CHECK(code != 0); event(code ? code : '!');
    }
    virtual bool IsPerformingScriptTask() const { CHECK(paused); event('q'); return answers.busy(); }
};
static Actor* actor;

// Entity-script base and predicate.
static NScript::CPredicateBase* stored_predicate;
static NScript::CV_DemonDoorsScript* parent_script;
static long checks;
CEntityScriptBase::~CEntityScriptBase() { }
void CEntityScriptBase::Init() { abort(); }
void CEntityScriptBase::OnPersist(CPersistContext&) { abort(); }
void CEntityScriptBase::OnPredicateFail() { abort(); }
void CEntityScriptBase::OnInterrupted() { abort(); }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate) {
    CHECK(GetParentScript() == parent_script && !stored_predicate);
    CHECK((long)me_info->RefCount == me_refs + 1);        // the temporary CIsThingAlive holds Me
    CHECK(predicate());
    stored_predicate = predicate.Clone();
    event('S');
}
bool CEntityScriptBase::IsActiveThreadTerminating() const { event('?'); return ++checks == scene.stop_at; }
namespace NScript {
bool CIsThingAlive::operator()() const { return Thing.IsAlive(); }
CPredicateBase* CIsThingAlive::Clone() const { return new CIsThingAlive(Thing); }
CIsThingAlive::~CIsThingAlive() { }
CV_DemonDoorsScript::CDF_BeEvil::CDF_BeEvil(CV_DemonDoorsScript& parent, CScriptDataBase*, const CScriptThing& me)
    : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData(0), EvilEnough(true) { }
CScriptBase* CV_DemonDoorsScript::CDF_BeEvil::GetParentScript() const { return &ParentClass; }
void CV_DemonDoorsScript::FadeOutFaceAndOpenDoor(const CScriptThing& thing, const CCharString& name) {
    CHECK(this == parent_script && id_of(thing) == 1 && !strcmp(chars(name), "DD_BeEvil") && paused);
    event('D');
}
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float range) {
    CHECK(id_of(a) == 1 && &b == hero && range == 16.0f); event('<'); return answers.near_hero();
}
bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float range) {
    CHECK(id_of(a) == 1 && &b == hero && range == 16.0f); event('>'); return answers.far_away();
}
CDefPointer<const CScriptDef> pGlobalScriptDef;

// --- the game interface: the CGameScriptInterfaceBase slots the body uses ------------------------------------------------------------
static long claims;
struct GameFixture {
    void** dispatch;
    void frame() const { CHECK(!stored_predicate || (*stored_predicate)()); event('.'); }
    bool start(const CScriptThing& thing, CScriptGameResourceObjectScriptedThingBase& handle, EScriptAIPriority priority) {
        CHECK(id_of(thing) == 1 && (void*)&handle == handle_object && priority == SCRIPT_AI_PRIORITY_HIGHEST);
        if (claims++ < scene.claim_failures) { event('c'); return false; }
        handle.SetImplementation(actor); event('C'); return true;
    }
    CScriptThing& get_hero() { return *hero; }
    CScriptThing nearest(const CScriptThing& thing, const CCharString& def) const {
        CHECK(id_of(thing) == 1 && !strcmp(chars(def), "REGION_EXIT_POINT")); event('N');
        CScriptThing exit; attach(exit, exit_thing); return exit;
    }
    float morality() const { event('u'); return answers.morality(); }
    EMorality category() const { event('e'); return answers.super_evil() ? MORALITY_SUPER_EVIL : (EMorality)3; }
    float health(const CScriptThing& thing) const {
        CHECK(id_of(thing) == 1 && paused && (long)me_info->RefCount == me_refs + 2); event('g'); return answers.health();
    }
    void movie(const CCharString& name, CScriptGameResourceObjectMovieBase& object) {
        CHECK(!strcmp(chars(name), "") && (void*)&object == movie_object && !paused); event('s');
    }
    void pause(bool on) { CHECK(paused != on && movie_object); paused = on; event(on ? 'W' : 'w'); }
    void persistent(const CScriptThing& thing, bool on) const { CHECK(id_of(thing) == 1 && on); event('p'); }
    void damageable(const CScriptThing& thing, bool on) const { CHECK(id_of(thing) == 1 && !on); event('d'); }
    void killable(const CScriptThing& thing, bool a, bool b) const { CHECK(id_of(thing) == 1 && !a && !b); event('k'); }
    void combo(const CScriptThing& thing, bool on) const { CHECK(id_of(thing) == 1 && !on); event('j'); }
    void exit_active(const CScriptThing& thing, bool on) const { CHECK(id_of(thing) == 3); event(on ? '1' : '0'); }
};
template <class M> static void install(void** table, int slot, M method) {
    typedef char OnePointer[sizeof(method) == sizeof(void*) ? 1 : -1]; (void)sizeof(OnePointer);
    memcpy(table + slot, &method, sizeof(method));
}

// --- reference: the script's documented control flow, written independently of the row ----------------------------------------------
struct Ref {
    bool pause, movie, done;
    bool stop() {
        expected.add('?');
        if (++checks != scene.stop_at) return false;
        unwind(); return true;
    }
    void unwind() { if (pause) expected.add('w'); if (movie) expected.add('M'); expected.add('B'); done = true; }
    bool speech(char line) {                  // GetHealth, then Speak and wait while the actor is busy
        expected.add('g');
        if (reference.health() > 0.0f) {
            expected.add(line);
            while (expected.add('q'), reference.busy()) { expected.add('.'); if (stop()) return true; }
            if (stop()) return true;
        }
        return false;
    }
    void run() {
        pause = movie = done = false;
        expected.add("bS.");
        if (stop()) return;
        expected.add('v'); if (scene.stale_handle) expected.add('r');
        for (int i = 0; i < scene.claim_failures; ++i) { expected.add("c."); if (stop()) return; }
        expected.add('C');
        if (stop()) return;
        expected.add("pdjkN0");
        bool evil = false;
        for (;;) {
            if (stop()) return;
            while (expected.add('<'), !reference.near_hero()) { expected.add('.'); if (stop()) return; }
            if (stop()) return;
            expected.add('u'); float initial = reference.morality();
            for (;;) {
                if (stop()) return;
                expected.add('e'); bool at_max = reference.super_evil();
                bool evil_now = at_max;
                if (!at_max) { expected.add('u'); evil_now = initial - reference.morality() >= 2.0f; }
                if (evil_now) { if (stop()) return; evil = true; }
                expected.add('>'); if (reference.far_away()) break;
                expected.add('t');
                if (reference.talked_to()) {
                    if (stop()) return;
                    if (evil) {
                        if (stop()) return;
                        expected.add("msW"); movie = pause = true;
                        if (stop()) return;
                        if (speech(at_max ? 'H' : 'R')) return;
                        expected.add("D1"); unwind(); return;
                    }
                    if (stop()) return;
                    expected.add("msW"); movie = pause = true;
                    if (speech('I')) return;
                    expected.add("wM"); movie = pause = false;
                }
                expected.add('.');
            }
            if (stop()) return;
            if (stop()) return;
            expected.add('.');
        }
    }
};

int main() {
    static void* table[917];
    GameFixture game = { table };
    install(table, 7, &GameFixture::frame);        install(table, 8, &GameFixture::start);
    install(table, 70, &GameFixture::get_hero);    install(table, 81, &GameFixture::nearest);
    install(table, 157, &GameFixture::morality);   install(table, 158, &GameFixture::category);
    install(table, 264, &GameFixture::health);     install(table, 370, &GameFixture::movie);
    install(table, 379, &GameFixture::pause);      install(table, 477, &GameFixture::persistent);
    install(table, 516, &GameFixture::damageable); install(table, 517, &GameFixture::killable);
    install(table, 526, &GameFixture::combo);      install(table, 567, &GameFixture::exit_active);

    static union { double align; unsigned char bytes[sizeof(CScriptDef)]; } def_store;
    CScriptDef* def = (CScriptDef*)def_store.bytes;
    def->DemonDoor_BeEvil_TriggerDistance = 16; def->DemonDoor_BeEvil_EvilnessNeeded = 2.0f;
    pGlobalScriptDef.Object = def;
    static union { double align; unsigned char bytes[sizeof(NScript::CV_DemonDoorsScript)]; } parent_store;
    CGameScriptInterfaceBase* game_interface = (CGameScriptInterfaceBase*)&game;
    memcpy(parent_store.bytes + 0x40, &game_interface, sizeof(game_interface));     // CLevelScriptBase::Game, +0x40
    parent_script = (NScript::CV_DemonDoorsScript*)parent_store.bytes;

    CScriptThing me, hero_handle; me_info = attach(me, me_thing); attach(hero_handle, hero_thing); hero = &hero_handle;
    actor = new Actor(me);
    long runs = 0, opened = 0, longest = 0;
    static const char covered[] = "bvrcCpdjkN0<ue>tmsWgIRHqwMD1B"; bool seen[sizeof(covered)] = { false };
    for (unsigned seed = 1; seed <= 40; ++seed)
    for (int claim = 0; claim <= 2; ++claim)
    for (int stale = 0; stale <= 1; ++stale) {
        scene.seed = seed; scene.claim_failures = claim; scene.stale_handle = stale != 0;
        for (long stop = 1; stop <= 64; ++stop) {
            scene.stop_at = stop;
            memset(&actual, 0, sizeof(actual)); memset(&expected, 0, sizeof(expected));
            memset(&answers, 0, sizeof(answers)); memset(&reference, 0, sizeof(reference));
            checks = 0; Ref ref; ref.run(); bool natural = ref.done && checks < stop;
            checks = 0; claims = 0; handle_object = movie_object = 0; live_objects = 0; paused = false;
            long things = released_things, actors = released_actors;
            {
                NScript::CV_DemonDoorsScript::CDF_BeEvil door(*parent_script, 0, me);
                me_refs = (long)me_info->RefCount;
                logging = true;
                CEntityScriptBase* script = &door;
                script->Main();
                logging = false;
                CHECK(stored_predicate && (*stored_predicate)());
                delete stored_predicate; stored_predicate = 0;
                CHECK((long)me_info->RefCount == me_refs);
            }
            if (strcmp(actual.text, expected.text)) {
                if (failures < 4) printf("seed %u claim %d stale %d stop %ld\n want %s\n got  %s\n", seed, claim, stale, stop, expected.text, actual.text);
                ++failures;
            }
            CHECK(!paused && live_objects == 0 && !movie_object);
            CHECK(released_things - things == (strchr(actual.text, 'N') ? 1 : 0));   // the region-exit handle, released once
            CHECK(released_actors - actors == (strchr(actual.text, 'C') ? 1 : 0));
            for (int c = 0; covered[c]; ++c) if (strchr(actual.text, covered[c])) seen[c] = true;
            ++runs; if (natural) ++opened; if (actual.used > longest) longest = actual.used;
            if (natural) break;
        }
    }
    CHECK(live_strings == 0 && opened > 0);
    for (int c = 0; covered[c]; ++c) if (!seen[c]) { printf("event %c never happened\n", covered[c]); ++failures; }
    pGlobalScriptDef.Object = 0;
    printf("%ld runs, %ld opened the door, longest trace %ld\n", runs, opened, longest);
    if (failures) { printf("%ld failures\n", failures); return 1; }
    puts("00e70460_TEST PASS");
    return 0;
}
