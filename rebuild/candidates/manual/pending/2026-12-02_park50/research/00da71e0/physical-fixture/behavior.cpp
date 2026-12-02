#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "engine/C3DVector.h"
#include "engine/TRetVoid.h"
#include "engine/CQ_MinionClifftopChaseScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
typedef NScript::CQ_MinionClifftopChaseScript Quest;
struct State {
    int route, health, stop, frame, checks, createdTimers, liveTimers, values[3], lines, heroCalls, active;
    char line[96];
    int at[96];
};
static State s;
static const CScriptThing *hero, *guardImpl;
static Quest *parent;
static void checkAt(bool x, int line) {
    if (!x) {
        fprintf(stderr, "failure line %d route=%d health=%d stop=%d frame=%d checks=%d\n", line, s.route,
                s.health, s.stop, s.frame, s.checks);
        exit(2);
    }
}
#define check(x) checkAt((x), __LINE__)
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
CCharString::CCharString() : PStringData(0) { attach(this, ""); }
CCharString::CCharString(const char *text, long len) : PStringData(0) {
    check(len == -1);
    attach(this, text);
}
CCharString::CCharString(const CCharString &other) : PStringData(0) { attach(this, textOf(other)); }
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

#include "../../00d2d1a0/physical-fixture/game-interfaces.inc"
#include "unreached.inc"
#include "process.inc"

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CScriptBase::CScriptBase() {}
CScriptBase::~CScriptBase() {}
CGameScriptInterfaceBase::~CGameScriptInterfaceBase() {}
template <class T> CLevelScriptBase<T>::~CLevelScriptBase() {}
CScriptThing::CScriptThing() {}
void CScriptThing::SetImplementation(CCountedPointer<CScriptThing> imp) { PImp = imp; }
bool CScriptThing::IsAlive() const { return PImp.Get() == guardImpl && guardImpl != 0; }
CCharString CScriptThing::GetDataString() const {
    check(IsAlive());
    return CCharString("GUARD");
}
const C3DVector &CScriptThing::GetPos() const { abort(); }
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
static CCharString join(const char *left, const char *right) {
    char out[96];
    check(strlen(left) + strlen(right) < sizeof(out));
    strcpy(out, left);
    strcat(out, right);
    return CCharString(out);
}
CCharString FABLE_FASTCALL operator+(const CCharString &left, const char *right) {
    return join(textOf(left), right);
}
CCharString FABLE_FASTCALL operator+(const char *left, const CCharString &right) {
    return join(left, textOf(right));
}
CCharString FABLE_FASTCALL operator+(const CCharString &left, const CCharString &right) {
    return join(textOf(left), textOf(right));
}
Quest::CQ_MinionClifftopChaseScript(CScriptDataBase *data, CGameScriptInterfaceBase &game)
    : CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>(data, game) {}
void Quest::Init() { abort(); }
void Quest::Main() { abort(); }
void Quest::RegisterMain() { abort(); }
bool NScript::CIsThingAlive::operator()() const { return Thing.IsAlive(); }
NScript::CPredicateBase *NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(*this); }
void CScriptBase::SetPredicate(const NScript::CPredicateBase &p) {
    check(this == parent && !s.active && p());
    NScript::CPredicateBase *copy = p.Clone();
    check((*copy)());
    delete copy;
    s.active = 1;
}
bool CScriptBase::IsActiveThreadTerminating() {
    check(this == parent && s.active);
    return ++s.checks == s.stop;
}
CGameScriptInterfaceBase *pDSTGame;
static EAIStateGroupType groupAt(int frame) {
    if (s.route == 0)
        return AI_STATE_FOLLOWING;
    if (s.route == 1)
        return AI_STATE_FIGHTING;
    if (s.route == 2)
        return AI_STATE_NONE;
    if (s.route == 3)
        return frame % 3 == 0 ? AI_STATE_FOLLOWING : AI_STATE_FIGHTING;
    return (EAIStateGroupType)((frame / 9) % 4);
}
static float healthAt(int frame) {
    if (s.health == 0)
        return 17;
    if (s.health == 1)
        return 18;
    return frame % 13 < 5 ? 10.f : 27.f;
}
struct GuardImplementation : public CScriptThing {
    virtual EAIStateGroupType GetCurrentStateGroupType() const {
        check(this == guardImpl);
        return groupAt(s.frame);
    }
};
class Game : public ScriptGameFixture {
  public:
    virtual long RegisterTimer() {
        check(s.createdTimers < 3);
        ++s.liveTimers;
        return s.createdTimers++;
    }
    virtual void DeregisterTimer(long id) {
        check(s.liveTimers && id == s.liveTimers - 1);
        --s.liveTimers;
    }
    virtual void SetTimer(long id, long value) {
        check(id == 0 || id == 2);
        check(value >= 0);
        s.values[id] = value;
    }
    virtual long GetTimer(long id) const {
        check(id == 0 || id == 2);
        return s.values[id];
    }
    virtual void NewScriptFrame() const {
        check(s.active != 0);
        ++s.frame;
        for (int i = 0; i < 3; ++i)
            if (s.values[i])
                --s.values[i];
    }
    virtual CScriptThing &GetHero() {
        ++s.heroCalls;
        return *const_cast<CScriptThing *>(hero);
    }
    virtual float GetHealth(const CScriptThing &who) const {
        check(who.IsAlive());
        return healthAt(s.frame);
    }
    virtual long AddNewConversation(const CScriptThing &who, bool a, bool b) const {
        check(who.IsAlive() && !a && !b);
        return 301 + s.lines;
    }
    virtual void AddPersonToConversation(long id, const CScriptThing &who) const {
        check(id == 301 + s.lines && &who == hero);
    }
    virtual void AddLineToConversation(long id, const CCharString &line, bool announcement,
                                       const CScriptThing &speaker, const CScriptThing &listener) const {
        check(id == 301 + s.lines && !announcement && speaker.IsAlive() && &listener == hero && s.lines < 95);
        const char *text = textOf(line);
        char kind = 0;
        if (!strcmp(text, "TEXT_SCR_MCC_GUARD_FOLLOWING"))
            kind = 'F';
        if (!strcmp(text, "TEXT_SCR_MCC_GUARD_ATTACK"))
            kind = 'A';
        if (!strcmp(text, "TEXT_QST_045_GUARD_HURT"))
            kind = 'H';
        if (!strcmp(text, "TEXT_QST_045_GUARD_CHATTER"))
            kind = 'C';
        if (!strcmp(text, "TEXT_QST_045_GUARD_TAUNT"))
            kind = 'T';
        check(kind != 0);
        s.at[s.lines] = s.frame;
        s.line[s.lines++] = kind;
    }
};
struct Oracle {
    int frame, checkCount, unique, cool, prev, current, count;
    Oracle()
        : frame(0), checkCount(0), unique(0), cool(0), prev(AI_STATE_NONE), current(AI_STATE_NONE), count(0) {
    }
    bool stop() { return ++checkCount == s.stop; }
    void line(char code) {
        check(count < s.lines && s.line[count] == code && s.at[count] == frame);
        ++count;
    }
    void tick() {
        ++frame;
        if (unique)
            --unique;
        if (cool)
            --cool;
    }
    void run() {
        tick();
        if (stop())
            return;
        current = groupAt(frame);
        for (;;) {
            if (stop())
                return;
            if (current != prev) {
                if (stop())
                    return;
                unique = 25;
                if (!cool) {
                    if (stop())
                        return;
                    if (current == AI_STATE_FOLLOWING || current == AI_STATE_FIGHTING) {
                        if (stop())
                            return;
                        line(current == AI_STATE_FOLLOWING ? 'F' : 'A');
                        cool = 10;
                    }
                }
            } else {
                if (stop())
                    return;
                if (!cool && healthAt(frame) < 18.0f) {
                    if (stop())
                        return;
                    line('H');
                    cool = 12;
                    unique += 2;
                } else if (!unique) {
                    if (stop())
                        return;
                    if (current == AI_STATE_FOLLOWING || current == AI_STATE_FIGHTING) {
                        if (stop())
                            return;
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
    s.route = route;
    s.health = hp;
    s.stop = stop;
    {
        Game game;
        pDSTGame = &game;
        NScript::CQ_SunnyvaleMasterData data;
        Quest quest(&data, game);
        parent = &quest;
        CScriptThing who, heroHandle;
        hero = &heroHandle;
        CCountedPointer<CScriptThing> implementation(new GuardImplementation);
        guardImpl = implementation.Get();
        who.SetImplementation(implementation);
        CCharString name("GuardChatter");
        CSpawnedFunc1<Quest, CScriptThing> callback(name, 19, &quest, &Quest::GuardChatter, who);
        CSpawnedFuncBase *entry = &callback;
        check(!entry->StopRunning);
        entry->SuspendableProcess();
        check(entry->StopRunning);
        Oracle expected;
        expected.run();
        check(s.active && s.frame == expected.frame && s.checks == expected.checkCount &&
              s.lines == expected.count && s.heroCalls == 2 * s.lines);
        check(s.createdTimers == (stop == 1 ? 2 : 3) && s.liveTimers == 2 && s.values[0] == expected.unique &&
              s.values[2] == expected.cool);
        for (int i = 0; i < s.lines; ++i)
            ++covered[(unsigned char)s.line[i]];
    }
    check(s.liveTimers == 0 && stringCount == 0);
}
int main() {
    int total = 0;
    for (int route = 0; route < 5; ++route)
        for (int hp = 0; hp < 3; ++hp)
            for (int stop = 1; stop <= 150; ++stop) {
                run(route, hp, stop);
                ++total;
            }
    for (const char *kind = "FAHCT"; *kind; ++kind)
        check(covered[(unsigned char)*kind] != 0);
    printf("00da71e0_TEST PASS (%d scenarios)\n", total);
    return 0;
}
