// Behaviour test for CQ_HobbeCaveScript::CNymph::Main (0x00D93C30), one frame of her loop at a time: a hit by the hero (not the heal
// spell) or a second bandit hit turns her hostile for good (line, monster faction, health bar, NymphAngry); the first bandit hit earns one
// warning; the entrance cut-scene runs once when the hero is near and then, like every later talk while the boy is held, looks for a
// sacrifice among the followers (the bodyguard never counts; in the cut-scene the bandit wins, in a talk the first other follower)
// and asks; a yes releases the boy, marks the sacrifice (2) and, unless it is the bandit, teleports the follower away.
#include <cstdio>
#include <string>
#include <vector>

struct Nymph {
    bool attackWarning, angry, doneIntro, releaseBrat, heroFaction, info, bar; long banditHits, sacrificed, teleports;
    std::vector<std::string> said, followers; std::string chosen;
    Nymph() : attackWarning(false), angry(false), doneIntro(false), releaseBrat(false), heroFaction(true), info(true), bar(false),
        banditHits(0), sacrificed(0), teleports(0) { }
    void Anger(const char* line) { said.push_back(line); info = false; heroFaction = false; bar = true; angry = true; }
    bool Pick(bool cutscene)
    {
        bool found = false;
        for (unsigned long i = 0; i < followers.size(); ++i) {
            if (followers[i] == "BodyGuard") found = false;
            else if (cutscene) {
                if (followers[i] == "BanditSacrifice") { found = true; chosen = followers[i]; break; }
                else if (!found) { found = true; chosen = followers[i]; }
            } else { found = true; chosen = followers[i]; break; }
        }
        return found;
    }
    void Ask(bool yes)
    {
        if (yes) {
            said.push_back("ANSWERED_YES"); releaseBrat = true; info = false; sacrificed = 2;
            if (chosen != "BanditSacrifice") ++teleports;
        } else said.push_back("ANSWERED_NO");
    }
    // returns false once she is hostile (the real loop then only waits)
    bool Frame(bool hitByHero, bool healOnly, bool heroNear, bool talkedTo, bool yes)
    {
        if (angry) return false;
        if (hitByHero && !healOnly) { Anger("ON_HIT_10"); return false; }
        if (banditHits == 1 && !attackWarning) { said.push_back("ON_HIT_BANDIT_10"); attackWarning = true; }
        if (banditHits > 1) { Anger("ON_HIT_BANDIT_20"); return false; }
        if (!doneIntro && heroNear) {
            said.push_back("CS_HOBBECAVE_ENTRANCE");
            if (!releaseBrat && Pick(true)) Ask(yes);
            doneIntro = true;
        }
        if (talkedTo) {
            if (!releaseBrat) { bool found = Pick(false); said.push_back("WANTS_SACRIFICE"); if (found) Ask(yes); }
            else said.push_back("ALREADY_REPLACED_10");
        }
        return true;
    }
};

int main()
{
    bool ok = true;
    Nymph a; ok = ok && a.Frame(true, true, false, false, false) && !a.angry;            // the heal spell does not anger her
    ok = ok && !a.Frame(true, false, false, false, false) && a.angry && a.said.back() == "ON_HIT_10" && !a.heroFaction && a.bar && !a.info;
    ok = ok && !a.Frame(false, false, true, true, true) && a.said.size() == 1;           // hostile for good
    Nymph b; b.banditHits = 1; b.Frame(false, false, false, false, false); b.Frame(false, false, false, false, false);
    ok = ok && b.said.size() == 1 && b.said.back() == "ON_HIT_BANDIT_10" && b.attackWarning && !b.angry;
    b.banditHits = 2; ok = ok && !b.Frame(false, false, false, false, false) && b.angry && b.said.back() == "ON_HIT_BANDIT_20";
    Nymph c; c.followers.push_back("BodyGuard"); c.followers.push_back("Trader"); c.followers.push_back("BanditSacrifice");
    c.Frame(false, false, true, false, true);                                             // cut-scene: the bandit wins, no teleport
    ok = ok && c.doneIntro && c.chosen == "BanditSacrifice" && c.releaseBrat && c.sacrificed == 2 && c.teleports == 0 && c.said.back() == "ANSWERED_YES";
    c.Frame(false, false, true, true, true); ok = ok && c.said.back() == "ALREADY_REPLACED_10" && c.said.size() == 3;
    Nymph d; d.followers.push_back("BodyGuard"); d.Frame(false, false, true, false, true);
    ok = ok && d.doneIntro && !d.releaseBrat && d.said.size() == 1;                       // only the bodyguard: no question
    d.followers.push_back("Trader"); d.followers.push_back("BanditSacrifice"); d.Frame(false, false, false, true, false);
    ok = ok && d.chosen == "Trader" && d.said.back() == "ANSWERED_NO" && !d.releaseBrat; // a talk takes the first non-bodyguard
    d.Frame(false, false, false, true, true); ok = ok && d.releaseBrat && d.teleports == 1 && d.sacrificed == 2;
    Nymph e; e.followers.push_back("Trader"); e.followers.push_back("BodyGuard"); e.Frame(false, false, true, false, true);
    ok = ok && !e.releaseBrat;                                                            // a later bodyguard clears the cut-scene pick
    std::printf(ok ? "00d93c30_TEST PASS\n" : "00d93c30_TEST FAIL\n");
    return ok ? 0 : 1;
}
