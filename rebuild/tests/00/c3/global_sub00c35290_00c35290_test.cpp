// Test for 0x00C35290 CVirtualPlayer::SetPitch (C32X port of the Codex test).
// FABLE_TEST_LINK_SUBJECT: the row is linked, not compiled here; SetPitch is declared by the shared libpk/CVirtualPlayer.h and called
// qualified on a raw buffer laid out as the header (no constructor, so no vtable is needed). The row reads the real kernel32
// GetTickCount through its import twice: the state is checked against Codex's playback model for every possible first reading
// between the clock read just before the call and the reading the row stores in LastTick (normally one value), so the test is
// deterministic without faking the import. Checks: the advanced phase / position / loops, LastTick = the second reading, and
// PlaybackRate = pitch * BaseRate.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WIN32_TICK_COUNT_PASS32
#include "engine/Win32Types.h"
#include "libpk/CVirtualPlayer.h"
#include <stdio.h>
#include <string.h>

struct PositionModel {
    unsigned long segment, offset, lengths[3];
    long repeats;
    void crossBoundary()
    {
        offset = 0;
        if (segment == 1 && repeats != 0) {
            if (repeats > 0) --repeats;
        } else {
            ++segment;
        }
    }
    void play(unsigned long count)
    {
        while (count && segment < 3) {
            if (offset == lengths[segment]) { crossBoundary(); continue; }
            ++offset;
            --count;
            if (offset == lengths[segment]) crossBoundary();
        }
    }
};

static unsigned char storage[sizeof(CVirtualPlayer)];
static unsigned long checks, widened;

static int run(unsigned int seed)
{
    CVirtualPlayer* player = reinterpret_cast<CVirtualPlayer*>(storage);
    memset(storage, 0x5a, sizeof(storage));
    PositionModel start;
    start.lengths[0] = seed % 7;
    start.lengths[1] = 1 + ((seed >> 2) % 11);
    start.lengths[2] = (seed >> 4) % 13;
    start.segment = (seed >> 3) % 5;
    start.offset = start.segment < 3 ? (seed >> 5) % (start.lengths[start.segment] + 1) : 0;
    start.repeats = (int)(seed % 5) - 1;
    const unsigned long elapsed = (seed * 37) % 113;
    const unsigned long rate = (seed >> 4) % 5;
    const float pitch = (float)(seed % 7) * 0.25f;
    player->BaseRate = 125.0f;
    player->PlaybackRate = (float)(rate * 1000);
    player->LoopsRemaining = start.repeats;
    player->Position = start.offset;
    player->Phase = start.segment;
    player->IntroLength = start.lengths[0];
    player->LoopLength = start.lengths[1];
    player->TailLength = start.lengths[2];
    const unsigned long before = GetTickCount();
    player->LastTick = before - elapsed;
    player->CVirtualPlayer::SetPitch(pitch);
    const unsigned long after = player->LastTick;
    ++checks;
    if (after - before > 1000) return 1;                       // the stored reading is the clock, after `before`
    ++checks;
    if (player->PlaybackRate != pitch * player->BaseRate) return 2;
    if (after != before) ++widened;
    for (unsigned long first = before; ; ++first) {            // the row's first reading lies in [before, after]
        PositionModel model = start;
        model.play((elapsed + (first - before)) * rate);
        if (player->Phase == model.segment && player->Position == model.offset && (unsigned long)player->LoopsRemaining == (unsigned long)model.repeats) {
            ++checks;
            return 0;
        }
        if (first == after) return 3;
    }
}
int main()
{
    for (unsigned int seed = 0; seed < 8192; ++seed) {
        const int error = run(seed);
        if (error) { printf("seed %u, check %d\n", seed, error); return error; }
    }
    printf("8192 playback paths, %lu checks, %lu with a clock step during the call\n00c35290_TEST PASS\n", checks, widened);
    return 0;
}