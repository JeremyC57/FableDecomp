// Behaviour test for CTCWillEnflame::FrameUpdate (0x007A4660): the body of the row transcribed onto small models (a caster, a creature list
// and an object list with per-thing flags, the special-effects name table), callees stubbed.
// Checks: nothing before release; the release effect and rumble by spell level; creatures: the caster and not-willable ones skipped, the
// enemy test against the caster, or (Z-targetting a live target) against the target with the target itself always hit; each hit carries
// Damage[SpellLevel] (attribute 3) along the unit direction with no particle effect; live hit creatures get the hit event, a burnt effect
// (reset when present, added otherwise) and the EXPLODING effect; objects: every willable one hit, no enemy test; the mutex unlocked and
// the component removed.
#include <cstdio>
#include <cstring>
#include <cmath>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("FAIL %d: %s\n", __LINE__, #c); } } while (0)

struct V3 { float x, y, z; };
struct Thing {
    V3 pos; bool notWillable, alive, hasEvents, hasBurnt, enemyOfCaster, enemyOfTarget;
    int hits, events, burntResets, burntAdds; float hitDamage; int hitAttr; V3 hitDir, hitPoint; bool hitParticle;
};
struct Spell {
    bool Released; long SpellLevel; bool IsZTargetting; Thing* PTarget; Thing* caster;
    float Damage[4]; bool hasEffects; bool hasExploding;
    Thing* creatures[8]; int nCreatures; Thing* objects[8]; int nObjects;
    long created[32]; int nCreated; int rumbles[4]; int sounds; int unlocks; int removes;
    void Hit(Thing* t, float damage) {
        V3 d = { t->pos.x - caster->pos.x, t->pos.y - caster->pos.y, t->pos.z - caster->pos.z };
        float m = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z); d.x /= m; d.y /= m; d.z /= m;
        V3 p = { t->pos.x - d.x, t->pos.y - d.y, t->pos.z - d.z };
        ++t->hits; t->hitDamage = damage; t->hitAttr = 3; t->hitDir = d; t->hitPoint = p; t->hitParticle = false;
    }
    void FrameUpdate();
};

void Spell::FrameUpdate()
{
    if (!Released) return;
    ++sounds;
    created[nCreated++] = 100 + SpellLevel;   // ENFLAME_RING_RELEASE_LEVEL_n
    ++rumbles[SpellLevel];
    float damage = Damage[SpellLevel];
    for (int i = 0; i < nCreatures; ++i) {
        Thing* something = creatures[i];
        if (something == caster) continue;
        if (something->notWillable) continue;
        if (PTarget && PTarget->alive) {
            if (IsZTargetting) { if (PTarget != something && something->enemyOfTarget) continue; }
            else if (!something->enemyOfCaster) continue;
        } else if (!something->enemyOfCaster) continue;
        Hit(something, damage);
        if (something->alive) {
            if (something->hasEvents) ++something->events;
            if (something->hasBurnt) ++something->burntResets; else { ++something->burntAdds; something->hasBurnt = true; }
            if (hasEffects && hasExploding) created[nCreated++] = 7;
        }
    }
    for (int i = 0; i < nObjects; ++i) {
        Thing* something = objects[i];
        if (something->notWillable) continue;
        Hit(something, damage);
        if (something->alive) {
            if (something->hasEvents) ++something->events;
            if (hasEffects && hasExploding) created[nCreated++] = 7;
        }
    }
    ++unlocks; ++removes;
}

static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }

int main()
{
    Spell s; memset(&s, 0, sizeof s);
    Thing caster; memset(&caster, 0, sizeof caster); caster.alive = true;
    s.caster = &caster; s.Damage[0] = 5; s.Damage[1] = 10; s.Damage[2] = 15; s.Damage[3] = 20; s.hasEffects = true; s.hasExploding = true;
    s.FrameUpdate(); CHECK(s.sounds == 0 && s.nCreated == 0 && s.removes == 0);   // not released
    Thing a, b, c, t, o1, o2; memset(&a, 0, sizeof a); b = c = t = o1 = o2 = a;
    a.pos.x = 3; a.pos.y = 4; a.alive = true; a.enemyOfCaster = true; a.hasEvents = true;     // hit, burnt added
    b.pos.x = 2; b.alive = true; b.enemyOfCaster = false;                                    // friendly: skipped
    c.pos.y = 2; c.alive = true; c.enemyOfCaster = true; c.notWillable = true;               // not willable: skipped
    t.pos.x = 1; t.alive = true; t.hasBurnt = true; t.enemyOfCaster = true;                  // hit, burnt reset
    o1.pos.z = 2; o1.alive = true; o1.hasEvents = true;                                      // object hit
    o2.pos.z = 3; o2.notWillable = true;                                                     // object skipped
    Thing* cl[] = { &caster, &a, &b, &c, &t }; for (int i = 0; i < 5; ++i) s.creatures[i] = cl[i]; s.nCreatures = 5;
    s.objects[0] = &o1; s.objects[1] = &o2; s.nObjects = 2;
    s.Released = true; s.SpellLevel = 2; s.FrameUpdate();
    CHECK(s.sounds == 1 && s.created[0] == 102 && s.rumbles[2] == 1);
    CHECK(a.hits == 1 && Near(a.hitDamage, 15) && a.hitAttr == 3 && !a.hitParticle);
    CHECK(Near(a.hitDir.x, 0.6f) && Near(a.hitDir.y, 0.8f) && Near(a.hitPoint.x, 2.4f) && Near(a.hitPoint.y, 3.2f));
    CHECK(a.events == 1 && a.burntAdds == 1 && a.burntResets == 0);
    CHECK(b.hits == 0 && c.hits == 0 && caster.hits == 0);
    CHECK(t.hits == 1 && t.burntResets == 1 && t.burntAdds == 0);
    CHECK(o1.hits == 1 && o1.events == 1 && o2.hits == 0);
    CHECK(s.nCreated == 1 + 3);   // release + EXPLODING for a, t, o1
    CHECK(s.unlocks == 1 && s.removes == 1);
    // Z-targetting a live target: the target is hit; others hostile to the target are skipped, the rest hit
    memset(&a, 0, sizeof a); b = c = a; a.pos.x = 1; b.pos.x = 2; c.pos.x = 3; a.alive = b.alive = c.alive = true;
    b.enemyOfTarget = true; a.enemyOfTarget = true;
    s.creatures[0] = &a; s.creatures[1] = &b; s.creatures[2] = &c; s.nCreatures = 3; s.nObjects = 0;
    s.PTarget = &a; s.IsZTargetting = true; s.nCreated = 0; s.FrameUpdate();
    CHECK(a.hits == 1 && b.hits == 0 && c.hits == 1);
    // a dead target falls back to the caster's enemies
    a.hits = b.hits = c.hits = 0; a.alive = false; b.enemyOfCaster = true; s.FrameUpdate();
    CHECK(a.hits == 0 && b.hits == 1 && c.hits == 0);
    if (fails == 0) printf("007a4660_TEST PASS\n"); else printf("007a4660_TEST FAIL\n");
    return fails;
}
