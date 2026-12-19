// Behaviour test for 0x00B11C70 NParticleEngine::CPSCEmitterGeneric::Update (model of the row's logic): on the first update the life
// timer is set to -round(tickRate * startTime) (the emitter waits startTime seconds); while it is negative it counts up (with a timeline
// limit, only while timer / tickRate + startTime < timeline) and the system is kept alive; once generating has finished nothing happens;
// otherwise the system is alive, a creation-disabled parent emitter stops here, the emitter position descriptor is looked up, on tick 0
// a burst of NoParticlesToStart +- NoParticlesToStartRand particles is made (and an emitter with no particles per second is finished
// right away), then one particle per tickRate / pps step at fractional creation times below 1, the remainder carried to the next update,
// the timer advanced as above and the emitter marked finished when its lifetime test says so.
#include <cstdio>
#include <vector>

struct Model {
    bool started, finished, timelineLimited, creationDisabled;
    long lifeTimer; float next; float startTime, timeline, pps; long toStart, toStartRand;
    long lifeLimitTicks;   // stand-in for CalcIsFinishedGeneratingParticles: finished once the timer passes this (0 = never)
    std::vector<float> made; int descLookups;
};
static const long kTickRate = 10;
static long FakeRandom(unsigned long range) { return (long)(range / 2); }

static void Update(Model& m, bool& alive)
{
    if (!m.started) { m.lifeTimer = -(long)(kTickRate * m.startTime + 0.5f); m.started = true; }
    if (m.lifeTimer < 0) {
        float oneOver = 1.0f / kTickRate;
        if (!m.timelineLimited || m.lifeTimer * oneOver + m.startTime < m.timeline) ++m.lifeTimer;
        alive = true; return;
    }
    if (m.finished) return;
    alive = true;
    if (m.creationDisabled) return;
    ++m.descLookups;
    if (m.lifeTimer == 0) {
        long count = FakeRandom(m.toStartRand * 2) + m.toStart - m.toStartRand;
        for (long i = 0; i < count; ++i) m.made.push_back(0.0f);
        if (m.pps < 1e-4f) { m.finished = true; return; }
    }
    float step = kTickRate / m.pps;
    while (m.next < 1.0f) { m.made.push_back(m.next); m.next += step; }
    m.next -= 1.0f;
    float oneOver = 1.0f / kTickRate;
    if (!m.timelineLimited || m.lifeTimer * oneOver + m.startTime < m.timeline) ++m.lifeTimer;
    if (m.lifeLimitTicks && m.lifeTimer > m.lifeLimitTicks) m.finished = true;
}

int main()
{
    bool ok = true;
    // start delay 0.2 s at 10 ticks/s: two waiting updates, then the burst + generation
    Model m = {}; m.startTime = 0.2f; m.pps = 40.0f; m.toStart = 3; m.toStartRand = 2; m.lifeLimitTicks = 2;
    bool alive = false; Update(m, alive);
    ok = ok && alive && m.started && m.lifeTimer == -1 && m.made.empty();
    alive = false; Update(m, alive); ok = ok && alive && m.lifeTimer == 0 && m.made.empty();
    alive = false; Update(m, alive);
    // burst: rand(4)=2 + 3 - 2 = 3 at time 0, then steps of 0.25 from 0: 0, 0.25, 0.5, 0.75
    ok = ok && alive && m.made.size() == 7 && m.made[3] == 0.0f && m.made[6] == 0.75f && m.next == 0.0f && m.lifeTimer == 1;
    ok = ok && m.descLookups == 1 && !m.finished;
    alive = false; Update(m, alive); ok = ok && m.lifeTimer == 2 && !m.finished && m.made.size() == 11;
    alive = false; Update(m, alive); ok = ok && m.lifeTimer == 3 && m.finished;
    alive = false; Update(m, alive); ok = ok && !alive && m.made.size() == 15;   // finished: untouched
    // zero particles per second: burst only, finished at once
    Model z = {}; z.pps = 0.0f; z.toStart = 5; alive = false; Update(z, alive);
    ok = ok && alive && z.finished && z.made.size() == 5 && z.lifeTimer == 0;
    // creation disabled: alive but nothing made
    Model d = {}; d.pps = 10.0f; d.creationDisabled = true; alive = false; Update(d, alive);
    ok = ok && alive && d.made.empty() && d.descLookups == 0;
    // timeline limit: the waiting timer stops counting once timer / rate + start reaches the timeline
    Model t = {}; t.startTime = 1.0f; t.timeline = 0.55f; t.timelineLimited = true; t.pps = 10.0f;
    alive = false; Update(t, alive); ok = ok && alive && t.lifeTimer == -9;    // -10 * 0.1 + 1 = 0 < 0.55: counts
    for (int i = 0; i < 8; ++i) { alive = false; Update(t, alive); ok = ok && alive; }
    ok = ok && t.lifeTimer == -4 && t.made.empty();                           // -4 * 0.1 + 1 = 0.6 >= 0.55: stuck, never generates
    std::printf(ok ? "00b11c70_TEST PASS\n" : "00b11c70_TEST FAIL\n");
    return ok ? 0 : 1;
}
