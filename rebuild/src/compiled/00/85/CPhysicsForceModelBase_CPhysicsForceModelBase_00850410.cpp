// NCameraModes::CPhysicsForceModelBase::CPhysicsForceModelBase(CBase& owner, const CGameCameraManager& camera, CPhysicsState& state) -- the linked state and the three collision point objects
// Leaf: ??0CPhysicsForceModelBase@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@AAVCPhysicsState@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00850410, 199 bytes, `ret 0Ch`. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CPhysicsCollisionPointsObject::CPhysicsCollisionPointsObject(long, float, float, long, long, long) 0x008FB170, three times (Things +0x08, Themes +0x2c,
//   Ground +0x50). Class table 0x0127592C, 8 slots: FrameUpdate, Reset and six pure ones.
// Model: engine/NCameraModes_CPhysicsForceModelBase.h.
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_DECL_PASS30
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
NCameraModes::CPhysicsForceModelBase::CPhysicsForceModelBase(CBase& owner, const CGameCameraManager& camera, CPhysicsState& state)
    : LinkedState(state),
      Things(10, 0.0f, 0.05f, 255, 0, 0),
      Themes(20, 0.25f, 0.26f, 255, 180, 60),
      Ground(10, 0.25f, 0.05f, 0, 0, 255),
      LastAcceleration(0.0f, 0.0f, 0.0f), ScanCenter(0.0f, 0.0f, 0.0f), AverageCamPos(0.0f, 0.0f, 0.0f),
      ScanRadSquared(1.0f), TriggerFrame(-1), AllowedToCullPhysics(false), Owner(owner), CameraManager(camera)
{
}
