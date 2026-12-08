// Behaviour test for 0x0040A7F0 CUserProfileManager::ApplyVideoValues: the engine video options are built from the new-profile or the
// live values (aspect 0 / 4:3 / 16:9 / other -> 0x0, qualities through the 0/1/2/3 thresholds, bits / resolution of the chosen mode, the
// enumerated mode of that size and depth whose refresh is closest to the chosen refresh option (ties keep the earlier), the chosen
// anti-aliasing mode, vertical sync); the live values are applied when the game exists; on rejection the in-game menu is told, or
// (menu closed) the live values reset to their defaults, re-applied and saved; on acceptance an open menu is told when asked to.
// Self-contained model of the row's logic.
#include <cstdio>
#include <cstdlib>

struct Mode { long x, y, bpp, refresh; };
struct Options { long x, y; float ax, ay; long bpp, refresh; bool vsync; int mesh, tex, shadow, fx; long aa; };
static const long refreshOptions[4] = { 60, 75, 85, 100 };
static Mode profileModes[3] = { { 1024, 768, 32, 60 }, { 1280, 1024, 32, 60 }, { 1600, 1200, 16, 85 } };
static Mode enumModes[5] = { { 1024, 768, 32, 60 }, { 1024, 768, 32, 72 }, { 1024, 768, 16, 75 }, { 1024, 768, 32, 70 }, { 1280, 1024, 32, 100 } };
static long aaModes[3] = { 0, 2, 4 };

static int Quality(float v) { int q = 0; if (v >= 0.0f) q = 0; if (v >= 1.0f) q = 1; if (v >= 2.0f) q = 2; if (v >= 3.0f) q = 3; return q; }

struct Profile { int aspect; int res; int refresh; float mesh, tex, shadow, fx; int aa; bool vsync; };
static Options last; static int applies, saves, menuRejected, menuChanged;
static bool gameExists, engineAccepts, menuOpen, heroAlive, dialogOnChange, accepted;

static Options Build(const Profile& p)
{
    Options o; o.x = o.y = 0; o.ax = 4.0f; o.ay = 3.0f; o.bpp = 0; o.refresh = 0; o.vsync = true; o.aa = 0;
    switch (p.aspect) { case 0: o.ax = 0; o.ay = 0; break; case 1: o.ax = 4; o.ay = 3; break; case 2: o.ax = 16; o.ay = 9; break; default: o.ax = 0; o.ay = 0; }
    o.mesh = Quality(p.mesh); o.tex = Quality(p.tex); o.shadow = Quality(p.shadow); o.fx = Quality(p.fx);
    o.bpp = profileModes[p.res].bpp; o.x = profileModes[p.res].x; o.y = profileModes[p.res].y;
    long rr = profileModes[p.res].refresh;
    for (int i = 0; i < 5; ++i) {
        const Mode m = enumModes[i];
        if (m.x == o.x && m.y == o.y && m.bpp == o.bpp)
            if (labs(refreshOptions[p.refresh] - m.refresh) < labs(refreshOptions[p.refresh] - rr)) rr = m.refresh;
    }
    o.refresh = rr; o.aa = aaModes[p.aa]; o.vsync = p.vsync;
    return o;
}

static void Apply(bool useNew, const Profile& np, Profile& live)
{
    if (useNew) { Options o = Build(np); if (gameExists) { last = o; applies++; } return; }
    Options o = Build(live);
    if (!gameExists) return;
    last = o; applies++;
    if (!engineAccepts) {
        accepted = false;
        if (heroAlive) {
            if (menuOpen) menuRejected++;
            else {
                Profile d = { 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, true }; live = d;
                last = Build(live); applies++; saves++;
            }
        }
    } else {
        accepted = true;
        if (dialogOnChange && heroAlive && menuOpen) menuChanged++;
    }
}

static int fails;
static void check(bool c, const char* w) { if (!c) { std::printf("FAIL %s\n", w); fails++; } }

int main()
{
    Profile np = { 2, 0, 1, 0.5f, 1.0f, 2.5f, 3.0f, 2, false };
    gameExists = true;
    Profile live = np;
    Apply(true, np, live);
    check(applies == 1 && last.ax == 16 && last.ay == 9 && last.mesh == 0 && last.tex == 1 && last.shadow == 2 && last.fx == 3, "new profile aspect / qualities");
    check(last.x == 1024 && last.bpp == 32 && last.refresh == 72 && last.aa == 4 && !last.vsync, "closest 32-bit refresh to 75 is 72");
    np.refresh = 0; Apply(true, np, live); check(last.refresh == 60, "refresh option 60 keeps 60 (ties keep earlier)");
    np.aspect = 7; Apply(true, np, live); check(last.ax == 0 && last.ay == 0, "unknown aspect is 0x0");
    gameExists = false; applies = 0; Apply(true, np, live); check(applies == 0, "no game, nothing applied");
    gameExists = true; engineAccepts = false; heroAlive = true; menuOpen = true;
    live.res = 1; Apply(false, np, live); check(menuRejected == 1 && !accepted && saves == 0, "rejected with menu open tells the menu");
    menuOpen = false; applies = 0; Apply(false, np, live);
    check(saves == 1 && applies == 2 && live.res == 0 && live.vsync && last.ax == 0 && last.mesh == 0 && last.refresh == 60, "rejected, menu closed: defaults applied and saved");
    engineAccepts = true; dialogOnChange = true; menuOpen = true; Apply(false, np, live);
    check(accepted && menuChanged == 1, "accepted with dialog flag tells an open menu");
    if (fails) { std::printf("0040a7f0_TEST FAIL (%d)\n", fails); return 1; }
    std::printf("0040a7f0_TEST PASS\n");
    return 0;
}