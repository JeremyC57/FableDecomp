// Behaviour test for 0x00D9D650 CQ_HobbeToothContestScript::CheckToSeeIfWhisperHit: model plus the row's body (thread state,
// thing and game stubbed). Checks: terminating at once does nothing; a dead (or empty) Whisper ends the loop without healing;
// each live frame heals by 1 and advances a frame; a plain hero hit, or a non-heal special ability from the hero, sets the hero
// faction, opens a conversation with Whisper, adds the hero, adds the "hit me" line (Whisper speaking to the hero) and pauses
// 3 s; a heal-life-spell hit does not; a hit while terminating returns before reacting.
#include <stdio.h>
#include <string.h>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
enum EHeroAbility { HERO_ABILITY_HEAL_LIFE_SPELL = 14 };
struct CCharString { const char* S; CCharString(const char* s) : S(s) {} };
struct CImp { int AliveFrames; int HitFrame; int AbilityFrame; int Ability; int Frame; };
struct CScriptThing {
    CImp* PImp;
    bool IsAlive() const { return PImp && PImp->Frame < PImp->AliveFrames; }
    bool MsgIsHitBy(const CCharString& h) const { return PImp && !strcmp(h.S, "SCRIPT_NAME_HERO") && PImp->HitFrame == PImp->Frame; }
    bool MsgIsHitByAnySpecialAbilityFrom(const CCharString& h) const { return PImp && !strcmp(h.S, "SCRIPT_NAME_HERO") && PImp->AbilityFrame == PImp->Frame; }
    bool MsgIsHitBySpecialAbilityFrom(EHeroAbility a, const CCharString& h) const { return MsgIsHitByAnySpecialAbilityFrom(h) && PImp->Ability == a; }
};
static CScriptThing g_hero;
struct CGame {
    CImp* W; float Health; int Faction, Conv, Person, Line, Pauses, TermAfterHit, HealFrame; float PauseTime; bool LineOk;
    void ModifyThingHealth(const CScriptThing&, float h, bool) { Health += h; HealFrame = W->Frame; }
    void EntitySetInFaction(const CScriptThing&, const CCharString& f) { if (!strcmp(f.S, "FACTION_HERO")) ++Faction; }
    long AddNewConversation(const CScriptThing& t, bool, bool) { ++Conv; return t.PImp == W ? 77 : -1; }
    void AddPersonToConversation(long c, const CScriptThing& p) { if (c == 77 && p.PImp == g_hero.PImp) ++Person; }
    CScriptThing& GetHero() { return g_hero; }
    void AddLineToConversation(long c, const CCharString& l, bool, const CScriptThing& sp, const CScriptThing& li)
    { ++Line; LineOk = c == 77 && !strcmp(l.S, "TEXT_QST_035_WHISPER_HIT_ME_10") && sp.PImp == W && li.PImp == g_hero.PImp; }
    void Pause(float t) { ++Pauses; PauseTime = t; }
    void NewScriptFrame() { ++W->Frame; }
};
struct CScript {
    CGame Game; int TermAt; int Checks;
    bool IsActiveThreadTerminating() { ++Checks; return Game.W->Frame >= TermAt || (Game.TermAfterHit && Game.HealFrame == Game.W->Frame && Game.W->Frame == Game.W->HitFrame); }
    void CheckToSeeIfWhisperHit(CScriptThing whisper);
};
void CScript::CheckToSeeIfWhisperHit(CScriptThing whisper)
{
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (!whisper.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            return;
        }
        Game.ModifyThingHealth(whisper, 1.0f, false);
        if (whisper.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (whisper.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                && !whisper.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            Game.EntitySetInFaction(whisper, "FACTION_HERO");
            long conversation = Game.AddNewConversation(whisper, false, false);
            Game.AddPersonToConversation(conversation, Game.GetHero());
            Game.AddLineToConversation(conversation, "TEXT_QST_035_WHISPER_HIT_ME_10", false, whisper, Game.GetHero());
            Game.Pause(3.0f);
        }
        Game.NewScriptFrame();
    }
}
static CImp imp, heroImp;
static void Run(CScript& s, int alive, int hit, int ab, int ability, int termAt, int termAfterHit = 0, bool empty = false)
{
    imp.AliveFrames = alive; imp.HitFrame = hit; imp.AbilityFrame = ab; imp.Ability = ability; imp.Frame = 0;
    memset(&s.Game, 0, sizeof(s.Game)); s.Game.W = &imp; s.Game.TermAfterHit = termAfterHit; s.Game.HealFrame = -1; s.TermAt = termAt; s.Checks = 0;
    CScriptThing w = { empty ? 0 : &imp }; s.CheckToSeeIfWhisperHit(w);
}
int main()
{
    g_hero.PImp = &heroImp; CScript s;
    Run(s, 10, -1, -1, 0, 0); CHECK(s.Game.Health == 0 && imp.Frame == 0);
    Run(s, 3, -1, -1, 0, 100); CHECK(s.Game.Health == 3 && imp.Frame == 3 && s.Game.Faction == 0);
    Run(s, 3, -1, -1, 0, 100, 0, true); CHECK(s.Game.Health == 0);
    Run(s, 5, 2, -1, 0, 100);
    CHECK(s.Game.Faction == 1 && s.Game.Conv == 1 && s.Game.Person == 1 && s.Game.Line == 1 && s.Game.LineOk && s.Game.Pauses == 1 && s.Game.PauseTime == 3.0f);
    Run(s, 5, -1, 1, 3, 100); CHECK(s.Game.Faction == 1 && s.Game.Line == 1);
    Run(s, 5, -1, 1, HERO_ABILITY_HEAL_LIFE_SPELL, 100); CHECK(s.Game.Faction == 0 && s.Game.Line == 0 && s.Game.Health == 5);
    Run(s, 5, 2, -1, 0, 100, 1); CHECK(s.Game.Faction == 0 && s.Game.Health == 3 && imp.Frame == 2);
    if (g_fail == 0) printf("00d9d650_TEST PASS\n");
    return g_fail;
}
