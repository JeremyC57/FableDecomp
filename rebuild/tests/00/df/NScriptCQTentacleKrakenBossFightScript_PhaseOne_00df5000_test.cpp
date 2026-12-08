// 0x00DF5000 CQ_TentacleKrakenBossFightScript::PhaseOne behaviour test (B12A run 9): self-contained doubles; PhaseOne below is the
// matched source body verbatim. Checks the full mission order and every cancellation point (no action after termination, no leaks).
#include <cassert>
#include <cstdio>
#include <string>
#include <vector>
#include <map>
static int Things = 0, Handles = 0, Movies = 0, Pauses = 0;
static bool Stopped = false;
static std::vector<std::string> Ev;
static void act(const std::string& s) { assert(!Stopped); Ev.push_back(s); }
class CCharString { public: std::string t; CCharString(const char* s = "") : t(s) {} bool operator<(const CCharString& o) const { return t < o.t; } };
class C3DVector { public: float x; C3DVector(float v = 0) : x(v) {} };
class CRGBColour { public: int r, g, b, a; CRGBColour(int R, int G, int B, int A) : r(R), g(G), b(B), a(A) {} };
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_HIGHEST = 4 };
enum EMusicSetType { MUSIC_SET_BOSS = 23 };
struct Cfg { int doors, nearAt, krakenFrames, exitAt, stopAt; Cfg() : doors(3), nearAt(2), krakenFrames(3), exitAt(2), stopAt(-1) {} };
static Cfg C; static int Frame = 0, Checks = 0, KrakenLeft = 0;
class CScriptThing { public:
    std::string n; int id;
    CScriptThing() : n(""), id(0) { ++Things; }
    CScriptThing(const std::string& s, int i) : n(s), id(i) { ++Things; }
    CScriptThing(const CScriptThing& o) : n(o.n), id(o.id) { ++Things; }
    CScriptThing& operator=(const CScriptThing& o) { n = o.n; id = o.id; return *this; }
    ~CScriptThing() { --Things; }
    C3DVector GetPos() const { return C3DVector((float)id); }
    float GetAngleXY() const { return (float)id * 2; }
    bool IsAlive() const { assert(n == "TheKraken"); return KrakenLeft-- > 0; }
};
class CScriptGameResourceObjectScriptedThingBase { public: int id; CScriptGameResourceObjectScriptedThingBase() : id(0) { ++Handles; }
    CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& o) : id(o.id) { ++Handles; }
    CScriptGameResourceObjectScriptedThingBase& operator=(const CScriptGameResourceObjectScriptedThingBase& o) { id = o.id; return *this; }
    ~CScriptGameResourceObjectScriptedThingBase() { --Handles; } };
class CScriptGameResourceObjectMovieBase { public: CScriptGameResourceObjectMovieBase() { ++Movies; } ~CScriptGameResourceObjectMovieBase() { assert(Pauses == 0); --Movies; } };
struct TRetVoid { void Return() {} };
struct GameMock {
    void NewScriptFrame() { act("frame"); ++Frame; }
    CScriptThing GetHero() { return CScriptThing("Hero", 1); }
    CScriptThing GetThingWithScriptName(const CCharString& s) { return CScriptThing(s.t, s.t == "TheKraken" ? 7 : 5); }
    CCharString GetActiveQuestName() { return CCharString("Q_PrisonEscape"); }
    void SetQuestCardObjective(const CCharString& q, const CCharString& o, const CCharString& r, const CCharString& x) { assert(q.t == "Q_PrisonEscape" && x.t == ""); act("obj " + o.t + " " + r.t); }
    void GetAllThingsWithScriptName(const CCharString& s, std::vector<CScriptThing>& v) { assert(s.t == "DoorBlock"); for (int i = 0; i < C.doors; ++i) v.push_back(CScriptThing("DoorBlock", 10 + i)); act("getdoors"); }
    CScriptThing CreateObject(const CCharString& d, const C3DVector& p, const CCharString& n) { assert(d.t == "OBJECT_ACTIVATION_RECEPTOR_DOOR_TEST" && n.t == "InvisoDoor"); act("door"); return CScriptThing("InvisoDoor", (int)p.x + 100); }
    CScriptThing CreateEffect(const CCharString& d, const C3DVector& p, const CCharString& n, float a, bool b, bool c) { assert(a == 0.0f && !b && !c); act("effect " + d.t + " " + n.t); return CScriptThing(n.t, (int)p.x + 200); }
    void EntitySetFacingAngle(const CScriptThing& t, float a, bool b) { assert(b && a == (float)((t.id % 100) * 2)); act("face"); }
    void EntitySetAlpha(const CScriptThing& t, float a, bool b) { assert(t.n == "InvisoDoor" && a == 0.0f && b); act("alpha"); }
    void StartMovieSequence(const CCharString& s, CScriptGameResourceObjectMovieBase&) { assert(s.t == ""); act("movie"); }
    void PauseAllNonScriptedEntities(bool p) { Pauses += p ? 1 : -1; }
    bool StartScriptingEntity(const CScriptThing& t, CScriptGameResourceObjectScriptedThingBase& h, EScriptAIPriority p) { assert(t.n == "Hero" && p == SCRIPT_AI_PRIORITY_HIGHEST); h.id = 1; act("script hero"); return true; }
    void OverrideMusic(EMusicSetType m, bool a, bool b) { assert(m == MUSIC_SET_BOSS && !a && !b); act("music"); }
    void EntityTeleportToThing(const CScriptThing& a, const CScriptThing& b, bool c) { assert(!c); act("teleport " + a.n + " " + b.n); }
    void MiniMapAddMarker(const CScriptThing& t, const CCharString& s) { assert(t.n == "TheKraken" && s.t == "HUD_ORB_QUEST_CORE"); act("marker"); }
    void AddQuestInfoBarHealth(const CScriptThing& t, const CRGBColour& c, const CCharString& s, float f) { assert(t.n == "TheKraken" && c.b == 255 && c.a == 255 && c.r == 0 && s.t == "HUD_QUEST_ICON_KRAKEN" && f == 1.0f); act("bar"); }
    void EntityFollowThing(const CScriptThing& a, const CScriptThing& b, float d, bool c) { assert(a.n == "MotherTorture" && b.n == "Hero" && d == 9.0f && c); act("follow"); }
    void RemoveThing(const CScriptThing& t, bool a, bool b) { assert(a && b); act("remove " + t.n); }
    void AddQuestRegion(const CCharString& q, const CCharString& r) { assert(q.t == "Q_PrisonEscapeRescueMother" && r.t == "Graveyard"); act("region"); }
};
struct CWideScreenMagicPauseEntities { GameMock& g; CWideScreenMagicPauseEntities(GameMock& x) : g(x) { g.PauseAllNonScriptedEntities(true); } ~CWideScreenMagicPauseEntities() { g.PauseAllNonScriptedEntities(false); } };
struct ScriptDef { long MotherFollowingHeroKrakenSafetyDistance; };
static ScriptDef Def = { 9 }; static ScriptDef* pGlobalScriptDef = &Def;
struct MasterData { bool MotherDodgingKraken; };
static int NearCalls = 0;
static bool IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float d)
{
    assert(a.n == "Hero");
    if (b.n == "TKBF_MainChamberEntranceMarker") { assert(d == 10.0f); return Frame >= C.nearAt; }
    assert(b.n == "S_ExitTrigger" && d == 6.0f); return ++NearCalls > C.exitAt;
}
static void RunCutsceneMacro(const CCharString& s, std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>& m, void* a, void* b, bool c, bool d)
{ assert(s.t == "CS_KRAKEN_INTRO" && !a && !b && !c && d && m.size() == 1 && m[CCharString("Hero")].id == 1 && Pauses == 1); act("cutscene"); }
namespace NScript {
class CQ_TentacleKrakenBossFightScript { public:
    GameMock* Game; MasterData* MasterScriptData; CScriptThing TheKraken;
    bool IsActiveThreadTerminating() { if (Stopped) return true; int n = Checks++; if (C.stopAt >= 0 && n >= C.stopAt) { Stopped = true; return true; } return false; }
    void PhaseOne();
};
}
void NScript::CQ_TentacleKrakenBossFightScript::PhaseOne()
{
    TRetVoid _Fail_Val;
    CScriptThing StartMissionMarker = Game->GetThingWithScriptName("TKBF_MainChamberEntranceMarker");
    while (!IsDistanceBetweenThingsUnder(Game->GetHero(), StartMissionMarker, 10.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_PRISON_ESCAPE_OBJECTIVE_05", "KrakenChamber", "");
    std::vector<CScriptThing> DoorBlockVec;
    CScriptThing TempParticle;
    CScriptThing TempDoor;
    std::vector<CScriptThing> EffectVec;
    Game->GetAllThingsWithScriptName("DoorBlock", DoorBlockVec);
    if (false) {} else for (long i = 0; i < DoorBlockVec.size(); ++i) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        TempDoor = Game->CreateObject("OBJECT_ACTIVATION_RECEPTOR_DOOR_TEST", DoorBlockVec[i].GetPos(), "InvisoDoor");
        TempParticle = Game->CreateEffect("HK_MAGIC_BARRIER", DoorBlockVec[i].GetPos(), "DoorBlock", 0.0f, false, false);
        Game->EntitySetFacingAngle(TempDoor, DoorBlockVec[i].GetAngleXY(), true);
        Game->EntitySetFacingAngle(TempParticle, DoorBlockVec[i].GetAngleXY(), true);
        Game->EntitySetAlpha(TempDoor, 0.0f, true);
        DoorBlockVec[i] = TempDoor;
        EffectVec.push_back(TempParticle);
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    TheKraken = Game->GetThingWithScriptName("TheKraken");
    {
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        CScriptGameResourceObjectScriptedThingBase seh_Hero;
        Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST);
        mymap["Hero"] = seh_Hero;
        RunCutsceneMacro("CS_KRAKEN_INTRO", mymap, 0, 0, false, true);
        Game->OverrideMusic(MUSIC_SET_BOSS, false, false);
    }
    Game->EntityTeleportToThing(Game->GetThingWithScriptName("MotherTorture"), Game->GetThingWithScriptName("MK_MOTHER_KRAKEN"), false);
    Game->MiniMapAddMarker(TheKraken, "HUD_ORB_QUEST_CORE");
    Game->AddQuestInfoBarHealth(TheKraken, CRGBColour(0, 0, 255, 255), "HUD_QUEST_ICON_KRAKEN", 1.0f);
    MasterScriptData->MotherDodgingKraken = true;
    Game->EntityFollowThing(Game->GetThingWithScriptName("MotherTorture"), Game->GetHero(), (float)pGlobalScriptDef->MotherFollowingHeroKrakenSafetyDistance, true);
    while (TheKraken.IsAlive()) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (false) {} else for (long i = 0; i < DoorBlockVec.size(); ++i) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->RemoveThing(DoorBlockVec[i], true, true);
        Game->CreateEffect("HK_MAGIC_BARRIER_OFF", EffectVec[i].GetPos(), "DoorBlockOff", 0.0f, false, false);
        Game->RemoveThing(EffectVec[i], true, true);
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    DoorBlockVec.clear();
    EffectVec.clear();
    MasterScriptData->MotherDodgingKraken = false;
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_PRISON_ESCAPE_OBJECTIVE_06", "Graveyard", "");
    CScriptThing exit_trigger = Game->GetThingWithScriptName("S_ExitTrigger");
    while (!IsDistanceBetweenThingsUnder(Game->GetHero(), exit_trigger, 6.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game->AddQuestRegion("Q_PrisonEscapeRescueMother", "Graveyard");
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("GraveyardFromPrisonRegionEntrance"), false);
}

static std::vector<std::string> Run(const Cfg& c, bool& dodging)
{
    C = c; Frame = 0; Checks = 0; KrakenLeft = c.krakenFrames; NearCalls = 0; Stopped = false; Ev.clear();
    {
        GameMock g; MasterData m; m.MotherDodgingKraken = false;
        NScript::CQ_TentacleKrakenBossFightScript k; k.Game = &g; k.MasterScriptData = &m;
        k.PhaseOne();
        dodging = m.MotherDodgingKraken;
    }
    assert(Things == 0 && Handles == 0 && Movies == 0 && Pauses == 0);
    return Ev;
}
static int Count(const std::vector<std::string>& e, const std::string& s) { int n = 0; for (size_t i = 0; i < e.size(); ++i) if (e[i] == s) ++n; return n; }
static size_t Pos(const std::vector<std::string>& e, const std::string& s) { for (size_t i = 0; i < e.size(); ++i) if (e[i] == s) return i; return e.size(); }
int main()
{
    int scenarios = 0;
    for (int doors = 0; doors <= 3; ++doors) for (int kf = 0; kf <= 2; ++kf) {
        Cfg c; c.doors = doors; c.krakenFrames = kf; bool dodging = true;
        std::vector<std::string> e = Run(c, dodging); ++scenarios;
        assert(!dodging);
        assert(Count(e, "door") == doors && Count(e, "alpha") == doors && Count(e, "face") == 2 * doors);
        assert(Count(e, "effect HK_MAGIC_BARRIER DoorBlock") == doors && Count(e, "effect HK_MAGIC_BARRIER_OFF DoorBlockOff") == doors);
        assert(Count(e, "remove InvisoDoor") == doors && Count(e, "remove DoorBlock") == doors);
        assert(Pos(e, "obj TEXT_QUEST_PRISON_ESCAPE_OBJECTIVE_05 KrakenChamber") < Pos(e, "getdoors"));
        assert(Pos(e, "movie") < Pos(e, "script hero") && Pos(e, "script hero") < Pos(e, "cutscene") && Pos(e, "cutscene") < Pos(e, "music"));
        assert(Pos(e, "music") < Pos(e, "teleport MotherTorture MK_MOTHER_KRAKEN") && Pos(e, "marker") < Pos(e, "bar") && Pos(e, "bar") < Pos(e, "follow"));
        assert(Pos(e, "follow") < Pos(e, "obj TEXT_QUEST_PRISON_ESCAPE_OBJECTIVE_06 Graveyard") && Pos(e, "region") < Pos(e, "teleport Hero GraveyardFromPrisonRegionEntrance"));
        assert(e.back() == "teleport Hero GraveyardFromPrisonRegionEntrance" && e[e.size() - 2] == "frame");
        int total = Checks;
        for (int stop = 0; stop <= total; ++stop) {
            Cfg d = c; d.stopAt = stop; bool dd = false;
            std::vector<std::string> q = Run(d, dd); ++scenarios;
            assert(stop == total || Count(q, "teleport Hero GraveyardFromPrisonRegionEntrance") == 0);
        }
    }
    assert(scenarios > 100);
    std::printf("00df5000_TEST PASS\n");
    return 0;
}