#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSPAWNEDFUNC1_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_END_GAME_BATTLE_MINION_PASS29
#define FABLE_RETAIL_END_GAME_BATTLE_MINION_TEST_DECLS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTBASE_OUTOFLINE_CTOR
#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#include "engine/CQ_EndGameFocalSitesScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "engine/CIsThingAlive.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
typedef NScript::CQ_EndGameFocalSitesScript Quest;
struct Scenario {
    int frames, closeFrames, distanceCalls, stopAt, checks, fades, n;
    char events[256];
};
static Scenario state;
static const CScriptThing *actorMe;
static CScriptThing *hero;
static CScriptThing *subjectImplementation;
static Quest *parent;
static CSpawnedFuncBase *pending;
static void checkAt(bool ok, int line) {
    if (!ok) {
        fprintf(stderr, "fixture mismatch at line %d in scenario %d/%d, events %s\n", line, state.closeFrames, state.stopAt,
                state.events);
        exit(2);
    }
}
#define check(condition) checkAt((condition), __LINE__)
static void record(char e) {
    check(state.n < 250);
    state.events[state.n++] = e;
    state.events[state.n] = 0;
}
static const CCharString *strings[128];
static char contents[128][96];
static int stringCount;
static void attach(const CCharString *ob, const char *s) {
    check(stringCount < 128 && strlen(s) < 96);
    strings[stringCount] = ob;
    strcpy(contents[stringCount++], s);
}
static const char *textOf(const CCharString &ob) {
    for (int i = 0; i < stringCount; ++i)
        if (strings[i] == &ob)
            return contents[i];
    check(false);
    return "";
}
CCharString::CCharString() : PStringData(0) {
    attach(this, "");
}
CCharString::CCharString(const char *text, long len) : PStringData(0) {
    check(len == -1);
    attach(this, text);
}
CCharString::CCharString(const CCharString &other) : PStringData(0) {
    attach(this, textOf(other));
}
CCharString::~CCharString() {
    for (int i = 0; i < stringCount; ++i)
        if (strings[i] == this) {
            --stringCount;
            strings[i] = strings[stringCount];
            if (i != stringCount)
                strcpy(contents[i], contents[stringCount]);
            return;
        }
    check(false);
}
CCharString FABLE_FASTCALL operator+(const CCharString &a, const CCharString &b) {
    check(!strcmp(textOf(a), "ParentClass.") && !strcmp(textOf(b), "FadeCreatureUp"));
    return CCharString("ParentClass.FadeCreatureUp");
}
#include "/opt/fable_lane/w22/b1208/00d2d1a0/game-interfaces.inc"
class FixtureGame : public ScriptGameFixture {
public:
    virtual void NewScriptFrame() const { ++state.frames; record('F'); }
    virtual CScriptThing& GetHero() { record('H'); return *hero; }
    virtual void EntitySetFacingAngleTowardsThing(const CScriptThing& who,const CScriptThing& towards,bool turn) const { check(&who==actorMe && &towards==hero && turn); record('A'); }
    virtual void EntitySetInFaction(const CScriptThing& who,const CCharString& faction) const { check(&who==actorMe && strcmp(textOf(faction),"FACTION_MONSTERS")==0); record('G'); }
};
#include "/opt/fable_lane/w22/b1208/00d2d1a0/unreached.inc"
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
CScriptBase::CScriptBase() {}
CScriptBase::~CScriptBase() {}
CEntityScriptBase::~CEntityScriptBase() {}
CGameScriptInterfaceBase::~CGameScriptInterfaceBase() {}
template <class T> CLevelScriptBase<T>::~CLevelScriptBase() {}
CScriptThing::CScriptThing() {}
Quest::CBattleMinion::~CBattleMinion() {}
// The landed allocator 0x00D2C340 (separate object in the physical fixture), restated for this single-object test.
CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Quest::CBattleMinion::Alloc(Quest& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CBattleMinion(parent, data, me));
}
void CScriptThing::SetImplementation(CCountedPointer<CScriptThing> value) {
    PImp = value;
}
bool CScriptThing::IsAlive() const {
    return PImp.Get() == subjectImplementation;
}
bool NScript::CIsThingAlive::operator()() const {
    return Thing.IsAlive();
}
NScript::CPredicateBase *NScript::CIsThingAlive::Clone() const {
    return new CIsThingAlive(*this);
}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase &predicate) {
    actorMe = &Me;
    check(predicate());
    record('P');
}
bool CEntityScriptBase::IsActiveThreadTerminating() const {
    record('T');
    return ++state.checks == state.stopAt;
}
NScript::CQ_EndGameFocalSitesScript::CQ_EndGameFocalSitesScript(CScriptDataBase *data,
                                                                CGameScriptInterfaceBase &game)
    : CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>(data, game) {}
void Quest::Main() {
    abort();
}
void Quest::Init() {
    abort();
}
void Quest::RegisterMain() {
    abort();
}
void Quest::OnPersist(CPersistContext &) {
    abort();
}
CScriptBase *Quest::CBattleMinion::GetParentScript() const {
    return &ParentClass;
}
void Quest::CBattleMinion::Init() {
    abort();
}
void Quest::CBattleMinion::OnPredicateFail() {
    abort();
}
CTimer::CTimer() {}
CTimer::~CTimer() {}

CASuspendableProcess::CASuspendableProcess(bool b, long, float t)
    : Running(false), StopRunning(false), TerminateUsingExceptions(b), TimeProcessSliceStarted(0),
      TimesliceLength(t) {}
CASuspendableProcess::~CASuspendableProcess() {}
void CASuspendableProcess::SuspendableProcess() {
    abort();
}
CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool b, long s, float t)
    : CASuspendableProcess(b, s, t), PMicrothread(0) {}
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() {}
void CSuspendableProcessMicrothread::RunSuspendableProcess() {
    abort();
}
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() {
    abort();
}
void CSuspendableProcessMicrothread::Restart() {
    abort();
}
CSpawnedFuncBase::CSpawnedFuncBase(const CCharString &n, unsigned long id)
    : CSuspendableProcessMicrothread(true, 64, 0.1f), ID(id), Name(n) {}
CSpawnedFuncBase::~CSpawnedFuncBase() {}
void CSpawnedFuncBase::OnInterrupted() {
    abort();
}
void CSpawnedFuncBase::OnPredicateFail() {
    abort();
}
void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase *f, const CCharString &region) {
    check(this == parent && !pending && f && f->ID == 0 &&
          !strcmp(textOf(f->Name), "ParentClass.FadeCreatureUp") && !*textOf(region));
    pending = f;
    record('S');
}
void Quest::FadeCreatureUp(CScriptThing thing) {
    check(this == parent && thing.IsAlive());
    record('U');
}
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing &a, const CScriptThing &b, float dist) {
    check(&a == actorMe && &b == hero && dist == 18.0f);
    record('D');
    return state.distanceCalls++ < state.closeFrames;
}
void FABLE_FASTCALL FadeOutAndKillEntity(const CScriptThing &a, float t, bool kill, bool fade) {
    // The native call passes the single-precision duration on the stack.
    const float expectedDuration = 0.2f;
    check(&a == actorMe && memcmp(&t, &expectedDuration, sizeof(t)) == 0 && kill && fade);
    ++state.fades;
    record('K');
}
static void run(int close, int stop, unsigned seed) {
    check(!pending && !stringCount);
    memset(&state, 0, sizeof(state));
    state.closeFrames = close;
    state.stopAt = stop;
    FixtureGame game;
    CScriptThing who, target;
    hero = &target;
    CCountedPointer<CScriptThing> whoData(new CScriptThing), heroData(new CScriptThing);
    subjectImplementation = whoData.Get();
    who.SetImplementation(whoData);
    target.SetImplementation(heroData);
    check(who.IsAlive() && !target.IsAlive());
    NScript::CQ_SunnyvaleMasterData data;
    Quest quest(&data, game);
    parent = &quest;
    CCountedPointer<CEntityScriptBase> actor = Quest::CBattleMinion::Alloc(quest, &data, who);
    check(!actor.IsNull() && actor->GetParentScript() == parent);
    srand(seed);
    (void)rand();
    int expectedRandom = rand();
    srand(seed);
    actor->Main();
    check(rand() == expectedRandom);
    char expected[256] = "PFT";
    if (stop != 1) {
        strcat(expected, "SGHA");
        int probes = 1;
        bool terminated = false;
        for (int i = 0; i <= close; ++i) {
            strcat(expected, "HD");
            if (i == close)
                break;
            strcat(expected, "FT");
            if (++probes == stop) {
                terminated = true;
                break;
            }
        }
        if (!terminated) {
            strcat(expected, "T");
            if (++probes != stop)
                strcat(expected, "K");
        }
        check(pending != 0);
        pending->SuspendableProcess();
        check(pending->StopRunning);
        strcat(expected, "U");
        delete pending;
        pending = 0;
    }
    check(!strcmp(expected, state.events));
    check((state.fades == 1) == (strchr(expected, 'K') != 0));
}
int main() {
    unsigned n = 0;
    for (int close = 0; close <= 8; ++close)
        for (int stop = 0; stop <= 12; ++stop)
            for (unsigned seed = 0; seed < 5; ++seed) {
                run(close, stop, seed);
                ++n;
            }
    check(!stringCount);
    printf("00d2d1a0_TEST PASS\n"); fprintf(stderr, "%u scenarios\n", n);
    return 0;
}
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const {
    abort();
}
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const {
    abort();
}
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing &, const char *,
                                                       ETextGroupSelectionMethod, bool, bool, bool) {
    abort();
}
bool CScriptThing::MsgIsHitBy(const CCharString &) const {
    abort();
}
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const {
    abort();
}
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const {
    abort();
}
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const {
    abort();
}