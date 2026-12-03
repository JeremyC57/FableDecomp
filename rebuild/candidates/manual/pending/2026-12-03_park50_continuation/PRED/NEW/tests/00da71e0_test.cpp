// NScript::CQ_MinionClifftopChaseScript::GuardChatter(CScriptThing Guard) -- the spawned per-guard chatter loop: predicate "Guard is
// alive", then once per frame compares the guard's AI state group with the previous frame's and speaks a following / attack line on a
// change (10-frame cooldown), a hurt line under 18 health (12-frame cooldown, +2 on the quest's unique-comment timer) or a chatter /
// taunt line when the 25-frame unique-comment timer runs out.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA71E0, 1549 bytes, thiscall, `ret 0Ch` (the by-value CScriptThing).
// Identity: Ego_r.pdb + FableWin.pdb ?GuardChatter@CQ_MinionClifftopChaseScript@NScript@@QAEXVCScriptThing@@@Z (agree_pdb; bound by
//   0x00DA6D50's spawn and called through CSpawnedFunc1<CQ_MinionClifftopChaseScript,CScriptThing>::SuspendableProcess 0x00DA77F0).
// Source: account B park50 (pass29 GuardChatter); P50PRED moved the CTimer / CScriptThing / CIsThingAlive member bodies out of the row
//   into add-only engine-header opt-ins under FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29 (R-WM4SPELL-2), and the GuardChatter
//   declaration and the EAIStateGroupType enumerators into engine headers (no private overlay).
// Pick-any: the object emits ??_GCIsThingAlive@NScript@@UAEPAXI@Z (46 bytes) where retail 0x00CDF160 is 45 bytes (compiler-generated
//   scalar deleting destructor; landed owner 0x00CDF160 is pick-any; R-LINKORDER-1 debt, see DEBT.tsv). Every leaf-referenced copy and
//   ~CIsThingAlive (84 bytes, 0x00E241B0) read EQ.
// Leaf: ?GuardChatter@CQ_MinionClifftopChaseScript@NScript@@QAEXVCScriptThing@@@Z
// Flags: /O2 /Oy /d2inlS64
// Inline-budget: the loop exit expands the Guard destructor, while the nested dialogue exits call it.
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/TRetVoid.h"
#include "engine/CQ_MinionClifftopChaseScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
void NScript::CQ_MinionClifftopChaseScript::GuardChatter(CScriptThing Guard)
{
    TRetVoid _Fail_Val;
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
    SetPredicate(CIsThingAlive(Guard));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    {
    CTimer RegulateFollowStateComment;
    RegulateFollowStateComment = 0;
    long PreviousAIState = AI_STATE_NONE;
    long CurrentAIState = Guard.GetCurrentStateGroupType();
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            break;
        if (CurrentAIState != PreviousAIState) {
            if (IsActiveThreadTerminating())
                goto terminated;
            MakeUniqueComment = 25;
            if (RegulateFollowStateComment == 0) {
                if (IsActiveThreadTerminating())
                    goto terminated;
                if (CurrentAIState == AI_STATE_FOLLOWING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_SCR_MCC_GUARD_FOLLOWING", false, Guard, Game.GetHero());
                    RegulateFollowStateComment = 10;
                } else if (CurrentAIState == AI_STATE_FIGHTING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_SCR_MCC_GUARD_ATTACK", false, Guard, Game.GetHero());
                    RegulateFollowStateComment = 10;
                }
            }
        } else {
            if (IsActiveThreadTerminating())
                goto terminated;
            if (RegulateFollowStateComment == 0 && Game.GetHealth(Guard) < 18.0f) {
                if (IsActiveThreadTerminating())
                    goto terminated;
                long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_045_" + Guard.GetDataString() + "_HURT", false, Guard, Game.GetHero());
                RegulateFollowStateComment = 12;
                MakeUniqueComment = MakeUniqueComment.GetTime() + 2;
            } else if (MakeUniqueComment == 0) {
                if (IsActiveThreadTerminating())
                    goto terminated;
                if (CurrentAIState == AI_STATE_FOLLOWING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_045_" + Guard.GetDataString() + "_CHATTER", false, Guard, Game.GetHero());
                } else if (CurrentAIState == AI_STATE_FIGHTING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_045_" + Guard.GetDataString() + "_TAUNT", false, Guard, Game.GetHero());
                }
                MakeUniqueComment = 25;
            }
        }
        PreviousAIState = CurrentAIState;
        CurrentAIState = Guard.GetCurrentStateGroupType();
    }
    return _Fail_Val.Return();
    }
terminated:
    
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif

}

// ---- Behaviour test (R-WFM4-1): the row body above, verbatim, on the engine headers; the script-interface slots it calls are
// instrumented through a fixture vtable (slot numbers from engine/CGameScriptInterfaceBase.h). An independent state machine (the
// Oracle below, adapted from the account B physical fixture research/00da71e0/physical-fixture/behavior.cpp) predicts every
// conversation line, frame, timer value and termination point; five guard-state schedules x three health schedules x 150
// termination points cover the following / attack / hurt / chatter / taunt dialogue branches and both terminated exits.
#include <stdio.h>
#include "engine/C3DVector.h"
#include <stdlib.h>
#include <string.h>
struct State {
    int route, health, stop, frame, checks, createdTimers, liveTimers, values[3], lines, heroCalls, predicates;
    char line[96];
    int at[96];
};
static State s;
static int failures;
static void checkAt(bool x, int line) {
    if (!x) {
        if (failures < 5) printf("failure line %d route=%d health=%d stop=%d frame=%d checks=%d\n", line, s.route, s.health, s.stop, s.frame, s.checks);
        ++failures;
    }
}
#define check(x) checkAt((x), __LINE__)
// CCharString: every live string is tracked by address with its text (balanced lifetimes are checked after each run).
static const CCharString *strings[128];
static char contents[128][96];
static int stringCount;
static void attach(const CCharString *ob, const char *text) {
    if (stringCount >= 128 || strlen(text) >= 96) abort();
    strings[stringCount] = ob;
    strcpy(contents[stringCount++], text);
}
static const char *textOf(const CCharString &ob) {
    for (int i = 0; i < stringCount; ++i)
        if (strings[i] == &ob) return contents[i];
    check(false);
    return "";
}
CCharString::CCharString() : PStringData(0) { attach(this, ""); }
CCharString::CCharString(const char *text, long len) : PStringData(0) { check(len == -1); attach(this, text); }
CCharString::CCharString(const CCharString &other) : PStringData(0) { attach(this, textOf(other)); }
CCharString::~CCharString() {
    for (int i = 0; i < stringCount; ++i)
        if (strings[i] == this) {
            --stringCount;
            strings[i] = strings[stringCount];
            if (i != stringCount) strcpy(contents[i], contents[stringCount]);
            return;
        }
    check(false);
}
static CCharString join(const char *left, const char *right) {
    char out[96];
    if (strlen(left) + strlen(right) >= sizeof(out)) abort();
    strcpy(out, left);
    strcat(out, right);
    return CCharString(out);
}
CCharString FABLE_FASTCALL operator+(const CCharString &left, const char *right) { return join(textOf(left), right); }
CCharString FABLE_FASTCALL operator+(const char *left, const CCharString &right) { return join(left, textOf(right)); }
// CScriptThing handles: the guard's implementation object answers the state query; the handle's own IsAlive / GetDataString are the
// out-of-line retail members (0x004AB130 / 0x004AA900) modelled on the handle identity.
static const CScriptThing *guardImpl;
static CScriptThing heroHandle;
static long released, liveInfos;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CScriptThing::CScriptThing() {}
CScriptThing::CScriptThing(const CScriptThing &other) : CBaseClass(other), PImp(other.PImp) {}
bool CScriptThing::IsAlive() const { return guardImpl != 0 && PImp.Data == guardImpl; }
CCharString CScriptThing::GetDataString() const { check(IsAlive()); return CCharString("GUARD"); }
const C3DVector &CScriptThing::GetPos() const { abort(); }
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
// The predicate: operator() (0x00CDF120) and Clone (0x00CDF130) are their retail bodies; SetPredicate (0x00CB7920) evaluates, clones
// and deletes the clone through the deleting slot (the row's inline-built temporary is destroyed by the row).
bool NScript::CIsThingAlive::operator()() const { return Thing.IsAlive(); }
NScript::CPredicateBase *NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(*this); }
typedef NScript::CQ_MinionClifftopChaseScript Quest;
static Quest *parent;
void CScriptBase::SetPredicate(const NScript::CPredicateBase &p) {
    check(this == (CScriptBase *)parent && s.predicates == 0 && s.frame == 0 && p());
    NScript::CPredicateBase *copy = p.Clone();
    check((*copy)());
    delete copy;
    ++s.predicates;
}
bool CScriptBase::IsActiveThreadTerminating() {
    check(this == (CScriptBase *)parent && s.predicates == 1);
    return ++s.checks == s.stop;
}
CGameScriptInterfaceBase *pDSTGame;
static EAIStateGroupType groupAt(int frame) {
    if (s.route == 0) return AI_STATE_FOLLOWING;
    if (s.route == 1) return AI_STATE_FIGHTING;
    if (s.route == 2) return AI_STATE_NONE;
    if (s.route == 3) return frame % 3 == 0 ? AI_STATE_FOLLOWING : AI_STATE_FIGHTING;
    return (EAIStateGroupType)((frame / 9) % 4);
}
static float healthAt(int frame) {
    if (s.health == 0) return 17;
    if (s.health == 1) return 18;
    return frame % 13 < 5 ? 10.f : 27.f;
}
struct GuardImplementation : public CScriptThing {
    virtual EAIStateGroupType GetCurrentStateGroupType() const { check(this == guardImpl); return groupAt(s.frame); }
};
static GuardImplementation guardObject;
static void FABLE_FASTCALL releaseGuard(void *raw) { check(raw == &guardObject); ++released; }
// The script interface: methods installed at their retail slots.
struct GameFixture {
    void **dispatch;
    void NewScriptFrame() const {
        check(s.predicates == 1);
        ++s.frame;
        for (int i = 0; i < 3; ++i)
            if (s.values[i]) --s.values[i];
    }
    CScriptThing &GetHero() { ++s.heroCalls; return heroHandle; }
    long RegisterTimer() { check(s.createdTimers == 0); ++s.createdTimers; ++s.liveTimers; return 2; }
    void DeregisterTimer(long id) { check(s.liveTimers == 1 && id == 2); --s.liveTimers; }
    void SetTimer(long id, long value) { check((id == 0 || id == 2) && value >= 0); s.values[id] = value; }
    long GetTimer(long id) const { check(id == 0 || id == 2); return s.values[id]; }
    float GetHealth(const CScriptThing &who) const { check(who.IsAlive()); return healthAt(s.frame); }
    long AddNewConversation(const CScriptThing &who, bool a, bool b) const { check(who.IsAlive() && !a && !b); return 301 + s.lines; }
    void AddPersonToConversation(long id, const CScriptThing &who) const { check(id == 301 + s.lines && &who == &heroHandle); }
    void AddLineToConversation(long id, const CCharString &line, bool announcement, const CScriptThing &speaker,
                               const CScriptThing &listener) const {
        check(id == 301 + s.lines && !announcement && speaker.IsAlive() && &listener == &heroHandle && s.lines < 95);
        const char *text = textOf(line);
        char kind = 0;
        if (!strcmp(text, "TEXT_SCR_MCC_GUARD_FOLLOWING")) kind = 'F';
        if (!strcmp(text, "TEXT_SCR_MCC_GUARD_ATTACK")) kind = 'A';
        if (!strcmp(text, "TEXT_QST_045_GUARD_HURT")) kind = 'H';
        if (!strcmp(text, "TEXT_QST_045_GUARD_CHATTER")) kind = 'C';
        if (!strcmp(text, "TEXT_QST_045_GUARD_TAUNT")) kind = 'T';
        check(kind != 0);
        s.at[s.lines] = s.frame;
        s.line[s.lines++] = kind;
    }
};
template <class M> static void install(void **table, int slot, M method) {
    typedef char OnePointer[sizeof(method) == sizeof(void *) ? 1 : -1];
    (void)sizeof(OnePointer);
    memcpy(table + slot, &method, sizeof(method));
}
// Independent model of GuardChatter: 25-frame unique-comment timer (quest member, id 0), 10 / 12-frame follow-comment cooldown
// (the local timer, id 2), the guard's state sampled once per frame.
struct Oracle {
    int frame, checkCount, unique, cool, prev, current, count;
    Oracle() : frame(0), checkCount(0), unique(0), cool(0), prev(AI_STATE_NONE), current(AI_STATE_NONE), count(0) {}
    bool stop() { return ++checkCount == s.stop; }
    void line(char code) {
        check(count < s.lines && s.line[count] == code && s.at[count] == frame);
        ++count;
    }
    void tick() {
        ++frame;
        if (unique) --unique;
        if (cool) --cool;
    }
    void run() {
        tick();
        if (stop()) return;
        current = groupAt(frame);
        for (;;) {
            if (stop()) return;
            if (current != prev) {
                if (stop()) return;
                unique = 25;
                if (!cool) {
                    if (stop()) return;
                    if (current == AI_STATE_FOLLOWING || current == AI_STATE_FIGHTING) {
                        if (stop()) return;
                        line(current == AI_STATE_FOLLOWING ? 'F' : 'A');
                        cool = 10;
                    }
                }
            } else {
                if (stop()) return;
                if (!cool && healthAt(frame) < 18.0f) {
                    if (stop()) return;
                    line('H');
                    cool = 12;
                    unique += 2;
                } else if (!unique) {
                    if (stop()) return;
                    if (current == AI_STATE_FOLLOWING || current == AI_STATE_FIGHTING) {
                        if (stop()) return;
                        line(current == AI_STATE_FOLLOWING ? 'C' : 'T');
                    }
                    unique = 25;
                }
            }
            prev = current;
            current = groupAt(frame);
            tick();
        }
    }
};
static int covered[256];
static void run(int route, int hp, int stop) {
    check(stringCount == 0);
    memset(&s, 0, sizeof(s));
    s.route = route; s.health = hp; s.stop = stop;
    static union { double align; unsigned char bytes[sizeof(Quest)]; } script;
    memset(script.bytes, 0, sizeof(script));
    memcpy(script.bytes + 0x40, &pDSTGame, sizeof(pDSTGame));          // CLevelScriptBase::Game (+0x40); MakeUniqueComment (+0x58) is timer 0
    parent = (Quest *)script.bytes;
    released = 0;
    {
        CScriptThing guard;
        guard.PImp.Data = &guardObject;
        guard.PImp.Info = new CCPPointerInfo(1, releaseGuard, &guardObject);
        guardImpl = &guardObject;
        parent->GuardChatter(guard);                                   // by value: the row destroys its copy on every exit
        check(guard.PImp.Info->RefCount == 1 && released == 0);
        Oracle expected;
        expected.run();
        check(s.predicates == 1 && s.frame == expected.frame && s.checks == expected.checkCount && s.lines == expected.count &&
              s.heroCalls == 2 * s.lines);
        check(s.createdTimers == (stop == 1 ? 0 : 1) && s.liveTimers == 0 && s.values[0] == expected.unique);
        if (stop != 1) check(s.values[2] == expected.cool);
        for (int i = 0; i < s.lines; ++i) ++covered[(unsigned char)s.line[i]];
    }
    check(released == 1 && stringCount == 0);
}
int main() {
    void *table[400] = {0};
    GameFixture game = {table};
    install(table, 7, &GameFixture::NewScriptFrame);
    install(table, 70, &GameFixture::GetHero);
    install(table, 87, &GameFixture::RegisterTimer);
    install(table, 88, &GameFixture::DeregisterTimer);
    install(table, 89, &GameFixture::SetTimer);
    install(table, 90, &GameFixture::GetTimer);
    install(table, 264, &GameFixture::GetHealth);
    install(table, 364, &GameFixture::AddNewConversation);
    install(table, 365, &GameFixture::AddPersonToConversation);
    install(table, 366, &GameFixture::AddLineToConversation);
    pDSTGame = (CGameScriptInterfaceBase *)&game;
    int total = 0;
    for (int route = 0; route < 5; ++route)
        for (int hp = 0; hp < 3; ++hp)
            for (int stop = 1; stop <= 150; ++stop) { run(route, hp, stop); ++total; }
    for (const char *kind = "FAHCT"; *kind; ++kind) check(covered[(unsigned char)*kind] != 0);
    if (failures) { printf("00da71e0_TEST FAIL (%d)\n", failures); return 1; }
    printf("00da71e0_TEST PASS (%d scenarios)\n", total);
    return 0;
}
