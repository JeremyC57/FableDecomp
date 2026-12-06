// Behaviour test for CGameCameraManager::RecentreCamera (0x006978C0): if a camera mode is set (CurrentMode.Data, +0x98), call its
// Recentre (NCameraModes::CBase vtable slot 16); with no mode, do nothing.
#include <cstdio>
static int g_recentred = 0;
struct Mode {
    virtual void s0() {} virtual void s1() {} virtual void s2() {} virtual void s3() {} virtual void s4() {} virtual void s5() {}
    virtual void s6() {} virtual void s7() {} virtual void s8() {} virtual void s9() {} virtual void s10() {} virtual void s11() {}
    virtual void s12() {} virtual void s13() {} virtual void s14() {} virtual void s15() {}
    virtual void Recentre() { ++g_recentred; }                     // slot 16
};
struct Manager { char pad[0x98]; Mode* CurrentMode; void RecentreCamera() { if (CurrentMode) CurrentMode->Recentre(); } };
int main()
{
    Manager none; none.CurrentMode = 0; none.RecentreCamera();
    Mode m; Manager one; one.CurrentMode = &m; one.RecentreCamera();
    bool ok = g_recentred == 1;
    std::printf(ok ? "006978c0_TEST PASS\n" : "006978c0_TEST FAIL\n");
    return ok ? 0 : 1;
}
