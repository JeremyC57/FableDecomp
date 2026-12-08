// Behaviour test for NScript::CQ_BanditCampBossBattleScript::ProcessHostageCutscenes (0x00D0FE80): a state model of the spawned thread.
// Wait while BanditCampCentre is not loaded; then each frame (stop on thread termination, checked before every step): while the region
// is loaded flag HostageKilled when either hostage is killed; once the hostages are rescued give the morality gain, play the hostage-free
// cut scene (the NOTOPEN one when gate 3 is already open), remove the gate-3 guard, open gate 3 and end; once a hostage is killed take the
// single (one still alive) or double (both dead) morality loss and, if gate 3 is shut, play the hostage-kill cut scene, remove the guard,
// set every defensive bandit on the hero (termination check each) and create the level-2 leader; open gate 3 and end.
#include <cstdio>
#include <cstring>

static char g_log[1024];
static void Log(const char* s) { std::strcat(g_log, s); std::strcat(g_log, ","); }

struct Script {
    int Frame, TerminateAt, LoadedAt, RescuedAt, KilledAt1, KilledAt2;
    bool HostageKilled, HostagesRescued, Gate3Open;
    int Bandits;
    bool T() { return Frame >= TerminateAt; }
    void NSF() { ++Frame; if (Frame == RescuedAt) HostagesRescued = true; }
    bool Loaded() const { return Frame >= LoadedAt; }
    bool Killed1() const { return KilledAt1 >= 0 && Frame >= KilledAt1; }
    bool Killed2() const { return KilledAt2 >= 0 && Frame >= KilledAt2; }
    void Run()
    {
        while (!Loaded()) {
            NSF();
            if (T()) return;
        }
        if (T()) return;
        for (; !false; NSF()) {
            if (T()) return;
            if (Loaded()) {
                if (T()) return;
                if (Killed2() || Killed1()) {
                    if (T()) return;
                    HostageKilled = true;
                }
            }
            if (HostagesRescued) {
                if (T()) return;
                Log("morality_gain");
                Log(Gate3Open ? "CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN" : "CS_BANDITCAMP_HOSTAGEFREE");
                Log("remove_Gate3Guard");
                Gate3Open = true;
                return;
            }
            if (HostageKilled) {
                if (T()) return;
                if (!Killed2() || !Killed1()) {
                    if (T()) return;
                    Log("single_loss");
                } else {
                    if (T()) return;
                    Log("double_loss");
                }
                if (!Gate3Open) {
                    if (T()) return;
                    Log("CS_BANDITCAMP_HOSTAGEKILL"); Log("remove_Gate3Guard");
                    unsigned long i = 0;
                    while (i < (unsigned long)Bandits) {
                        if (T()) return;
                        Log("target_bandit");
                        i++;
                    }
                    if (T()) return;
                    Log("create_leader"); Log("target_leader");
                }
                Gate3Open = true;
                return;
            }
        }
    }
};

static Script Make(int terminateAt)
{
    Script s; std::memset(&s, 0, sizeof s);
    s.TerminateAt = terminateAt; s.RescuedAt = -1; s.KilledAt1 = -1; s.KilledAt2 = -1; g_log[0] = 0;
    return s;
}

int main()
{
    bool ok = true;
    // rescued on frame 3 with gate 3 shut: the plain hostage-free scene
    Script a = Make(100); a.RescuedAt = 3; a.Run();
    ok = ok && std::strcmp(g_log, "morality_gain,CS_BANDITCAMP_HOSTAGEFREE,remove_Gate3Guard,") == 0 && a.Gate3Open && a.Frame == 3;
    // rescued with gate 3 already open: the NOTOPEN scene
    Script b = Make(100); b.RescuedAt = 1; b.Gate3Open = true; b.Run();
    ok = ok && std::strcmp(g_log, "morality_gain,CS_BANDITCAMP_HOSTAGEFREE_NOTOPEN,remove_Gate3Guard,") == 0 && b.Frame == 1;
    // one hostage killed on frame 2 (region loaded from frame 1), gate shut, two bandits
    Script c = Make(100); c.LoadedAt = 1; c.KilledAt1 = 2; c.Bandits = 2; c.Run();
    ok = ok && std::strcmp(g_log, "single_loss,CS_BANDITCAMP_HOSTAGEKILL,remove_Gate3Guard,target_bandit,target_bandit,"
                                  "create_leader,target_leader,") == 0 && c.Gate3Open && c.Frame == 2 && c.HostageKilled;
    // both killed with gate 3 already open: double loss only
    Script d = Make(100); d.KilledAt1 = 0; d.KilledAt2 = 0; d.Gate3Open = true; d.Run();
    ok = ok && std::strcmp(g_log, "double_loss,") == 0 && d.Frame == 0;
    // terminated on frame 4 before anything happens
    Script e = Make(4); e.Run();
    ok = ok && g_log[0] == 0 && e.Frame == 4 && !e.Gate3Open;
    // terminated while the region is still loading
    Script f = Make(2); f.LoadedAt = 5; f.Run();
    ok = ok && g_log[0] == 0 && f.Frame == 2;
    if (!ok) { std::printf("%s 00d0fe80_TEST FAIL\n", g_log); return 1; }
    std::printf("00d0fe80_TEST PASS\n");
    return 0;
}
