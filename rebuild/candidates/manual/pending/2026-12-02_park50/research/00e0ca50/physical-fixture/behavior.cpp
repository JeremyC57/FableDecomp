#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_UNDEAD_RISING_FIREFLY_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_UndeadRisingScript.h"
#include "engine/CTimer.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"

typedef NScript::CQ_UndeadRisingScript Quest;
struct Scenario {
    int start, finish, lifetime, stop, mode;
    int frame, checks, timer, registered, graves, spawned, live, awakeUntil;
    char events[1024];
    int next;
};
static Scenario s;
static Quest *parent;
static void checkAt(bool x, int n) {
    if (!x) {
        fprintf(stderr, "mismatch at %d for start %d finish %d life %d stop %d mode %d trace %s\n", n,
                s.start, s.finish, s.lifetime, s.stop, s.mode, s.events);
        exit(2);
    }
}
#define check(x) checkAt((x), __LINE__)
static void event(char c) {
    check(s.next < 1023);
    s.events[s.next++] = c;
    s.events[s.next] = 0;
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

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CScriptBase::CScriptBase() {}
CScriptBase::~CScriptBase() {}
CEntityScriptBase::~CEntityScriptBase() {}
CGameScriptInterfaceBase::~CGameScriptInterfaceBase() {}
template <class T> CLevelScriptBase<T>::~CLevelScriptBase() {}
C3DVector CScriptThing::NullCoord;
void CScriptThing::SetImplementation(CCountedPointer<CScriptThing> implementation) { PImp = implementation; }
bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
Quest::CQ_UndeadRisingScript(CScriptDataBase *data, CGameScriptInterfaceBase &game)
    : CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>(data, game) {}
void Quest::RegisterMain() { abort(); }
void Quest::Init() { abort(); }
void Quest::Main() { abort(); }
Quest::CUndeadRisingFirefly::~CUndeadRisingFirefly() {}
void Quest::CUndeadRisingFirefly::Init() { abort(); }
CScriptBase *Quest::CUndeadRisingFirefly::GetParentScript() const { return &ParentClass; }
bool CEntityScriptBase::IsActiveThreadTerminating() const {
    event('T');
    return ++s.checks == s.stop;
}
CGameScriptInterfaceBase *pDSTGame;

static void updateQuest() {
    parent->quest_status = s.frame < s.start    ? Quest::NOT_ACTIVE
                           : s.frame < s.finish ? Quest::GRUNT_BATTLE
                                                : Quest::BOSS_BATTLE;
}

struct ScriptEntity : public CScriptThing {
    bool grave;
    int id;
    C3DVector position;
    ScriptEntity(bool isGrave, int ident)
        : grave(isGrave), id(ident), position(float(ident), float(ident + 100), float(ident + 200)) {
        ++s.live;
    }
    virtual ~ScriptEntity() { --s.live; }
    virtual const C3DVector &GetPos() const { return position; }
    virtual bool IsAlive() const {
        check(!grave && id == s.spawned);
        event('A');
        return s.frame < s.awakeUntil;
    }
};
static CScriptThing handle(bool grave, int id) {
    CScriptThing result;
    result.SetImplementation(CCountedPointer<CScriptThing>(new ScriptEntity(grave, id)));
    return result;
}
class FireflyGame : public ScriptGameFixture {
  public:
    virtual void NewScriptFrame() const {
        event('F');
        ++s.frame;
        check(s.frame < 100);
        if (s.timer > 0)
            --s.timer;
        updateQuest();
    }
    virtual CScriptThing GetRandomThingWithScriptName(const CCharString &name) const {
        check(!strcmp(textOf(name), "UndeadRisingGrave"));
        event('G');
        ++s.graves;
        if (s.mode == 2 && s.graves % 2)
            return CScriptThing();
        return handle(true, s.graves);
    }
    virtual long RegisterTimer() {
        check(!s.registered);
        s.registered = 1;
        event('R');
        if (s.mode == 1)
            parent->quest_status = Quest::BOSS_BATTLE;
        return 37;
    }
    virtual void DeregisterTimer(long id) {
        check(id == 37 && s.registered);
        s.registered = 0;
        event('D');
    }
    virtual void SetTimer(long id, long value) {
        check(id == 37 && s.registered && (value == 0 || value == 7));
        s.timer = value;
        event(value ? '7' : '0');
    }
    virtual long GetTimer(long id) const {
        check(id == 37 && s.registered);
        event('Q');
        return s.timer;
    }
    virtual CScriptThing CreateCreature(const CCharString &def, const C3DVector &position,
                                        const CCharString &binding, bool unknown) const {
        check(!strcmp(textOf(def), "CREATURE_OK_UNDEAD_SOLDIER_SWORD"));
        check(!strcmp(textOf(binding), "UndeadRisingZombieAttacker") && !unknown);
        if (s.mode == 2 && s.graves % 2)
            check(position.X == 0 && position.Y == 0 && position.Z == 0);
        else
            check(position.X == s.graves && position.Y == s.graves + 100 && position.Z == s.graves + 200);
        event('C');
        ++s.spawned;
        s.awakeUntil = s.frame + s.lifetime;
        if (s.mode == 3 && s.spawned % 2)
            return CScriptThing();
        return handle(false, s.spawned);
    }
    virtual void EntitySetCutsceneBehaviour(const CScriptThing &who, ECutsceneBehaviour how) const {
        check(how == CUTSCENE_BEHAVIOUR_NOT_PAUSED);
        if (s.mode == 3 && s.spawned % 2)
            check(who.GetPos().Y == 0);
        else
            check(who.GetPos().Y == s.spawned + 100);
        event('B');
    }
};
struct Oracle {
    char trace[1024];
    int next, frame, checkNumber, deadline, spawnCount;
    Oracle() : next(0), frame(0), checkNumber(0), deadline(0), spawnCount(0) { trace[0] = 0; }
    void add(char c) {
        check(next < 1023);
        trace[next++] = c;
        trace[next] = 0;
    }
    bool stop() {
        add('T');
        return ++checkNumber == s.stop;
    }
    bool tick() {
        add('F');
        ++frame;
        return stop();
    }
    bool spawn() {
        if (stop())
            return false;
        add('C');
        add('B');
        ++spawnCount;
        if (s.mode != 3 || !(spawnCount % 2)) {
            add('A');
            for (int i = 0; i < s.lifetime; ++i) {
                if (tick())
                    return false;
                add('A');
            }
        }
        if (stop())
            return false;
        add('7');
        deadline = frame + 7;
        return true;
    }
    void run() {
        while (frame < s.start)
            if (tick())
                return;
        if (stop())
            return;
        add('G');
        add('R');
        add('0');
        if (s.mode != 1) {
            if (!spawn()) {
                add('D');
                return;
            }
            while (frame < s.finish) {
                if (tick()) {
                    add('D');
                    return;
                }
                add('G');
                add('Q');
                while (frame < deadline) {
                    if (tick()) {
                        add('D');
                        return;
                    }
                    add('Q');
                }
                if (stop()) {
                    add('D');
                    return;
                }
                if (frame < s.finish && !spawn()) {
                    add('D');
                    return;
                }
            }
        }
        stop();
        add('D');
    }
};
static void run(int start, int length, int life, int stop, int mode) {
    check(!stringCount && !s.live);
    memset(&s, 0, sizeof(s));
    s.start = start;
    s.finish = start + length;
    s.lifetime = life;
    s.stop = stop;
    s.mode = mode;
    FireflyGame game;
    pDSTGame = &game;
    NScript::CQ_SunnyvaleMasterData data;
    Quest quest(&data, game);
    parent = &quest;
    updateQuest();
    CScriptThing me;
    const int initialStrings = stringCount;
    {
        CCountedPointer<CEntityScriptBase> actor = Quest::CUndeadRisingFirefly::Alloc(quest, &data, me);
        check(!actor.IsNull() && actor->GetParentScript() == parent);
        actor->Main();
    }
    Oracle expected;
    expected.run();
    if (strcmp(s.events, expected.trace))
        fprintf(stderr, "expected %s\n", expected.trace);
    check(!strcmp(s.events, expected.trace));
    check(s.spawned == expected.spawnCount);
    check(s.frame == expected.frame);
    check(!s.registered);
    check(!s.live);
    check(stringCount == initialStrings);
}
int main() {
    int n = 0;
    const int length[] = {1, 6, 8, 19, 34};
    for (int start = 0; start <= 2; ++start)
        for (int span = 0; span < 5; ++span)
            for (int life = 0; life <= 4; life += 2)
                for (int stop = 0; stop <= 34; ++stop)
                    for (int mode = 0; mode < 4; ++mode) {
                        run(start, length[span], life, stop, mode);
                        ++n;
                    }
    check(!s.live && !stringCount);
    printf("00e0ca50_TEST PASS (%d scenarios)\n", n);
    return 0;
}
CScriptThing::CScriptThing(const CScriptThing &other) : CBaseClass(other), PImp(other.PImp) {}
