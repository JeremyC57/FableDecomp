// 00eb5750 NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoAskingHeroToTalkToAssassin
// Leaf: ?DoAskingHeroToTalkToAssassin@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EB5750, 1536 bytes, thiscall. Identity: Ego_r.pdb + FableWin.pdb
//   ?DoAskingHeroToTalkToAssassin@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ.
// The guard answers the hero: on being talked to, a busy line (numbered 1..2 once spoken to) inside a movie sequence with the
//   non-scripted entities paused; on being hit (or hit by a non-healing special ability) while not set alight by the hero, an
//   attacked line. Retail 0x00EB5AC6 calls the counted movie-handle release 0x006E7AB0 out of line: the declaration-only
//   specialization is in engine/CScriptGameResourceObjectMovieBase.h under FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50.
// Pick-any: the object's ~CScriptGameResourceObjectMovieBase copy (25 bytes, leaf-referenced) differs from retail 0x006E7B80 (66) and
//   is identical (bytes, relocations, pick-any) to the copies landed 0x00D62480 and 0x00ED8680 emit (2026-11-24 decision; T3 nf340
//   0x006E7B80 line: add 0x00EB5750 as an emitter). Every other copy reads EQ under pk_all and pickany_vs_retail.py.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/TRetVoid.h"
#include "engine/fable_script_text.h"

namespace NScript {
void CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::DoAskingHeroToTalkToAssassin()
{
    TRetVoid _Fail_Val;
    if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        if (HasBeenSpokenTo) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (NextLine > 2) NextLine = 1;
            CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_BUSY" + Me.GetDataString() + GFIntToCharString(NextLine);
            if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game.GetHero(),full_text_name,GROUP_SELECT_NONE,false,true,false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            ++NextLine;
        } else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                MyEntityHandle.Speak(Game.GetHero(),"TEXT_QST_B07_HENCHMAN_BUSY" + Me.GetDataString(),GROUP_SELECT_NONE,false,true,false);
                while (MyEntityHandle.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            HasBeenSpokenTo = true;
        }
    }
    if ((Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
        (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
         !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) &&
        !ParentClass.HasHeroEnflamedEntity(Me)) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        if (NextLine > 2) NextLine = 1;
        CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_ATTACKED" + Me.GetDataString() + GFIntToCharString(NextLine);
        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
            MyEntityHandle.Speak(Game.GetHero(),full_text_name,GROUP_SELECT_NONE,false,true,false);
            while (MyEntityHandle.IsPerformingScriptTask()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        ++NextLine;
    }
}
}

// ---- Behaviour test (R-WFM4-1): the row text above verbatim on the engine headers. The script interface (slots 7, 70, 264, 370, 379),
// the guard's CScriptThing / entity-handle members, the parent's HasHeroEnflamedEntity and the counted movie-handle release are
// instrumented; an independent model predicts the spoken lines, movie starts / releases, pause / unpause pairs, frames and every
// termination point, over all 64 combinations of the six conditions x 2 spoken-to states x 3 starting line numbers x stop points.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
static int failures;
static void checkAt(bool ok, int line) { if (!ok) { if (failures < 5) printf("failure line %d\n", line); ++failures; } }
#define check(x) checkAt((x), __LINE__)
static const CCharString *strings[64];
static char contents[64][96];
static int stringCount;
static void attach(const CCharString *ob, const char *text) {
    if (stringCount >= 64 || strlen(text) >= 96) abort();
    strings[stringCount] = ob; strcpy(contents[stringCount++], text);
}
static const char *textOf(const CCharString &ob) {
    for (int i = 0; i < stringCount; ++i) if (strings[i] == &ob) return contents[i];
    check(false); return "";
}
CCharString::CCharString() : PStringData(0) { attach(this, ""); }
CCharString::CCharString(const char *text, long len) : PStringData(0) { check(len == -1); attach(this, text); }
CCharString::CCharString(const CCharString &other) : PStringData(0) { attach(this, textOf(other)); }
CCharString::~CCharString() {
    for (int i = 0; i < stringCount; ++i)
        if (strings[i] == this) {
            --stringCount; strings[i] = strings[stringCount];
            if (i != stringCount) strcpy(contents[i], contents[stringCount]);
            return;
        }
    check(false);
}
static CCharString join(const char *a, const char *b) {
    char out[96]; if (strlen(a) + strlen(b) >= sizeof(out)) abort();
    strcpy(out, a); strcat(out, b); return CCharString(out);
}
CCharString FABLE_FASTCALL operator+(const CCharString &l, const char *r) { return join(textOf(l), r); }
CCharString FABLE_FASTCALL operator+(const char *l, const CCharString &r) { return join(l, textOf(r)); }
CCharString FABLE_FASTCALL operator+(const CCharString &l, const CCharString &r) { return join(textOf(l), textOf(r)); }
CCharString::operator const char *() const { return textOf(*this); }
CCharString FABLE_FASTCALL GFIntToCharString(long n) { char b[16]; sprintf(b, "%ld", n); return CCharString(b); }
// Conditions and the event log.
struct Cond { bool talked, hit, special, heal, enflamed, healthy, spoken; unsigned long line; int stop; };
static Cond c;
static int checks, frames, busyFrames, movieStarts, movieReleases, pauses, unpauses, heroCalls;
static char said[8][96]; static int saidCount;
static CScriptThing heroHandle;
typedef NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard Guard;
static Guard *guard;
struct Peek : Guard {
    static size_t NextLineAt() { return offsetof(Peek, NextLine); }
    static size_t SpokenAt() { return offsetof(Peek, HasBeenSpokenTo); }
    static size_t MasterAt() { return offsetof(Peek, PMasterData); }
    static size_t HandleAt() { return offsetof(Peek, MyEntityHandle); }
};
static bool isMe(const CScriptThing *t) { return (const char *)t == (const char *)guard + 8; }
static bool hero(const CCharString &n) { return !strcmp(textOf(n), "SCRIPT_NAME_HERO"); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &n) const { check(isMe(this) && hero(n)); return c.talked; }
bool CScriptThing::MsgIsHitBy(const CCharString &n) const { check(isMe(this) && hero(n)); return c.hit; }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &n) const { check(isMe(this) && hero(n)); return c.special; }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a, const CCharString &n) const {
    check(isMe(this) && hero(n) && a == HERO_ABILITY_HEAL_LIFE_SPELL); return c.heal;
}
CCharString CScriptThing::GetDataString() const { check(isMe(this)); return CCharString("_A"); }
bool NScript::CV_MurderTwistFinalScript::HasHeroEnflamedEntity(const CScriptThing &t) { check(isMe(&t)); return c.enflamed; }
bool CEntityScriptBase::IsActiveThreadTerminating() const { check((const void *)this == (const void *)guard); return ++checks == c.stop; }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CScriptThing::CScriptThing() {}
CScriptThing::CScriptThing(const CScriptThing &o) : CBaseClass(o), PImp(o.PImp) {}
CScriptThing::~CScriptThing() {}
bool CScriptThing::IsAlive() const { abort(); }
const C3DVector &CScriptThing::GetPos() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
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
// The movie handle: CBaseObject (0x0099A380 / 0x0099A430) and the PImp release 0x006E7AB0 (declared-only in the row's TU).
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
static void *liveMovie;
template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer() { check(liveMovie != 0); ++movieReleases; liveMovie = 0; }
// The entity handle: CScriptGameResourceObjectScriptedThingBase slots 12 GetScriptThing, 13 Speak(.., const char*, ..), 26
// IsPerformingScriptTask (0x007E7490 / 0x007E7390 / 0x007E7450), dispatched through an instrumented table (the row calls them virtually).
static bool isHandle(const void *p) { return (const char *)p == (const char *)guard + Peek::HandleAt(); }
struct HandleFixture {
    void **dispatch;
    CScriptThing GetScriptThing() const { check(isHandle(this)); return CScriptThing(); }
    void Speak(const CScriptThing &to, const char *text, ETextGroupSelectionMethod m, bool a, bool b, bool d) {
        check(isHandle(this) && &to == &heroHandle && m == GROUP_SELECT_NONE && !a && b && !d && saidCount < 8 && pauses == unpauses + 1 && liveMovie);
        strcpy(said[saidCount++], text); busyFrames = 2;
    }
    bool IsPerformingScriptTask() const { check(isHandle(this)); return busyFrames > 0; }
};
static void *handleTable[40];
struct GameFixture {
    void **dispatch;
    void NewScriptFrame() const { ++frames; if (busyFrames) --busyFrames; }
    CScriptThing &GetHero() { ++heroCalls; return heroHandle; }
    float GetHealth(const CScriptThing &) const { return c.healthy ? 30.f : 0.f; }
    void StartMovieSequence(const CCharString &name, CScriptGameResourceObjectMovieBase &movie) {
        check(!strcmp(textOf(name), "") && !liveMovie); liveMovie = &movie; ++movieStarts;
    }
    void PauseAllNonScriptedEntities(bool on) { if (on) { check(pauses == unpauses); ++pauses; } else { check(pauses == unpauses + 1); ++unpauses; } }
};
template <class M> static void install(void **table, int slot, M method) {
    typedef char OnePointer[sizeof(method) == sizeof(void *) ? 1 : -1]; (void)sizeof(OnePointer);
    memcpy(table + slot, &method, sizeof(method));
}
// Independent model of one call: returns the predicted lines and counts.
struct Model {
    int checks, frames, starts; char lines[4][96]; int n; bool spoken; unsigned long line;
    bool stop() { return ++checks == c.stop; }
    void say(const char *t) { strcpy(lines[n++], t); }
    bool speak(const char *t) {                       // Speak + the busy wait; false when terminated
        if (!c.healthy) return true;
        say(t);
        for (int busy = 2; busy > 0; --busy) { ++frames; if (stop()) return false; }
        return !stop();
    }
    void run() {
        checks = frames = starts = n = 0; spoken = c.spoken; line = c.line;
        char text[96];
        if (c.talked) {
            if (stop()) return;
            ++starts;
            if (spoken) {
                if (stop()) return;
                if (line > 2) line = 1;
                sprintf(text, "TEXT_QST_B07_HENCHMAN_BUSY_A%lu", line);
                if (!speak(text)) return;
                ++line;
            } else {
                if (stop()) return;
                if (!speak("TEXT_QST_B07_HENCHMAN_BUSY_A")) return;
                spoken = true;
            }
        }
        if ((c.hit || (c.special && !c.heal)) && !c.enflamed) {
            if (stop()) return;
            ++starts;
            if (line > 2) line = 1;
            sprintf(text, "TEXT_QST_B07_HENCHMAN_ATTACKED_A%lu", line);
            if (!speak(text)) return;
            ++line;
        }
    }
};
// DoAskingHeroToTalkToAssassin is private (both PDBs): an explicit instantiation may name it (access is not checked there).
typedef void (Guard::*GuardMethod)();
static GuardMethod doAsking;
template <GuardMethod M> struct TakeMember { struct Init { Init() { doAsking = M; } }; static Init init; };
template <GuardMethod M> typename TakeMember<M>::Init TakeMember<M>::init;
template struct TakeMember<&Guard::DoAskingHeroToTalkToAssassin>;
static void CallDoAsking(Guard *g) { (g->*doAsking)(); }
static int cases;
static void *gameObject;
static void *pDSTGameFixture() { return gameObject; }
static void run() {
    static union { double align; unsigned char bytes[sizeof(Guard)]; } mem;
    memset(mem.bytes, 0, sizeof(mem));
    guard = (Guard *)mem.bytes;
    void *game = pDSTGameFixture();
    memcpy(mem.bytes + 4, &game, sizeof(game));                          // CEntityScriptBase::Game (+0x04)
    static NScript::CV_MurderTwistFinalScript *parent = (NScript::CV_MurderTwistFinalScript *)0x1000;
    memcpy(mem.bytes + Peek::MasterAt() - 4, &parent, sizeof(parent));    // ParentClass (the reference before PMasterData)
    memcpy(mem.bytes + Peek::NextLineAt(), &c.line, sizeof(c.line));
    new (mem.bytes + 8) CScriptThing();                                   // Me (+0x08): the CScriptThing vtable, instrumented members
    void **ht = handleTable; memcpy(mem.bytes + Peek::HandleAt(), &ht, sizeof(ht));   // MyEntityHandle's vptr: the instrumented table
    mem.bytes[Peek::SpokenAt()] = c.spoken;
    checks = frames = busyFrames = movieStarts = movieReleases = pauses = unpauses = heroCalls = saidCount = 0; liveMovie = 0;
    ++cases;
    CallDoAsking(guard);
    Model m; m.run();
    check(checks == m.checks && frames == m.frames && movieStarts == m.starts && movieReleases == m.starts && !liveMovie);
    check(pauses == m.starts && unpauses == m.starts && saidCount == m.n && stringCount == 0);
    for (int i = 0; i < saidCount && i < m.n; ++i) check(!strcmp(said[i], m.lines[i]));
    unsigned long line; memcpy(&line, mem.bytes + Peek::NextLineAt(), sizeof(line));
    if (m.checks != c.stop) check(line == m.line && (mem.bytes[Peek::SpokenAt()] != 0) == m.spoken);
}
int main() {
    void *table[400] = {0};
    GameFixture game = {table};
    install(table, 7, &GameFixture::NewScriptFrame);
    install(table, 70, &GameFixture::GetHero);
    install(table, 264, &GameFixture::GetHealth);
    install(table, 370, &GameFixture::StartMovieSequence);
    install(table, 379, &GameFixture::PauseAllNonScriptedEntities);
    gameObject = &game;
    install(handleTable, 12, &HandleFixture::GetScriptThing);
    install(handleTable, 13, &HandleFixture::Speak);
    install(handleTable, 26, &HandleFixture::IsPerformingScriptTask);
    check(doAsking != 0);
    int lines = 0;
    for (int bits = 0; bits < 64; ++bits)
        for (int spoken = 0; spoken < 2; ++spoken)
            for (unsigned long start = 1; start <= 3; ++start)
                for (int stop = 1; stop <= 12; ++stop) {
                    c.talked = (bits & 1) != 0; c.hit = (bits & 2) != 0; c.special = (bits & 4) != 0; c.heal = (bits & 8) != 0;
                    c.enflamed = (bits & 16) != 0; c.healthy = (bits & 32) != 0; c.spoken = spoken != 0; c.line = start; c.stop = stop;
                    run(); lines += saidCount;
                }
    if (failures || lines == 0) { printf("00eb5750_TEST FAIL (%d)\n", failures); return 1; }
    printf("00eb5750_TEST PASS (%d cases, %d lines)\n", cases, lines);
    return 0;
}
