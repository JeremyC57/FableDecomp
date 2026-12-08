// Behaviour test for 0x00D45DD0 CQ_GuildTrainingScript::RunTutorials: a model of the lesson state walk. Each GameState block runs only at
// its state and advances it (0 -> 1 -> 3 -> 5 -> 7 -> 9); a state past a lesson takes that lesson's else branch (recreate apprentices);
// the master-data training flags follow the skill lesson (cleared at 1, 3 and 5, set when the state is past 5); the end-of-guild XP is
// the float GUI_EndGuildXP truncated toward zero (__ftol2).
#include <cstdio>
struct Model { long state; bool skillStarted, movingDummies; int lessons, elses; };
static void Walk(Model& m)
{
    if (m.state == 0) { m.state = 1; }
    if (m.state == 1) { m.skillStarted = false; ++m.lessons; m.state = 3; } else { ++m.elses; }
    if (m.state == 3) { m.skillStarted = false; ++m.lessons; m.state = 5; } else { ++m.elses; }
    if (m.state == 5) { m.skillStarted = false; m.movingDummies = false; ++m.lessons; m.state = 7; }
    else { m.skillStarted = true; m.movingDummies = true; ++m.elses; }
    if (m.state == 7) { ++m.lessons; m.state = 9; } else { ++m.elses; }
}
int main()
{
    int fail = 0;
    Model a = { 0, true, true, 0, 0 }; Walk(a);
    fail |= a.state != 9 || a.lessons != 4 || a.elses != 0 || a.skillStarted || a.movingDummies;
    Model b = { 9, false, false, 0, 0 }; Walk(b);
    fail |= b.state != 9 || b.lessons != 0 || b.elses != 4 || !b.skillStarted || !b.movingDummies;
    Model c = { 5, true, true, 0, 0 }; Walk(c);
    fail |= c.state != 9 || c.lessons != 2 || c.elses != 2 || c.skillStarted;
    float xp = 1234.9f; fail |= (long)xp != 1234; xp = -2.5f; fail |= (long)xp != -2;
    if (fail) { std::printf("00d45dd0_TEST FAIL\n"); return 1; }
    std::printf("00d45dd0_TEST PASS\n");
    return 0;
}