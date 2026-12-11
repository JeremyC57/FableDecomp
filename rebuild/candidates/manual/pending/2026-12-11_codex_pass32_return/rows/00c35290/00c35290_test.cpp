#ifdef FABLE_TEST_LINK_SUBJECT
#include "libpk/CVirtualPlayer.h"
#else
#include "00c35290.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>

static unsigned long clockValues[4], clockIndex;
static unsigned long __stdcall fixtureTick() {
    if (clockIndex >= 4) abort();
    return clockValues[clockIndex++];
}
extern "C" {
    unsigned long (__stdcall *FixtureTickImport)() = fixtureTick;
}

struct PositionModel {
    unsigned long segment, offset, lengths[3];
    long repeats;

    void crossBoundary() {
        offset = 0;
        if (segment == 1 && repeats != 0) {
            if (repeats > 0) --repeats;
        } else {
            ++segment;
        }
    }
    void play(unsigned long count) {
        while (count && segment < 3) {
            if (offset == lengths[segment]) {
                crossBoundary();
                continue;
            }
            ++offset;
            --count;
            if (offset == lengths[segment]) crossBoundary();
        }
    }
};

static int run(unsigned int seed) {
    CVirtualPlayer player;
    PositionModel model;
    model.lengths[0] = seed % 7;
    model.lengths[1] = 1 + ((seed >> 2) % 11);
    model.lengths[2] = (seed >> 4) % 13;
    model.segment = (seed >> 3) % 5;
    model.offset = model.segment < 3 ? (seed >> 5) % (model.lengths[model.segment]+1) : 0;
    model.repeats = (int)(seed % 5)-1;
    const unsigned long elapsed = (seed * 37) % 113;
    const unsigned long previous = seed & 1 ? 0xFFFFFFF0ul : 4000+seed;
    const unsigned long rate = (seed >> 4) % 5;
    player.BaseRate = 125.0f;
    player.PlaybackRate = (float)(rate*1000);
    player.LastTick = previous;
    player.LoopsRemaining = model.repeats;
    player.Position = model.offset;
    player.Phase = model.segment;
    player.IntroLength = model.lengths[0];
    player.LoopLength = model.lengths[1];
    player.TailLength = model.lengths[2];

    clockValues[0] = previous + elapsed;
    clockValues[1] = clockValues[0] + ((seed >> 2) % 4);
    clockValues[2] = clockValues[3] = clockValues[1];
    clockIndex = 0;
    const float pitch = (float)(seed % 7) * 0.25f;
    model.play(elapsed * rate);
    player.SetPitch(pitch);
    if (clockIndex != 2 || player.LastTick != clockValues[1]) return 1;
    if (player.Phase != model.segment || player.Position != model.offset ||
        player.LoopsRemaining != model.repeats || player.PlaybackRate != pitch * player.BaseRate) return 2;

    SSamplePlaybackPosition out;
    player.GetPosition(0, &out);
    if (clockIndex != 4 || player.LastTick != clockValues[3] || player.PlaybackRate != player.BaseRate) return 3;
    unsigned long absolute = model.offset;
    for (unsigned int i = 0; i < model.segment && i < 3; ++i) absolute += model.lengths[i];
    float expected = model.segment >= 3 ? 1.0f : (float)absolute / (float)(player.IntroLength+player.LoopLength+player.TailLength);
    if (out.Fraction != expected || out.LoopsRemaining != (model.segment < 2 ? model.repeats : 0)) return 4;
    player.SetGain(0, 1.25f);
    player.SetDistance(10.0f);
    player.SetRecord(0);
    if (player.Phase != model.segment || player.Position != model.offset || player.LoopsRemaining != model.repeats) return 5;
    player.Release();
    if (player.LoopsRemaining || player.Phase != model.segment) return 6;
    player.Update();
    if (player.Phase != CVirtualPlayer::Finished || player.LoopsRemaining || player.Position != model.offset) return 7;
    return 0;
}
int main() {
    for (unsigned int seed = 0; seed < 8192; ++seed) {
        int error = run(seed);
        if (error) { printf("seed %u, check %d\n", seed, error); return error; }
    }
    puts("00c35290_TEST PASS 8192 playback paths and 32768 clock reads");
    return 0;
}
