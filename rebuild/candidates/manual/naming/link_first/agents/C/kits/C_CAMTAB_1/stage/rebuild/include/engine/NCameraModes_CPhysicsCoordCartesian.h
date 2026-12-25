#ifndef FABLE_ENGINE_NCAMERAMODES_CPHYSICSCOORDCARTESIAN_H
#define FABLE_ENGINE_NCAMERAMODES_CPHYSICSCOORDCARTESIAN_H
// Retail camera physics class (kit C_CAMTAB_1, 2026-12-25): Ego_r.pdb / FableWin.pdb class record, 16 bytes; class table 0x01275910.
// Needs FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR (the base constructor).
#include "engine/NCameraModes_CPhysicsCoordRigid.h"
namespace NCameraModes {
class CPhysicsCoordCartesian : public CPhysicsCoordModelBase {
public:
    CPhysicsCoordCartesian(CBase& owner, const CGameCameraManager& camera_manager, CPhysicsState& state) : CPhysicsCoordModelBase(owner, camera_manager, state) {}
    virtual void FrameUpdate();                                  // slot 0
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CPhysicsCoordCartesian) == 16);
#endif
