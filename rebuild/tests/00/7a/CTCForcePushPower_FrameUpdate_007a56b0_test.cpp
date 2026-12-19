// Behaviour test for CTCForcePushPower::FrameUpdate (0x007A56B0): the body of the row transcribed onto small models (a caster with a
// cast counter, a theme/material dust lookup, the special-effects name table, a found-things list with per-thing flags), callees stubbed.
// Checks: the cast-delay countdown removes the component at zero and does nothing else; one cast per component (Casted latch); the
// spell level picks the LEVEL_n / LEVEL_n_PARTICLE pair; the wind dust only outside a containing volume, GENERIC_DUST_EFFECT when standing
// on a thing; the cast sound and noise; the per-thing filters (self, not pushable, untargetable, dead, friendly with IgnoreFriendlies);
// the hit event for every thing with entity events; creatures pushed along the unit direction (new or existing CTCForcePushed) with
// (radius - distance) + ExtraPush; damageable objects hit with ObjectDamage (or the data def's Damage) scaled by 1 - distance / radius,
// guaranteed unless mode 0xD is active.
#include <cstdio>
#include <cstring>
#include <cmath>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

struct V3 { float x, y, z; };
static V3 Sub(const V3& a, const V3& b) { V3 r = { a.x - b.x, a.y - b.y, a.z - b.z }; return r; }
static float Mag(const V3& v) { return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

struct Thing {
    V3 pos; bool pushable, hasTargeted, targetable, dead, enemy, hasEvents, hasMode, modeD, creature, damageable, hasPushed, standingOn;
    int events; int pushes; V3 pushDir; float pushDist; Thing* pushBy; int addTCs; int hits; float hitDamage; bool hitGuaranteed;
    bool hasDataDef; float dataDamage;
};

struct Def { float radius[4]; float extraPush, pushSpeed; float objectDamage[4]; };

struct World {
    bool hasTracker; bool trackerInside; long theme; long material; long windDust;
    const char* effectNames[8]; long effectIds[8]; int nEffects;
    long created[8]; int nCreated; int sounds; int noises; int removes;
    Thing* found[8]; int nFound;
    bool Effect(const char* name, long& id) { for (int i = 0; i < nEffects; ++i) if (!strcmp(effectNames[i], name)) { id = effectIds[i]; return true; } return false; }
};

struct ForcePushPower {
    Thing* parent; World* w; Def* def; long SpellLevel; bool Casted; long CurTimeDelayBetweenCastsFrames; bool IgnoreFriendlies; bool hasSfx;
    void FrameUpdate();
};

void ForcePushPower::FrameUpdate()
{
    if (Casted) {
        if (--CurTimeDelayBetweenCastsFrames == 0)
            ++w->removes;
        return;
    }
    Casted = true;
    long effect = 0;
    const char* effect_name = "LEVEL_1";
    const char* particle_name = "LEVEL_1_PARTICLE";
    long dust_effect = 0;
    if (w->hasTracker && !w->trackerInside) {
        if (w->theme > 0 && w->material)
            dust_effect = w->windDust;
    }
    switch (SpellLevel) {
    case 1: effect_name = "LEVEL_2"; particle_name = "LEVEL_2_PARTICLE"; break;
    case 2: effect_name = "LEVEL_3"; particle_name = "LEVEL_3_PARTICLE"; break;
    case 3: effect_name = "LEVEL_4"; particle_name = "LEVEL_4_PARTICLE"; break;
    }
    if (hasSfx) {
        if (w->Effect(effect_name, effect)) w->created[w->nCreated++] = effect;
        if (w->Effect(particle_name, effect)) w->created[w->nCreated++] = effect;
        if (parent->standingOn) w->Effect("GENERIC_DUST_EFFECT", dust_effect);
        if (dust_effect) w->created[w->nCreated++] = dust_effect;
    }
    ++w->sounds;
    ++w->noises;
    float radius = def->radius[SpellLevel];
    for (int i = 0; i < w->nFound; ++i) {
        Thing* thing = w->found[i];
        if (thing == parent) continue;
        if (!thing->pushable) continue;
        if (thing->hasTargeted && !thing->targetable) continue;
        if (thing->dead) continue;
        if (IgnoreFriendlies && !thing->enemy) continue;
        V3 direction = Sub(thing->pos, parent->pos);
        float m = Mag(direction); direction.x /= m; direction.y /= m; direction.z /= m;
        if (thing->hasEvents) ++thing->events;
        float distance = Mag(Sub(thing->pos, parent->pos));
        bool mode_active = thing->hasMode && thing->modeD;
        if (thing->creature && !mode_active) {
            if (!thing->hasPushed) { ++thing->addTCs; thing->hasPushed = true; }
            V3 d = { direction.x * def->pushSpeed, direction.y * def->pushSpeed, direction.z * def->pushSpeed };
            ++thing->pushes; thing->pushDir = d; thing->pushDist = (radius - distance) + def->extraPush; thing->pushBy = parent;
        } else if (thing->damageable) {
            float scale = 1.0f - distance / radius;
            bool guaranteed = !mode_active;
            float damage = def->objectDamage[SpellLevel];
            if (thing->hasDataDef) damage = thing->dataDamage;
            ++thing->hits; thing->hitDamage = damage * scale; thing->hitGuaranteed = guaranteed;
        }
    }
}

static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }

int main()
{
    Def def = { { 10.0f, 12.0f, 14.0f, 16.0f }, 2.0f, 5.0f, { 20.0f, 30.0f, 40.0f, 50.0f } };
    World w; memset(&w, 0, sizeof w);
    const char* names[] = { "LEVEL_1", "LEVEL_1_PARTICLE", "LEVEL_3", "LEVEL_3_PARTICLE", "GENERIC_DUST_EFFECT" };
    long ids[] = { 11, 12, 31, 32, 99 };
    for (int i = 0; i < 5; ++i) { w.effectNames[i] = names[i]; w.effectIds[i] = ids[i]; } w.nEffects = 5;
    Thing caster; memset(&caster, 0, sizeof caster);
    ForcePushPower p; p.parent = &caster; p.w = &w; p.def = &def; p.SpellLevel = 0; p.Casted = false; p.CurTimeDelayBetweenCastsFrames = 2;
    p.IgnoreFriendlies = false; p.hasSfx = true;
    // level 0: LEVEL_1 pair, no dust (no tracker), sound and noise once
    p.FrameUpdate(); CHECK(p.Casted); CHECK(w.nCreated == 2 && w.created[0] == 11 && w.created[1] == 12); CHECK(w.sounds == 1 && w.noises == 1);
    // the countdown: nothing else happens, removed when it reaches zero
    p.FrameUpdate(); CHECK(w.removes == 0); CHECK(w.sounds == 1); p.FrameUpdate(); CHECK(w.removes == 1); CHECK(w.nCreated == 2);
    // level 2 -> LEVEL_3 pair; wind dust outside a containing volume; GENERIC_DUST_EFFECT overrides when standing on a thing
    w.nCreated = 0; w.hasTracker = true; w.theme = 4; w.material = 7; w.windDust = 55; p.Casted = false; p.SpellLevel = 2;
    p.FrameUpdate(); CHECK(w.nCreated == 3 && w.created[0] == 31 && w.created[1] == 32 && w.created[2] == 55);
    w.nCreated = 0; caster.standingOn = true; p.Casted = false; p.FrameUpdate(); CHECK(w.nCreated == 3 && w.created[2] == 99);
    w.nCreated = 0; caster.standingOn = false; w.trackerInside = true; p.Casted = false; p.FrameUpdate(); CHECK(w.nCreated == 2);
    // level 3 has no names in the table: no level effects
    w.nCreated = 0; w.trackerInside = false; w.material = 0; p.Casted = false; p.SpellLevel = 3; p.FrameUpdate(); CHECK(w.nCreated == 0);
    // the found things
    Thing a, b, c, d, e, f, g; memset(&a, 0, sizeof a); b = c = d = e = f = g = a;
    a.pos.x = 3; a.pos.y = 4; a.pushable = true; a.creature = true; a.hasEvents = true;                     // pushed, new CTCForcePushed
    b.pos.x = 6; b.pushable = true; b.creature = true; b.hasPushed = true;                                     // pushed, existing
    c.pos.y = 8; c.pushable = true; c.damageable = true; c.hasEvents = true;                                    // object hit
    d.pos.x = 1; d.pushable = true; d.creature = true; d.damageable = true; d.hasMode = true; d.modeD = true; d.hasDataDef = true; d.dataDamage = 7.0f;  // mode 0xD: hit, not guaranteed
    e.pos.x = 2; e.pushable = false; e.creature = true;                                                         // not pushable
    f.pos.x = 2; f.pushable = true; f.creature = true; f.hasTargeted = true; f.targetable = false;              // untargetable
    g.pos.x = 2; g.pushable = true; g.creature = true; g.dead = true;                                           // dead
    Thing* list[] = { &caster, &a, &b, &c, &d, &e, &f, &g };
    for (int i = 0; i < 8; ++i) w.found[i] = list[i]; w.nFound = 8;
    p.Casted = false; p.SpellLevel = 1; p.FrameUpdate();
    CHECK(a.pushes == 1 && a.addTCs == 1 && a.events == 1); CHECK(Near(a.pushDir.x, 3.0f) && Near(a.pushDir.y, 4.0f)); CHECK(Near(a.pushDist, 12.0f - 5.0f + 2.0f)); CHECK(a.pushBy == &caster);
    CHECK(b.pushes == 1 && b.addTCs == 0); CHECK(Near(b.pushDist, 8.0f));
    CHECK(c.hits == 1 && c.pushes == 0 && c.events == 1); CHECK(Near(c.hitDamage, 30.0f * (1.0f - 8.0f / 12.0f))); CHECK(c.hitGuaranteed);
    CHECK(d.hits == 1 && d.pushes == 0); CHECK(Near(d.hitDamage, 7.0f * (1.0f - 1.0f / 12.0f))); CHECK(!d.hitGuaranteed);
    CHECK(e.pushes == 0 && f.pushes == 0 && g.pushes == 0); CHECK(caster.pushes == 0 && caster.hits == 0);
    // IgnoreFriendlies skips non-enemies
    a.pushes = 0; c.hits = 0; c.enemy = true; p.IgnoreFriendlies = true; p.Casted = false; p.FrameUpdate(); CHECK(a.pushes == 0); CHECK(c.hits == 1);
    if (fails == 0) printf("007a56b0_TEST PASS\n"); else printf("007a56b0_TEST FAIL\n");
    return fails;
}
