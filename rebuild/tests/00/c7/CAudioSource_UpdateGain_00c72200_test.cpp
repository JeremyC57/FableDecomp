// Behaviour test for 0x00C72200 CAudioSource::UpdateGain: a null fade sets gain 1 only on restart (true) and never touches the
// flags; with a fade the state bits (Flags & 0x5e) step wait(0) -> attack(2) -> hold(4) -> decay(8) -> sustain(0x10); in sustain a
// gain below 1/32768 becomes 0 and bit 0x20 is cleared (the 0x40 it sets is masked off again by the state store); the attack/decay
// steps report a change, the fade-out step does not.
// Self-contained model of the row's logic with the landed callee semantics.
#include <cstdio>
#include <cmath>
static long long g_AudioClockRate = 1000;
struct CFadeParams { float Time, AttackTime, HoldTime, DecayTime, SustainLevel, Target; };
struct Src {
    unsigned long Flags; float FadeGain, FadeRate; long long FadeEndTime, FadeTicks;
    void StartLinearFade(long long now, float d) {
        FadeTicks = (long long)(g_AudioClockRate * d); float len = (float)FadeTicks;
        if (len != 0.0f) { FadeRate = 1.0f / len; FadeEndTime = (long long)((1.0f - FadeGain) / FadeRate) + now; }
        else { FadeRate = 1.0f; FadeEndTime = now; }
    }
    void StartExponentialFade(long long now, float d) {
        FadeTicks = (long long)(g_AudioClockRate * d); float len = (float)FadeTicks;
        FadeRate = len != 0.0f ? -((float)log(32768.0) / len) : 1.0f;
        FadeEndTime = FadeTicks + now;
    }
    bool UpdateGain(const CFadeParams* fade, bool restart, long long now) {
        bool changed = false;
        if (!fade) { if (restart) { FadeGain = 1.0f; changed = true; } return changed; }
        unsigned long state = Flags & 0x5e;
        switch (state) {
        case 0: if (now < FadeEndTime) break; state = 2; StartLinearFade(now, fade->AttackTime);
        case 2:
            if (restart) StartLinearFade(now, fade->AttackTime);
            if (now >= FadeEndTime) { FadeGain = 1.0f; FadeEndTime = now + (long long)(g_AudioClockRate * fade->HoldTime); state = 4; }
            else FadeGain = 1.0f - (FadeEndTime - now) * FadeRate;
            changed = true; break;
        case 4: if (now < FadeEndTime) break; StartExponentialFade(now, fade->DecayTime); state = 8;
        case 8:
            if (restart) { StartExponentialFade(now, fade->Time); FadeEndTime = now + (long long)((FadeTicks - log(FadeGain)) / FadeRate); }
            if (fade->SustainLevel + 3.0517578e-05f > FadeGain) { FadeGain = fade->SustainLevel; state = 0x10; }
            else FadeGain = (float)exp((double)((FadeTicks - FadeEndTime + now) * FadeRate));
            changed = true; break;
        case 0x10:
            if (restart && FadeGain != fade->SustainLevel) { FadeGain = fade->SustainLevel; changed = true; }
        case 0x20:
            if (restart) { StartExponentialFade(now, fade->Time); FadeEndTime = now + (long long)((FadeTicks - log(FadeGain)) / FadeRate); }
            if (FadeGain < 3.0517578e-05f) { FadeGain = 0.0f; Flags = (Flags & ~0x20) | 0x40; }
            else FadeGain = (float)exp((double)((FadeTicks - FadeEndTime + now) * FadeRate));
            break;
        }
        Flags = (Flags & ~0x5e) | state;
        return changed;
    }
};
static int fails;
static void check(bool c, const char* what) { if (!c) { ++fails; printf("FAIL %s\n", what); } }
int main()
{
    CFadeParams f = { 1.0f, 0.5f, 2.0f, 1.0f, 0.25f, 0.0f };
    Src s = { 0x81, 0.3f, 0.0f, 100, 0 };
    check(!s.UpdateGain(0, false, 0) && s.FadeGain == 0.3f && s.Flags == 0x81, "null no restart");
    check(s.UpdateGain(0, true, 0) && s.FadeGain == 1.0f && s.Flags == 0x81, "null restart");
    s.FadeGain = 0.0f;
    check(!s.UpdateGain(&f, false, 50) && s.Flags == 0x81, "wait before end time");
    check(s.UpdateGain(&f, false, 100) && (s.Flags & 0x5e) == 2 && s.FadeEndTime >= 599 && s.FadeEndTime <= 600 && fabs(s.FadeGain) < 1e-2f, "attack starts");
    check(s.UpdateGain(&f, false, 350) && fabs(s.FadeGain - 0.5f) < 1e-2f && (s.Flags & 0x5e) == 2, "attack ramps");
    check(s.UpdateGain(&f, false, 600) && s.FadeGain == 1.0f && (s.Flags & 0x5e) == 4 && s.FadeEndTime == 2600, "hold");
    check(!s.UpdateGain(&f, false, 2000) && (s.Flags & 0x5e) == 4, "hold waits");
    check(s.UpdateGain(&f, false, 2600) && (s.Flags & 0x5e) == 8 && s.FadeGain == 1.0f, "decay starts");
    check(s.UpdateGain(&f, false, 3600) && (s.Flags & 0x5e) == 8 && s.FadeGain < 1e-4f, "decay falls");
    check(s.UpdateGain(&f, false, 3650) && (s.Flags & 0x5e) == 0x10 && s.FadeGain == 0.25f, "sustain reached");
    check(!s.UpdateGain(&f, true, 3700) && (s.Flags & 0x5e) == 0x10 && s.FadeTicks == 1000 && s.FadeEndTime != 4700, "sustain restart starts the release fade");
    s.Flags |= 0x20; s.FadeGain = 1e-5f;
    check(!s.UpdateGain(&f, false, 4000) && s.FadeGain == 0.0f && (s.Flags & 0x7e) == 0x10, "release fades out");
    check((s.Flags & 0x81) == 0x81, "other flags kept");
    if (!fails) printf("00c72200_TEST PASS\n");
    return fails;
}