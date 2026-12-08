// Behaviour test for 0x0069A2A0 CGameCameraManager::UpdateTransitions: a pending camera script wins; a running script blocks every
// change; otherwise a requested manual mode is set unless mode changes are blocked; with automatic control and a new automatic mode
// flagged, the flag is cleared and the first camera point's type picks the mode (fixed point -> snap, dolly, track, dead, general case
// -> string-and-cage; building / scripted -> nothing), or with no camera points the manual mode is pushed, manual control cleared and
// the pending mode set. Self-contained model of the row's logic.
#include <cstdio>
#include <vector>
enum EPointType { FIXED_POINT = 0, FIXED_DOLLY = 1, BUILDING = 2, TRACK = 3, GENERAL_CASE = 4, DEAD = 5, SCRIPTED = 6 };
enum EModeSet { NONE, SCRIPTED_CONTROL, PENDING, SNAP, DOLLY, TRACKM, DEADM, STRING_CAGE };
struct Manager {
    bool pending_script, current_script, block, pending_mode, manual, new_auto;
    std::vector<EPointType> points;
    EModeSet set; int set_count; int pushes;
};
static void SetCameraMode(Manager& m, EModeSet s) { m.set = s; ++m.set_count; }
static void UpdateTransitions(Manager& m)
{
    if (m.pending_script) { SetCameraMode(m, SCRIPTED_CONTROL); return; }
    if (m.current_script) return;
    if (!m.block && m.pending_mode) { SetCameraMode(m, PENDING); return; }
    if (!(!m.manual && m.new_auto)) return;
    m.new_auto = false;
    if (!m.points.empty()) {
        EPointType t = m.points.front();
        if (t == FIXED_POINT) SetCameraMode(m, SNAP);
        else if (t == FIXED_DOLLY) SetCameraMode(m, DOLLY);
        else if (t == TRACK) SetCameraMode(m, TRACKM);
        else if (t == DEAD) SetCameraMode(m, DEADM);
        else if (t == GENERAL_CASE) SetCameraMode(m, STRING_CAGE);
    } else {
        ++m.pushes;
        m.manual = false;
        SetCameraMode(m, PENDING);
    }
}
static int fails;
static void check(bool c, const char* what) { if (!c) { ++fails; std::printf("FAIL %s\n", what); } }
static Manager make() { Manager m; m.pending_script = m.current_script = m.block = m.pending_mode = m.manual = false; m.new_auto = true; m.set = NONE; m.set_count = 0; m.pushes = 0; return m; }
int main()
{
    Manager m = make(); m.pending_script = true; m.current_script = true; m.pending_mode = true;
    UpdateTransitions(m); check(m.set == SCRIPTED_CONTROL && m.set_count == 1 && m.new_auto, "pending script first");
    m = make(); m.current_script = true; m.pending_mode = true;
    UpdateTransitions(m); check(m.set_count == 0 && m.new_auto, "running script blocks");
    m = make(); m.pending_mode = true;
    UpdateTransitions(m); check(m.set == PENDING && m.new_auto, "manual request");
    m = make(); m.pending_mode = true; m.block = true; m.points.push_back(TRACK);
    UpdateTransitions(m); check(m.set == TRACKM && !m.new_auto, "blocked request falls to auto");
    m = make(); m.manual = true; m.points.push_back(FIXED_POINT);
    UpdateTransitions(m); check(m.set_count == 0 && m.new_auto, "manual control: nothing");
    m = make(); m.new_auto = false; m.points.push_back(FIXED_POINT);
    UpdateTransitions(m); check(m.set_count == 0, "no new auto mode: nothing");
    const EPointType types[7] = { FIXED_POINT, FIXED_DOLLY, BUILDING, TRACK, GENERAL_CASE, DEAD, SCRIPTED };
    const EModeSet modes[7] = { SNAP, DOLLY, NONE, TRACKM, STRING_CAGE, DEADM, NONE };
    for (int i = 0; i < 7; ++i) {
        m = make(); m.points.push_back(types[i]); m.points.push_back(FIXED_POINT);
        UpdateTransitions(m); check(m.set == modes[i] && !m.new_auto && m.pushes == 0, "point type picks the mode");
    }
    m = make(); m.manual = false;
    UpdateTransitions(m); check(m.set == PENDING && m.pushes == 1 && !m.manual && !m.new_auto, "no camera points: back to manual");
    if (fails == 0) std::printf("0069a2a0_TEST PASS\n");
    return fails;
}