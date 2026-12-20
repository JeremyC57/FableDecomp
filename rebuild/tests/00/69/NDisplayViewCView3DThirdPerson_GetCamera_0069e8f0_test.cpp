#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>
#ifndef _MSC_VER
#define __cdecl
#define __stdcall
#define __fastcall
#define __fastcall
#define __forceinline inline
#define __int64 long long
#endif
static int g_ok = 1;
#define CHECK(c) do { if (!(c)) { g_ok = 0; std::printf("check failed line %d\n", __LINE__); } } while (0)
// ---- the candidate model (local portable copy of src/0069e8f0.cpp; the world is modelled by the stand-in CRenderWorldStandIn, which has the same slot 5) ----
// NDisplayView::CView3DThirdPerson::GetCamera(const CInterpolationInfo& info) -- vtable slot 4: the third-person view's camera is the
// world's current render camera for the interpolation info (PeekWorld() @ 0x00640010, then CWorld slot 5 GetCurrentRenderCamera).
class C3DVector { public: float X, Y, Z; C3DVector() {} C3DVector(const C3DVector&); };
class CRightHandedSet { public: C3DVector Up, Forward; CRightHandedSet() {} CRightHandedSet(const CRightHandedSet&); };
class CInterpolationInfo;
class CDisplayEngine;
class CCamera { public:
    C3DVector WorldPosition; CRightHandedSet RHSet; bool HeightLocked, ViewVecZLocked;
    unsigned char _pad26[2]; unsigned long FOVFlags; float HorizontalFOV, VerticalFOV, Zoom;
    CCamera() {} CCamera(const CCamera&);
};

class CRenderWorldStandIn {
public:
    virtual ~CRenderWorldStandIn();                                                       // slot 0
    virtual void PostLoadInit();                                             // slot 1
    virtual void LoadWorldFromFile();                                        // slot 2
    virtual void GetThingManager();                                          // slot 3
    virtual void PeekThingManager() const;                                   // slot 4
    virtual CCamera GetCurrentRenderCamera(const CInterpolationInfo& info) const;   // slot 5
};

namespace NDisplayView {

class CViewBase {
public:
    virtual ~CViewBase();
protected:
    const CRenderWorldStandIn& PeekWorld() const;                                         // 0x00640010
};

class CView3DThirdPerson : public CViewBase {
public:
    virtual CCamera GetCamera(const CInterpolationInfo& info);
};

CCamera CView3DThirdPerson::GetCamera(const CInterpolationInfo& info)
{
    return PeekWorld().GetCurrentRenderCamera(info);
}

} // namespace NDisplayView

// ---- stubs for the external callees ----

C3DVector::C3DVector(const C3DVector& v) : X(v.X), Y(v.Y), Z(v.Z) {}
CRightHandedSet::CRightHandedSet(const CRightHandedSet& o) : Up(o.Up), Forward(o.Forward) {}
CCamera::CCamera(const CCamera& o)
    : WorldPosition(o.WorldPosition), RHSet(o.RHSet), HeightLocked(o.HeightLocked), ViewVecZLocked(o.ViewVecZLocked),
      FOVFlags(o.FOVFlags), HorizontalFOV(o.HorizontalFOV), VerticalFOV(o.VerticalFOV), Zoom(o.Zoom) {}
CRenderWorldStandIn::~CRenderWorldStandIn() {}
void CRenderWorldStandIn::PostLoadInit() {} void CRenderWorldStandIn::LoadWorldFromFile() {} void CRenderWorldStandIn::GetThingManager() {} void CRenderWorldStandIn::PeekThingManager() const {}
CCamera CRenderWorldStandIn::GetCurrentRenderCamera(const CInterpolationInfo&) const { CCamera c; c.Zoom = 0.0f; return c; }
static const CInterpolationInfo* g_info = 0;
struct STestWorld : CRenderWorldStandIn {
    virtual CCamera GetCurrentRenderCamera(const CInterpolationInfo& info) const
    {
        g_info = &info;
        CCamera c;
        c.WorldPosition.X = 1.0f; c.WorldPosition.Y = 2.0f; c.WorldPosition.Z = 3.0f;
        c.HeightLocked = true;
        c.Zoom = 3.0f;
        c.HorizontalFOV = 0.5f;
        return c;
    }
};
static STestWorld g_world;
NDisplayView::CViewBase::~CViewBase() {}
const CRenderWorldStandIn& NDisplayView::CViewBase::PeekWorld() const { return g_world; }

static void run()
{

    int infoStorage = 0;
    const CInterpolationInfo& info = *reinterpret_cast<const CInterpolationInfo*>(&infoStorage);
    NDisplayView::CView3DThirdPerson view;
    CCamera camera = view.GetCamera(info);
    CHECK(g_info == &info);
    CHECK(camera.Zoom == 3.0f && camera.HorizontalFOV == 0.5f && camera.HeightLocked);
    CHECK(camera.WorldPosition.X == 1.0f && camera.WorldPosition.Y == 2.0f && camera.WorldPosition.Z == 3.0f);
}

int main()
{
    run();
    if (!g_ok) { std::printf("0069e8f0_TEST FAIL\n"); return 1; }
    std::printf("0069e8f0_TEST PASS\n");
    return 0;
}
