// Links the row object: CGameCameraManager::GetNoControlMovementTime: 0 without a start frame, else the frames since then through the constant frame rate.
#include <stdio.h>
#include <string.h>
#include "engine/CMainGameComponent.h"
long CMainGameComponent::ConstantFPS = 1000;
static long g_now = 5500; static int g_calls;
class CWorld { public: static long __fastcall GetFrame(); };                 // 0x0049D870 ?GetFrame@CWorld@@SIJXZ
long __fastcall CWorld::GetFrame() { ++g_calls; return g_now; }
class CGameCameraManager { public: float GetNoControlMovementTime() const; };
#define CHECK(x) if (!(x)) { printf("00697710_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static unsigned long manager[0x100], before[0x100];
    for (int i = 0; i < 0x100; ++i) manager[i] = 77 + i;
    manager[0xc0 / 4] = 0;
    CHECK(((CGameCameraManager*)manager)->GetNoControlMovementTime() == 0.0f && g_calls == 0)
    manager[0xc0 / 4] = 2500;
    memcpy(before, manager, sizeof manager);
    CHECK(((CGameCameraManager*)manager)->GetNoControlMovementTime() == 3.0f && g_calls == 1)
    CHECK(memcmp(manager, before, sizeof manager) == 0)
    printf("CGAMECAMERAMANAGER_00697710_TEST PASS\n");
    return 0;
}
