#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
// behaviour test: OakVale spawns the OakValeFire thread, teleports the hero to OV_HERO_START_MARKER, plays CS_OAKVALE_REVISITED
// with the hero cast inside a paused movie sequence, sizes Fires to FirePoint and removes every fire, deactivates
// CS_OakValeRevisited and removes every live "Fence"; every IsActiveThreadTerminating() exit is honoured
static int Fail(const char* what, const char* log) { std::printf("00ee8390_TEST FAIL %s [%s]\n", what, log); return 1; }
#define CHECK(cond) do { if (!(cond)) return Fail(#cond, g_log); } while (0)
static char g_log[8192];
static int g_checks = 0, g_termAt = 1000;
static void Log(const std::string& s) { std::strcat(g_log, s.c_str()); std::strcat(g_log, ";"); }
class CScriptThing { public: std::string Name; bool Alive; CScriptThing() : Name(""), Alive(false) {} bool IsAlive() const { return Alive; } };
struct CMovie { CMovie() {} ~CMovie() { Log("~movie"); } };
struct CPause { CPause() { Log("pause"); } ~CPause() { Log("unpause"); } };
struct CHandle { std::string Who; };
class CGame { public:
    std::vector<CScriptThing> Fences;
    CScriptThing GetHero() const { CScriptThing t; t.Name = "Hero"; t.Alive = true; return t; }
    CScriptThing GetThingWithScriptName(const char* n) const { CScriptThing t; t.Name = n; return t; }
    void EntityTeleportToThing(const CScriptThing& a, const CScriptThing& b, bool) const { Log("tele " + a.Name + ">" + b.Name); }
    void StartMovieSequence(const char* n, CMovie&) const { Log(std::string("movie[") + n + "]"); }
    void StartScriptingEntity(const CScriptThing& t, CHandle& h, int prio) const { char b[8]; std::sprintf(b, "%d", prio); h.Who = t.Name; Log("script " + t.Name + " " + b); }
    void RemoveThing(const CScriptThing& t, bool, bool b) const { Log("remove " + t.Name + (b ? " 1" : " 0")); }
    void DeactivateQuestLater(const char* q, int) const { Log(std::string("deact ") + q); }
    void GetAllThingsWithScriptName(const char* n, std::vector<CScriptThing>& out) const { if (std::strcmp(n, "Fence") == 0) out = Fences; }
};
struct CCS_OakValeRevisitedScript {
    CGame* Game; std::vector<CScriptThing> FirePoint, Fires; std::map<std::string, bool> OakValeFlag;
    bool IsActiveThreadTerminating() { return ++g_checks >= g_termAt; }
    void AddSpawnedFunction(const char* n, void (CCS_OakValeRevisitedScript::*)(), const char* g) { Log(std::string("spawn ") + n + "[" + g + "]"); }
    void RunCutsceneMacro(const char* n, std::map<std::string, CHandle>& cast, std::map<std::string, bool>* f, int, bool a, bool b)
    { Log(std::string("cs ") + n + " " + cast["Hero"].Who + (f == &OakValeFlag ? " flag" : " ?") + (a ? "1" : "0") + (b ? "1" : "0")); }
    void OakValeFire() {}
    void OakVale();
};
void CCS_OakValeRevisitedScript::OakVale()
{
    AddSpawnedFunction("OakValeFire", &CCS_OakValeRevisitedScript::OakValeFire, "");
    Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("OV_HERO_START_MARKER"), false);
    {
        CMovie movie;
        Game->StartMovieSequence("", movie);
        CPause pause;
        CHandle seh_hero;
        std::map<std::string, CHandle> cast;
        Game->StartScriptingEntity(Game->GetHero(), seh_hero, 4);
        cast["Hero"] = seh_hero;
        RunCutsceneMacro("CS_OAKVALE_REVISITED", cast, &OakValeFlag, 0, false, true);
    }
    Fires.resize(FirePoint.size());
    for (unsigned long i = 0; i < Fires.size(); ++i) {
        if (IsActiveThreadTerminating()) return;
        Game->RemoveThing(Fires[i], false, true);
    }
    if (IsActiveThreadTerminating()) return;
    Game->DeactivateQuestLater("CS_OakValeRevisited", 0);
    std::vector<CScriptThing> fences;
    Game->GetAllThingsWithScriptName("Fence", fences);
    for (unsigned long j = 0; j < fences.size(); ++j) {
        if (fences[j].IsAlive())
            Game->RemoveThing(fences[j], false, true);
    }
}
int main()
{
    CGame game; CScriptThing f; f.Name = "F1"; f.Alive = true; game.Fences.push_back(f); f.Name = "F2"; f.Alive = false;
    game.Fences.push_back(f); f.Name = "F3"; f.Alive = true; game.Fences.push_back(f);
    CCS_OakValeRevisitedScript s; s.Game = &game; s.FirePoint.resize(2); s.Fires.resize(5);
    s.OakVale();
    const char* head = "spawn OakValeFire[];tele Hero>OV_HERO_START_MARKER;movie[];pause;script Hero 4;cs CS_OAKVALE_REVISITED Hero flag01;unpause;~movie;";
    CHECK(std::strcmp(g_log, (std::string(head) + "remove  1;remove  1;deact CS_OakValeRevisited;remove F1 1;remove F3 1;").c_str()) == 0);
    CHECK(s.Fires.size() == 2 && g_checks == 3);
    g_log[0] = 0; g_checks = 0; g_termAt = 2; s.Fires.clear();
    s.OakVale();
    CHECK(std::strcmp(g_log, (std::string(head) + "remove  1;").c_str()) == 0);
    g_log[0] = 0; g_checks = 0; g_termAt = 3; s.Fires.clear();
    s.OakVale();
    CHECK(std::strcmp(g_log, (std::string(head) + "remove  1;remove  1;").c_str()) == 0);
    std::printf("00ee8390_TEST PASS\n");
    return 0;
}