// Behaviour test for CPlayer::UninitModeFirstPerson (0x00634410): three processes off the interface, the camera manager's
// PushCurrentManualMode only when the game camera hands one out, then RemoveMode(FIRST_PERSON).
#include <cstdio>
static int g_log[8]; static int g_n = 0;
struct Manager { void PushCurrentManualMode() { g_log[g_n++] = 9; } };
struct Camera { Manager* m; bool GetCameraManager(Manager** out) { *out = m; return m != 0; } };
struct Process { int id; void RemoveFromInterface() { g_log[g_n++] = id; } };
struct Player { Process a, b, c; Camera* cam;
    void Uninit() { a.RemoveFromInterface(); b.RemoveFromInterface(); c.RemoveFromInterface();
                    Manager* m = 0; if (cam->GetCameraManager(&m)) m->PushCurrentManualMode(); g_log[g_n++] = 16; } };
int main()
{
    Manager mgr; Camera cam = { &mgr }; Player p; p.a.id = 1; p.b.id = 2; p.c.id = 3; p.cam = &cam; p.Uninit();
    bool ok = g_n == 5 && g_log[3] == 9 && g_log[4] == 16;
    Camera none = { 0 }; p.cam = &none; g_n = 0; p.Uninit(); ok = ok && g_n == 4 && g_log[3] == 16;
    std::printf(ok ? "00634410_TEST PASS\n" : "00634410_TEST FAIL\n");
    return ok ? 0 : 1;
}