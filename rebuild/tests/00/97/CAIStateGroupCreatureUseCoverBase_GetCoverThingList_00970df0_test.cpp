// Behaviour test for 0x00970DF0 CAIStateGroup_CreatureUseCoverBase::GetCoverThingList: with a dead or missing target nothing is
// searched; with a live target the search box is the creature's XY +-15 (truncated to integers), and a thing is collected when it can
// be used as cover and lies on the far side of the target's position along (creature - target).
// Self-contained model of the row's logic.
#include <cstdio>
#include <vector>
struct Vec3 { float X, Y, Z; };
struct Thing { Vec3 pos; bool cover; bool dead; };
struct BoxI { long MinX, MinY, MaxX, MaxY; };
static int searches;
static BoxI last_box;
static bool CanBeUsedAsCover(const Thing& t) { return t.cover; }
static bool MakesLine(const Vec3& pos, const Vec3& line, const Thing& t)
{
    Vec3 d; d.X = t.pos.X - pos.X; d.Y = t.pos.Y - pos.Y; d.Z = t.pos.Z - pos.Z;
    return d.X * line.X + d.Y * line.Y + d.Z * line.Z > 0.0f;
}
static void Search(const BoxI& box, const Vec3& pos, const Vec3& line, std::vector<Thing*>& world, std::vector<Thing*>& out)
{
    ++searches; last_box = box;
    for (size_t i = 0; i < world.size(); ++i) {
        Thing& t = *world[i];
        if ((long)t.pos.X < box.MinX || (long)t.pos.X > box.MaxX || (long)t.pos.Y < box.MinY || (long)t.pos.Y > box.MaxY) continue;
        if (CanBeUsedAsCover(t) && MakesLine(pos, line, t)) out.push_back(&t);
    }
}
static void GetCoverThingList(const Thing& creature, const Thing* target, std::vector<Thing*>& world, std::vector<Thing*>& things)
{
    if (!(target != 0 && !target->dead)) return;
    float cx = creature.pos.X, cy = creature.pos.Y;
    BoxI box; box.MinX = (long)(cx - 15.0f); box.MinY = (long)(cy - 15.0f); box.MaxX = (long)(cx + 15.0f); box.MaxY = (long)(cy + 15.0f);
    Vec3 away; away.X = creature.pos.X - target->pos.X; away.Y = creature.pos.Y - target->pos.Y; away.Z = creature.pos.Z - target->pos.Z;
    Search(box, target->pos, away, world, things);
}
static int fails;
static void check(bool c, const char* what) { if (!c) { ++fails; std::printf("FAIL %s\n", what); } }
int main()
{
    Thing creature = { { 10.0f, 20.0f, 0.0f }, false, false };
    Thing target = { { 0.0f, 20.0f, 0.0f }, false, false };
    Thing a = { { 15.0f, 20.0f, 0.0f }, true, false };    // behind the creature, cover -> kept
    Thing b = { { -5.0f, 20.0f, 0.0f }, true, false };    // on the target's near side -> dropped
    Thing c = { { 14.0f, 21.0f, 0.0f }, false, false };   // not cover -> dropped
    Thing d = { { 40.0f, 20.0f, 0.0f }, true, false };    // outside the +-15 box -> dropped
    std::vector<Thing*> world; world.push_back(&a); world.push_back(&b); world.push_back(&c); world.push_back(&d);
    std::vector<Thing*> out;
    GetCoverThingList(creature, &target, world, out);
    check(searches == 1, "one search");
    check(last_box.MinX == -5 && last_box.MinY == 5 && last_box.MaxX == 25 && last_box.MaxY == 35, "box +-15");
    check(out.size() == 1 && out[0] == &a, "only a");
    target.dead = true; out.clear();
    GetCoverThingList(creature, &target, world, out);
    check(searches == 1 && out.empty(), "dead target");
    GetCoverThingList(creature, 0, world, out);
    check(searches == 1 && out.empty(), "no target");
    if (fails) { std::printf("00970df0_TEST FAIL %d\n", fails); return 1; }
    std::printf("00970df0_TEST PASS\n");
    return 0;
}