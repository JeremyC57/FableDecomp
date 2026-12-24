// CTCPhysicsControlled::SetForcedToMovePos(const C3DVector& pos, bool usePhysics) -- copy the target position, store the use-physics bit and set ForcedMoveToPosSet
// Leaf: ?SetForcedToMovePos@CTCPhysicsControlled@@UAEXABVC3DVector@@_N@Z
// Name: Ego_r.pdb and FableWin.pdb. The row was called SetForcedMoveToPos, after the member, and was not virtual.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00725000, 57 bytes, CTCPhysicsControlled vtable 0x0126616C slot 34 (catalogued as vfunc_34). No callees.
// Layout: CTCPhysicsStandard (engine/CTCPhysicsStandard.h, 0x88) -> CTCPhysicsControlled (0xac; no engine header has it):
//   ImpulseVelocity +0x88, ForcedMoveToPos +0x94, {ForcedMoveToPosSet:1, ForcedMoveToPosUsePhysics:1} +0xa0,
//   RenderZOffset +0xa4, LastRenderZOffset +0xa8 (PDB names).
// Shape: dword copy of the vector through esi/edx, then the bit insert (shl/xor/and/xor) and the |1 in one byte store.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#include "engine/CTCPhysicsStandard.h"
#include "engine/C2DBoxI.h"
#include "stlport/fable_containers.h"

#include "engine/C3DVector.h"

class CTCPhysicsControlled : public CTCPhysicsStandard {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
private:
    virtual void UpdateOnSurface(std::vector<CThing *,std::allocator<CThing *> > &, C3DVector &);
public:
    virtual void ApplyControlledImpulse(const C3DVector &);
    virtual void ApplyControlledAcceleration(const C3DVector &, float);
    virtual void Move();
    virtual void OnCreate();
    virtual C2DBoxI GetPossibleCollidedWithArea() const;
    virtual void SetForcedToMovePos(const C3DVector &, bool);
    virtual void ResetMovementState();
    virtual C3DVector GetImpulse() const;
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;
    virtual float GetRenderZOffset(float) const;
private:
    C3DVector ImpulseVelocity;              // +0x88
    C3DVector ForcedMoveToPos;              // +0x94
    bool ForcedMoveToPosSet : 1;            // +0xa0 bit 0
    bool ForcedMoveToPosUsePhysics : 1;     // +0xa0 bit 1
    float RenderZOffset;                    // +0xa4
    float LastRenderZOffset;                // +0xa8
};

void CTCPhysicsControlled::SetForcedToMovePos(const C3DVector& pos, bool usePhysics)
{
    ForcedMoveToPos = pos;
    ForcedMoveToPosUsePhysics = usePhysics;
    ForcedMoveToPosSet = true;
}
