// Behaviour test for CSingingStone::Main (0x00ED3370): a frame-stepped model of the thread with the game stubbed. Checks: on a reload
// with the stone already in the play list it waits for hero-near AND on-screen before relighting (one effect, 1 above the stone); a
// stone not in the list is not relit; a strike by the hero (plain hit, or a special ability other than Heal Life) appends the stone,
// bumps the index, sings its note and adds an effect; a Heal Life hit, a repeated strike and a terminating thread do nothing more.
#include <cstdio>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; std::printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
struct Parent { long CurrentPlayListIndex; long YourPersonalPlayList[4]; int effects; float lastZ; };
struct Frame { bool near_, onScreen, hit, ability, heal, terminate; };
static Frame g_frames[16]; static int g_nf, g_f;
static int g_lines; static const char* g_lastLine;
static bool Term() { return g_f >= g_nf || g_frames[g_f].terminate; }
static void NewFrame() { ++g_f; }
static const char* const kNames[4] = { "TEXT_QST_060_NAME_A", "TEXT_QST_060_NAME_B", "TEXT_QST_060_NAME_C", "TEXT_QST_060_NAME_D" };
static void Run(Parent& p, long stone, float posZ)
{
    for (long i = 0; i < p.CurrentPlayListIndex; ++i) {
        if (p.YourPersonalPlayList[i] == stone) {
            if (Term()) return;
            while (!g_frames[g_f].near_ || !g_frames[g_f].onScreen) { NewFrame(); if (Term()) return; }
            if (Term()) return;
            p.effects++; p.lastZ = posZ + 1.0f;
        }
    }
    for (;;) {
        if (Term()) return;
        const Frame& fr = g_frames[g_f];
        if (fr.hit || (fr.ability && !fr.heal)) {
            if (Term()) return;
            bool already = false;
            for (long i = 0; i < p.CurrentPlayListIndex; ++i) if (p.YourPersonalPlayList[i] == stone) already = true;
            if (!already) {
                if (stone >= 0 && stone <= 3) { ++g_lines; g_lastLine = kNames[stone]; }
                p.YourPersonalPlayList[p.CurrentPlayListIndex] = stone; p.CurrentPlayListIndex++;
                p.effects++; p.lastZ = posZ + 1.0f;
            }
        }
        NewFrame();
    }
}
int main()
{
    Parent p = { 1, { 2, 0, 0, 0 }, 0, 0 };
    Frame a[] = { {0,0,0,0,0,0}, {1,0,0,0,0,0}, {1,1,0,0,0,0}, {0,0,0,0,0,0}, {0,0,0,0,0,1} };
    for (int i = 0; i < 5; ++i) g_frames[i] = a[i]; g_nf = 5; g_f = 0;
    Run(p, 2, 10.0f);
    CHECK(p.effects == 1 && p.lastZ == 11.0f && p.CurrentPlayListIndex == 1 && g_lines == 0);
    Parent q = { 1, { 2, 0, 0, 0 }, 0, 0 };
    Frame b[] = { {0,0,0,0,0,0}, {0,0,0,1,1,0}, {0,0,1,0,0,0}, {0,0,1,0,0,0}, {0,0,0,1,0,0}, {0,0,0,0,0,1} };
    for (int i = 0; i < 6; ++i) g_frames[i] = b[i]; g_nf = 6; g_f = 0;
    Run(q, 3, 0.0f);
    CHECK(q.effects == 1 && q.CurrentPlayListIndex == 2 && q.YourPersonalPlayList[1] == 3);
    CHECK(g_lines == 1 && g_lastLine == kNames[3]);
    Parent r = { 0, { 0, 0, 0, 0 }, 0, 0 };
    Frame c[] = { {0,0,0,1,0,0}, {0,0,0,0,0,1} };
    for (int i = 0; i < 2; ++i) g_frames[i] = c[i]; g_nf = 2; g_f = 0;
    Run(r, 0, 5.0f);
    CHECK(r.CurrentPlayListIndex == 1 && r.effects == 1 && g_lastLine == kNames[0] && r.lastZ == 6.0f);
    if (g_fail == 0) std::printf("00ed3370_TEST PASS\n");
    return g_fail != 0;
}
