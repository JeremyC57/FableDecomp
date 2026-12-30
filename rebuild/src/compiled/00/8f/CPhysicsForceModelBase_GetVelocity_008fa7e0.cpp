// Leaf: ?DoVelocityDamping@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ
// CPhysicsForceModelBase::DoVelocityDamping() -- returns a copy of the linked physics state's Velocity (C3DVector by hidden pointer)
// Naming (R1, 2026-12-24): the self was ?GetVelocity@CPhysicsForceModelBase@@QBE?AVC3DVector@@XZ.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FA7E0, 30 bytes (+2 int3 padding). No callees.
//
// The manifest names this `CPhysicsForceModelBase::DoVelocityDamping`; the bytes are the velocity
// getter that DoVelocityDamping (0x008FCC10, its only caller) scales: `this` stays in ecx there and
// the returned vector is multiplied component-wise by a constant. PDB layouts: CPhysicsForceModelBase
// { vptr; CPhysicsState* LinkedState (+0x4); ... } and CPhysicsState { C3DVector Position (+0x0);
// C3DVector Velocity (+0xC); C3DVector Acceleration (+0x18); ... }.
// Shape: the velocity is reached through an inline accessor returning `const C3DVector&`, and the
// vector has a user memberwise copy constructor that builds the hidden result: the first word is
// read at +0xC, then the member address is formed (`add ecx,0Ch`) for the other two dword copies.
// With a POD vector (implicit copy, by accessor or direct member) VC copies through esi/edx with a
// `mov ecx,eax` shuffle (35 bytes).
#include "engine/C3DVector.h"

struct CPhysicsState {
    C3DVector Position;                    // +0x00
    C3DVector Velocity;                    // +0x0C
    C3DVector Acceleration;                // +0x18
    const C3DVector& GetVelocity() const { return Velocity; }
};

namespace NCameraModes {
class CPhysicsForceModelBase { public:
    virtual C3DVector DoVelocityDamping();
    CPhysicsState* LinkedState;            // +0x04
};

C3DVector CPhysicsForceModelBase::DoVelocityDamping()
{
    return LinkedState->GetVelocity();
}
}