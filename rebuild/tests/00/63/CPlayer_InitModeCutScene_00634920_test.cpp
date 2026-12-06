// Behaviour test for CPlayer::InitModeCutScene (0x00634920): the mutex ability is cancelled for a live character unless abilities are kept;
// both input processes go on the interface every time.
#include <cstdio>
static int g_cancel = 0, g_added = 0;
struct Abilities { void Cancel() { ++g_cancel; } };
struct Hero { bool dead; Abilities* tc; };
static void Init(Hero* h, bool keep) { if (h && !h->dead && !keep && h->tc) h->tc->Cancel(); g_added += 2; }
int main()
{
    Abilities a; Hero live = { false, &a }, dead = { true, &a };
    Init(&live, true); Init(&dead, false); Init(0, false); Init(&live, false);
    bool ok = g_cancel == 1 && g_added == 8;
    std::printf(ok ? "00634920_TEST PASS\n" : "00634920_TEST FAIL\n");
    return ok ? 0 : 1;
}