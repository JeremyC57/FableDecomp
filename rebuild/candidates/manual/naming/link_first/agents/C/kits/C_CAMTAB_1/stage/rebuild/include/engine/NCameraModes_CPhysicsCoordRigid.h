#ifndef FABLE_ENGINE_NCAMERAMODES_CPHYSICSCOORDRIGID_H
#define FABLE_ENGINE_NCAMERAMODES_CPHYSICSCOORDRIGID_H
#include "engine/NCameraModes_CPhysicsState.h"
#include "engine/CGameCameraManager.h"
namespace NCameraModes {
class CBase;
class CPhysicsCoordModelBase {
public:
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
 // Opt-in (kit C_CAMTAB_1, 2026-12-25): the constructor, expanded in the constructors of CPhysicsLeaf (0x00850580, 0x0085C950).
 CPhysicsCoordModelBase(CBase& owner, const CGameCameraManager& camera_manager, CPhysicsState& state) : LinkedState(state), Owner(owner), CameraManager(camera_manager) {}
 virtual void FrameUpdate() = 0; // slot 0: _purecall in the class table 0x01275908
#else
 virtual void FrameUpdate();
#endif
protected:
 const C3DVector& GetAcceleration()const{return LinkedState.Acceleration;}
 const C3DVector& GetPosition()const{return LinkedState.Position;}
 void SetPosition(const C3DVector& v){LinkedState.Position=v;}
 void SetVelocity(const C3DVector& v){LinkedState.Velocity=v;}
 const CGameCameraManager& GetCameraManager(){return CameraManager;}
 CPhysicsState& LinkedState;
 CBase& Owner;
 const CGameCameraManager& CameraManager;
};
class CPhysicsCoordRigid:public CPhysicsCoordModelBase {
public:virtual void FrameUpdate();
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR
 CPhysicsCoordRigid(CBase& owner, const CGameCameraManager& camera_manager, CPhysicsState& state) : CPhysicsCoordModelBase(owner, camera_manager, state) {}
#endif
};
}
FABLE_STATIC_ASSERT_AT(24, sizeof(NCameraModes::CPhysicsCoordModelBase)==16);
FABLE_STATIC_ASSERT_AT(25, sizeof(NCameraModes::CPhysicsCoordRigid)==16);
#endif
