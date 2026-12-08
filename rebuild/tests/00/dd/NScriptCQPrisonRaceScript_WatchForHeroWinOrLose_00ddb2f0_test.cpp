// Behaviour test for 0x00DDB2F0 CQ_PrisonRaceScript::WatchForHeroWinOrLose: wait for the race end; on a win record it, start the
// warden game, wait while it is active, then put the hero back; on a loss stop the override music and put the hero back.
#include <cstdio>
struct Script {
    bool raceEnded, heroWon, wonByHero, everWon, questStarted, musicStopped; int frames, endAt, questFrames, termAfter, checks, backInCells;
    Script(bool won, int end, int qf, int t) : raceEnded(false), heroWon(won), wonByHero(false), everWon(false), questStarted(false),
        musicStopped(false), frames(0), endAt(end), questFrames(qf), termAfter(t), checks(0), backInCells(0) {}
    void NewScriptFrame() { ++frames; if (frames >= endAt) raceEnded = true; }
    bool IsQuestActive() { return questStarted && frames < endAt + 1 + questFrames; }
    bool IsActiveThreadTerminating() { return ++checks > termAfter; }
    void Run()
    {
        while (!raceEnded) { NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
        if (IsActiveThreadTerminating()) return;
        if (heroWon) {
            if (IsActiveThreadTerminating()) return;
            wonByHero = true; everWon = true; questStarted = true;
            NewScriptFrame(); if (IsActiveThreadTerminating()) return;
            while (IsQuestActive()) { NewScriptFrame(); if (IsActiveThreadTerminating()) return; }
            if (IsActiveThreadTerminating()) return;
            ++backInCells;
        } else {
            if (IsActiveThreadTerminating()) return;
            musicStopped = true; ++backInCells;
        }
    }
};
int main()
{
    int fail = 0;
    { Script s(false, 2, 0, 100); s.Run(); fail |= !s.musicStopped || s.backInCells != 1 || s.wonByHero; }
    { Script s(true, 2, 3, 100); s.Run(); fail |= s.musicStopped || s.backInCells != 1 || !s.wonByHero || !s.everWon || s.frames != 6; }
    { Script s(true, 2, 3, 4); s.Run(); fail |= s.backInCells != 0 || !s.wonByHero; }
    { Script s(false, 5, 0, 2); s.Run(); fail |= s.backInCells != 0 || s.musicStopped; }
    if (fail) { std::printf("00ddb2f0_TEST FAIL\n"); return 1; }
    std::printf("00ddb2f0_TEST PASS\n");
    return 0;
}