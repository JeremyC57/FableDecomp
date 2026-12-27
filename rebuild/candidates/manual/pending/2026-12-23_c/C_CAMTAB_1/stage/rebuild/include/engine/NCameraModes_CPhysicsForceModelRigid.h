#ifndef FABLE_ENGINE_NCAMERAMODES_CPHYSICSFORCEMODELRIGID_H
#define FABLE_ENGINE_NCAMERAMODES_CPHYSICSFORCEMODELRIGID_H
// Retail camera physics class (kit C_CAMTAB_1, 2026-12-25): every virtual function in the order of the Ego_r.pdb / FableWin.pdb class record;
// class table 0x01276AC8, 0xAC bytes, no member of its own. Needs FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_DECL_PASS30 (the base constructor).
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
namespace NCameraModes {
class CPhysicsForceModelRigid : public CPhysicsForceModelBase {
public:
    CPhysicsForceModelRigid(CBase& owner, const CGameCameraManager& camera_manager, CPhysicsState& state) : CPhysicsForceModelBase(owner, camera_manager, state) {}
    virtual C3DVector DoThingEvasion();            // slot 2, 0x008FCD70
    virtual C3DVector DoThemeEvasion();            // slot 3, 0x008FCD90
    virtual C3DVector DoGroundEvasion();           // slot 4, 0x008FCDB0
    virtual C3DVector DoCreatureEvasion();         // slot 5, 0x008FCDD0
    virtual C3DVector DoAttractToPoint();          // slot 6, 0x008FCE10
    virtual C3DVector DoVelocityDamping();         // slot 7, 0x008FCDF0
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CPhysicsForceModelRigid) == 0xac);
#endif
