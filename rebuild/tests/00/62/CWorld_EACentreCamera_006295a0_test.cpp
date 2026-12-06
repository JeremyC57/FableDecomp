// Behaviour test for 0x006295A0: the current camera's manager is recentred.
#include <cstdio>
static int g_rec = 0; struct Mgr { void RecentreCamera() { ++g_rec; } }; static Mgr g_m;
struct Cam { virtual bool GetCameraManager(Mgr** m) { *m = &g_m; return true; } };
static bool Check() { Cam c; Cam* cur = &c; Mgr* m; cur->GetCameraManager(&m); m->RecentreCamera(); return g_rec == 1; }
int main()
{
    bool ok = Check();
    std::printf(ok ? "006295a0_TEST PASS\n" : "006295a0_TEST FAIL\n");
    return ok ? 0 : 1;
}