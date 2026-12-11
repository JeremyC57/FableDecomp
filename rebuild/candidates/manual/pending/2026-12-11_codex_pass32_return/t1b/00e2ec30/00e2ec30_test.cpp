#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
template<class T> class TRet {
    T Val;
public:
    TRet(const T& val) : Val(val) {}
    T Return() { return Val; }
};

static int things_live, strings_live;
static std::vector<int> calls;

struct Description {
    bool alive;
    const char* data;
};
static Description descriptions[4];

class CCharString {
    const char* text;
public:
    CCharString(const char* value = "") : text(value) { ++strings_live; }
    CCharString(const CCharString& rhs) : text(rhs.text) { ++strings_live; }
    ~CCharString() { --strings_live; }
    bool operator==(const char* other) const { return std::strcmp(text, other) == 0; }
};

class CScriptThing {
public:
    int id;
    CScriptThing(int value = 0) : id(value) { ++things_live; }
    CScriptThing(const CScriptThing& rhs) : id(rhs.id) { ++things_live; }
    ~CScriptThing() { --things_live; }
    bool IsAlive() const {
        calls.push_back(20 + id);
        return descriptions[id].alive;
    }
    CCharString GetDataString() const {
        calls.push_back(30 + id);
        return CCharString(descriptions[id].data);
    }
};

struct GameMock {
    int count;
    long GetAllThingsWithScriptName(const CCharString& name, std::vector<CScriptThing>& things) {
        if (!(name == "AS_Trickster")) std::exit(2);
        calls.push_back(1);
        for (int i = 1; i <= 3; ++i) things.push_back(CScriptThing(i));
        return count;
    }
};

namespace NScript {
class CV_AmbushScamScript {
public:
    GameMock Game;
    bool MoralitySwitch;
    int stop, checks;
    bool IsActiveThreadTerminating() {
        calls.push_back(2);
        return ++checks == stop;
    }
    CScriptThing GetTrickster();
};
}

CScriptThing NScript::CV_AmbushScamScript::GetTrickster()
{
    CScriptThing Bob;
    TRet<CScriptThing> _Fail_Val(Bob);
    std::vector<CScriptThing> Tricksters;
    CScriptThing trickster;
    CCharString data;
    long num = Game.GetAllThingsWithScriptName("AS_Trickster", Tricksters);
    if (false) {} else for (long idx = 0; idx < num; ++idx) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        trickster = Tricksters[idx];
        if (trickster.IsAlive()) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (MoralitySwitch && trickster.GetDataString() == "Good") {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                return trickster;
            }
            if (!MoralitySwitch && trickster.GetDataString() == "Evil") {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                return trickster;
            }
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    return Bob;
}

static int model(int count, bool good, int stop, std::vector<int>& wanted) {
    wanted.push_back(1);
    int checks = 0;
    for (int id = 1; id <= count; ++id) {
        wanted.push_back(2);
        if (++checks == stop) return 0;
        wanted.push_back(20 + id);
        if (!descriptions[id].alive) continue;
        wanted.push_back(2);
        if (++checks == stop) return 0;
        wanted.push_back(30 + id);
        if (std::strcmp(descriptions[id].data, good ? "Good" : "Evil")) continue;
        wanted.push_back(2);
        if (++checks == stop) return 0;
        return id;
    }
    wanted.push_back(2);
    return 0;
}

int main() {
    const char* texts[] = {"Good", "Good", "Evil", "Other"};
    int scenarios = 0;
    for (int pattern = 0; pattern < 64; ++pattern) {
        int digits = pattern;
        for (int id = 1; id <= 3; ++id) {
            int kind = digits % 4;
            digits /= 4;
            descriptions[id].alive = kind != 0;
            descriptions[id].data = texts[kind];
        }
        for (int count = -1; count <= 3; ++count) {
            for (int good = 0; good <= 1; ++good) {
                for (int stop = 0; stop <= 10; ++stop) {
                    NScript::CV_AmbushScamScript script;
                    script.Game.count = count;
                    script.MoralitySwitch = good != 0;
                    script.stop = stop;
                    script.checks = 0;
                    std::vector<int> wanted;
                    int expected = model(count, script.MoralitySwitch, stop, wanted);
                    calls.clear();
                    if (script.GetTrickster().id != expected || calls != wanted) return 3;
                    if (things_live || strings_live) return 4;
                    ++scenarios;
                }
            }
        }
    }
    if (scenarios != 7040) return 5;
    std::puts("00e2ec30_TEST PASS");
    return 0;
}
