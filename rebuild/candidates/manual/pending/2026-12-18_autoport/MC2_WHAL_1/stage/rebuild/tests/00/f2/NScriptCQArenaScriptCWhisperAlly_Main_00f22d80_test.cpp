// Behaviour test for CQ_ArenaScript::CWhisperAlly::Main (0x00F22D80), the decisions of her three phases as plain state:
// the ally phase (a hero hit that is not only the heal spell heals her 10000 and re-allies; target choice per round, round 7 prefers the
// summoned creature; chatter on the ten second timer: winning under 10 enemy health, been hit by someone other than the hero, hit),
// the final battle down to a quarter of her health (quarter and half lines once each, only while the timer is at most 5), and the
// pleading (first to fourth plead in order, then the fifth and back to the fourth; a hero hit ends it with 10000 gold).
#include <cstdio>
#include <string>
#include <vector>

struct Whisper {
    std::vector<std::string> said; long timer, health, maxHealth, yield, plead, gold; bool saidQuarter, saidHalf, attackingArenaEnemy, killed;
    std::string target;
    Whisper() : timer(0), health(1000), maxHealth(1000), yield(250), plead(0), gold(0), saidQuarter(false), saidHalf(false),
        attackingArenaEnemy(true), killed(false) { }
    static bool HitByHero(bool hit, bool anyAbility, bool healAbility) { return hit || (anyAbility && !healAbility); }
    void Chatter(float enemyHealth, bool hitByAnyone, bool hitByHero, bool hitEnemy)
    {
        if (timer > 0) return;
        if (enemyHealth < 10.0f) { said.push_back("WINNING"); timer = 10; }
        else if (hitByAnyone && !hitByHero) { said.push_back("BEEN_HIT"); timer = 10; }
        else if (hitEnemy) { said.push_back("HIT"); timer = 10; }
    }
    // one frame of a wave; alive flags say what GetNearestWithScriptName would find
    void Wave(long round, bool enemyDead, bool summonedAlive, bool arenaAlive, float enemyHealth, bool hitByAnyone, bool hitEnemy)
    {
        if (round == 7) {
            if (attackingArenaEnemy) {
                if (summonedAlive) { target = "SUMMONED_CREATURE"; attackingArenaEnemy = false; }
                else Chatter(enemyHealth, hitByAnyone, false, hitEnemy);
            } else if (enemyDead) {
                if (summonedAlive) { target = "SUMMONED_CREATURE"; attackingArenaEnemy = false; }
                else if (arenaAlive) { target = "ArenaEnemy"; attackingArenaEnemy = true; }
            } else Chatter(enemyHealth, hitByAnyone, false, hitEnemy);
        } else if (enemyDead) {
            if (arenaAlive) target = "ArenaEnemy"; else if (summonedAlive) target = "SUMMONED_CREATURE";
        } else Chatter(enemyHealth, hitByAnyone, false, hitEnemy);
    }
    // one frame of the final battle; false once she is down to the yield health
    bool Battle(bool hitByAnyone, bool hitEnemy)
    {
        if (!(health > yield)) return false;
        if (health < maxHealth * 3 / 4 && !saidQuarter && timer <= 5) { said.push_back("QUARTER"); saidQuarter = true; timer = 13; }
        if (health < maxHealth / 2 && !saidHalf && timer <= 5) { said.push_back("HALF"); saidHalf = true; timer = 13; }
        if (timer <= 5) {
            if (hitByAnyone) { said.push_back("BEEN_HIT"); timer = 15; }
            else if (hitEnemy) { said.push_back("HIT"); timer = 15; }
        } else if (timer <= 0) { said.push_back("FIGHTING_HERO"); timer = 15; }
        return true;
    }
    void Plead(bool hitByHero)
    {
        static const char* const lines[5] = { "FIRST_PLEAD", "SECOND_PLEAD", "THIRD_PLEAD", "FOURTH_PLEAD", "FIFTH_PLEAD" };
        if (timer <= 0) {
            if (plead >= 0 && plead <= 4) { said.push_back(lines[plead]); if (plead == 4) plead = 3; else ++plead; }
            timer = 10;
        }
        if (hitByHero) { if (health > 0) said.push_back("FINAL_LINE"); gold += 10000; killed = true; }
    }
};

int main()
{
    bool ok = true;
    ok = ok && Whisper::HitByHero(true, false, false) && Whisper::HitByHero(false, true, false) && !Whisper::HitByHero(false, true, true)
        && !Whisper::HitByHero(false, false, false);
    Whisper a; a.Wave(7, false, true, true, 50.0f, false, false);
    ok = ok && a.target == "SUMMONED_CREATURE" && !a.attackingArenaEnemy;                 // round 7: the summoned creature first
    a.Wave(7, true, false, true, 50.0f, false, false); ok = ok && a.target == "ArenaEnemy" && a.attackingArenaEnemy;
    a.Wave(7, false, false, true, 5.0f, true, true); ok = ok && a.said.back() == "WINNING" && a.timer == 10;
    a.Wave(7, false, false, true, 5.0f, true, true); ok = ok && a.said.size() == 1;       // the timer holds the chatter back
    a.timer = 0; a.Wave(3, false, false, true, 50.0f, true, true); ok = ok && a.said.back() == "BEEN_HIT";
    a.timer = 0; a.Wave(3, false, false, true, 50.0f, false, true); ok = ok && a.said.back() == "HIT";
    a.timer = 0; a.Wave(3, true, true, false, 50.0f, false, false); ok = ok && a.target == "SUMMONED_CREATURE" && a.said.size() == 3;
    Whisper b; b.health = 700; ok = ok && b.Battle(false, false) && b.said.back() == "QUARTER" && b.timer == 13 && b.saidQuarter;
    b.health = 400; ok = ok && b.Battle(true, false) && b.said.size() == 1;               // timer above 5: nothing more yet
    b.timer = 5; ok = ok && b.Battle(false, false) && b.said.back() == "HALF" && b.saidHalf && b.said.size() == 2;
    b.timer = 0; ok = ok && b.Battle(true, true) && b.said.back() == "BEEN_HIT" && b.timer == 15;
    b.timer = 0; ok = ok && b.Battle(false, true) && b.said.back() == "HIT";
    b.timer = 0; ok = ok && b.Battle(false, false) && b.said.size() == 4;                 // the fighting line sits behind timer > 5: never said
    b.health = 250; ok = ok && !b.Battle(false, false);
    Whisper c; const char* want[7] = { "FIRST_PLEAD", "SECOND_PLEAD", "THIRD_PLEAD", "FOURTH_PLEAD", "FIFTH_PLEAD", "FOURTH_PLEAD", "FIFTH_PLEAD" };
    for (int i = 0; i < 7; ++i) { c.timer = 0; c.Plead(false); ok = ok && c.said.back() == want[i] && c.timer == 10 && !c.killed; }
    c.Plead(true); ok = ok && c.said.back() == "FINAL_LINE" && c.gold == 10000 && c.killed && c.said.size() == 8;
    std::printf(ok ? "00f22d80_TEST PASS\n" : "00f22d80_TEST FAIL\n");
    return ok ? 0 : 1;
}
