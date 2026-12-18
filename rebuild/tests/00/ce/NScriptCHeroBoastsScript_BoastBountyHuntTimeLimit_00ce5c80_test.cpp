#include <cstdio>
#include <cstring>

// Behaviour test for 0x00ce5c80 NScript::CHeroBoastsScript::BoastBountyHuntTimeLimit: the outcomes the boast watch reports (completed / failed,
// with or without the game-info screen) and thread termination. The body is the row's, run against a scripted fake game.
class CCharString { public: const char* text; CCharString(const char* t) : text(t) { } };
enum EHeroAbility { HERO_ABILITY_PHYSICAL_SHIELD_SPELL = 4 };

struct FakeThing {
    bool aggressive, shield; int abilityAsked;
    bool MsgPerformedAnyAggressiveSpecialAbility() { return aggressive; }
    bool MsgPerformedSpecialAbility(EHeroAbility a) { abilityAsked = (int)a; return shield; }
};
struct MasterData {
    bool DarkwoodAllTradersAlive, MadBomberNoBombsExplode, HobbeCaveBoyUnharmed, BanditCampKillNoBandits, BanditCampKillManyBandits;
    bool AmbushTradersAllGuardsDead, AmbushTradersAllTradersDead, AmbushTradersSpyDead, HangingTreeGuardKilled, HangingTreeBanditKilled;
    bool OrchardFarmBanditKilled, OrchardFarmGuardKilled, BountyHuntWithinTimeLimit, BountyHuntTimeLimitExceeded;
    bool OFBRCratesStolen, OFBR_NoCratesWereStolen;
    long AmbushTradersKillCount, AmbushTradersBanditHireCount, DarkwoodPickpocketedAllTraders;
};
struct FakeGame;
typedef void (*FrameHook)(FakeGame&, MasterData&, int frame);
struct FakeGame {
    int frames, failedAt, completedAt, clickedAt, terminateAt, wieldUntil;
    int boastFailed, boastCompleted, infoShown, removedClothing, cancelledAbility, sheathed;
    bool unclothed, wielding; float health;
    char info[64];
    FakeThing hero; MasterData* master; FrameHook hook;
    void NewScriptFrame() { ++frames; if (wieldUntil >= 0 && frames >= wieldUntil) wielding = false; if (hook) hook(*this, *master, frames); }
    bool MsgOnQuestFailedBeforeScreenShown(const CCharString&) { return failedAt >= 0 && frames >= failedAt; }
    bool MsgOnQuestCompletedBeforeScreenShown(const CCharString&) { return completedAt >= 0 && frames >= completedAt; }
    bool MsgIsGameInfoClickedPast() { return clickedAt >= 0 && frames >= clickedAt; }
    void DisplayGameInfo(const CCharString& s) { ++infoShown; std::strcpy(info, s.text); }
    void SetBoastAsFailed(long id, const CCharString&) { boastFailed = (int)id; }
    void SetBoastAsCompleted(long id, const CCharString&) { boastCompleted = (int)id; }
    float GetHeroHealth() { return health; }
    bool IsHeroNaked() { return unclothed; }
    void RemoveHeroClothing() { ++removedClothing; unclothed = true; }
    void CancelUsingAbility(EHeroAbility a) { cancelledAbility = (int)a; }
    void SheatheHeroWeapons() { ++sheathed; }
    bool IsPlayerWieldingWeapon() { return wielding; }
    FakeThing& GetHero() { return hero; }
};

enum { BOAST_BOUNTY_HUNT_TIME_LIMIT = 15 };
struct CHeroBoastsScript {
    FakeGame* Game;
    MasterData* MasterScriptData;
    bool IsActiveThreadTerminating() { return Game->terminateAt >= 0 && Game->frames >= Game->terminateAt; }
    void BoastBountyHuntTimeLimit(CCharString questName)
    {
        while (!IsActiveThreadTerminating()) {
            if (Game->MsgOnQuestCompletedBeforeScreenShown(questName)) {
                if (IsActiveThreadTerminating())
                    return;
                if (MasterScriptData->BountyHuntWithinTimeLimit) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->SetBoastAsCompleted(BOAST_BOUNTY_HUNT_TIME_LIMIT, questName);
                } else {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->SetBoastAsFailed(BOAST_BOUNTY_HUNT_TIME_LIMIT, questName);
                }
                return;
            }
            if (Game->MsgOnQuestFailedBeforeScreenShown(questName) || MasterScriptData->BountyHuntTimeLimitExceeded) {
                if (IsActiveThreadTerminating())
                    return;
                if (MasterScriptData->BountyHuntTimeLimitExceeded) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->DisplayGameInfo("TEXT_QST_BOAST_STATE_FAILED_TIMELIMIT");
                    while (!Game->MsgIsGameInfoClickedPast()) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return;
                    }
                    if (IsActiveThreadTerminating())
                        return;
                }
                Game->SetBoastAsFailed(BOAST_BOUNTY_HUNT_TIME_LIMIT, questName);
                return;
            }
            Game->NewScriptFrame();
        }
    }

};

static FakeGame g; static MasterData m;
static void Reset()
{
    std::memset(&g, 0, sizeof(g)); std::memset(&m, 0, sizeof(m));
    g.failedAt = g.completedAt = g.clickedAt = g.terminateAt = g.wieldUntil = -1; g.health = 100.0f; g.master = &m;
}
static void Go() { CHeroBoastsScript s; s.Game = &g; s.MasterScriptData = &m; s.BoastBountyHuntTimeLimit(CCharString("Q_Boast")); }
static bool Info(const char* t) { return g.infoShown == 1 && std::strcmp(g.info, t) == 0; }
static void Exceed(FakeGame&, MasterData& md, int f) { if (f == 2) md.BountyHuntTimeLimitExceeded = true; }
#define CHECK(x) do { if (!(x)) { std::printf("00ce5c80_TEST FAIL line %d\n", __LINE__); return 1; } } while (0)
int main()
{
    Reset(); g.terminateAt = 0; Go(); CHECK(g.frames == 0 && g.boastFailed == 0 && g.boastCompleted == 0 && g.infoShown == 0);
    Reset(); m.BountyHuntWithinTimeLimit = true; g.completedAt = 3; Go(); CHECK(g.boastCompleted == 15 && g.boastFailed == 0 && g.frames == 3);
    Reset(); g.completedAt = 3; Go(); CHECK(g.boastFailed == 15 && g.boastCompleted == 0 && g.frames == 3 && g.infoShown == 0);
    Reset(); g.failedAt = 3; Go(); CHECK(g.boastFailed == 15 && g.boastCompleted == 0 && g.frames == 3 && g.infoShown == 0);
    Reset(); g.hook = Exceed; g.clickedAt = 5; Go(); CHECK(Info("TEXT_QST_BOAST_STATE_FAILED_TIMELIMIT") && g.boastFailed == 15 && g.frames == 5);
    std::printf("00ce5c80_TEST PASS\n");
    return 0;
}
