// Behaviour test for 0x00B2F760 CEnginePrimitiveOcclusionManager::CEnginePrimitiveOcclusionManager: after construction the flags are
// false, the occlude delay is 4, the last camera direction is (1,0,0), the last camera position (0,0,0), the step limits 1/6 and 4,
// and ShowVisibilityInfo is left as it was (not initialised). Self-contained model of the row's logic and layout.
#include <cstdio>
#include <cstddef>
#include <cstring>
#include <new>
struct V3 { float X, Y, Z; void Clear() { X = Y = Z = 0.0f; } };
struct Mgr {
    void* vptr; void** GlobalPointerAddress; bool RenderEnabled; unsigned char KeepAlive; unsigned char _pad[2];
    unsigned long PrimitiveOccludeDelay; long ShowVisibilityInfo; V3 LastCameraDirection, LastCameraPosition;
    float MaxCameraAngleStep, MaxCameraPositionStep; bool InvalidateOcclusion, NewSceneFlag;
    void Construct()
    {
        InvalidateOcclusion = false;
        NewSceneFlag = false;
        PrimitiveOccludeDelay = 4;
        V3 d = { 1.0f, 0.0f, 0.0f };
        LastCameraDirection = d;
        LastCameraPosition.Clear();
        MaxCameraAngleStep = 1.0f / 6.0f;
        MaxCameraPositionStep = 4.0f;
    }
};
static int fails;
static void check(bool c, const char* what) { if (!c) { ++fails; printf("FAIL %s\n", what); } }
int main()
{
    check(offsetof(Mgr, PrimitiveOccludeDelay) == 0xc && offsetof(Mgr, LastCameraDirection) == 0x14 &&
          offsetof(Mgr, LastCameraPosition) == 0x20 && offsetof(Mgr, MaxCameraAngleStep) == 0x2c &&
          offsetof(Mgr, InvalidateOcclusion) == 0x34, "layout");
    Mgr m; memset(&m, 0x5a, sizeof m);
    m.Construct();
    check(!m.InvalidateOcclusion && !m.NewSceneFlag, "flags cleared");
    check(m.PrimitiveOccludeDelay == 4, "delay 4");
    check(m.LastCameraDirection.X == 1.0f && m.LastCameraDirection.Y == 0.0f && m.LastCameraDirection.Z == 0.0f, "direction +X");
    check(m.LastCameraPosition.X == 0.0f && m.LastCameraPosition.Y == 0.0f && m.LastCameraPosition.Z == 0.0f, "position origin");
    check(m.MaxCameraAngleStep == 1.0f / 6.0f && m.MaxCameraPositionStep == 4.0f, "step limits");
    check(m.ShowVisibilityInfo == 0x5a5a5a5a, "ShowVisibilityInfo untouched");
    if (!fails) printf("00b2f760_TEST PASS\n");
    return fails;
}