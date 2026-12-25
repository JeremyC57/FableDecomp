// NCameraModes::CScriptModuleTransitionBetweenPoints::Update() -- until EndFrame step the camera position by Increment and track the thing's focal position (or drift the look-at by LookAtIncrement), then aim the camera and apply the FOV
// Leaf: ?Update@CScriptModuleTransitionBetweenPoints@NCameraModes@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: MATCH (retry 9) -- the LookAtPos drift is written per component in the function body
// (`LookAtPos.X = LookAtIncrement.X + LookAtPos.X;` ...): retail loads the increment first (`fld LookAtIncrement ; fadd
// LookAtPos ; fstp LookAtPos`). Through an inline C3DVector operator+= (`X += o.X`, `X = X + o.X`, `X = o.X + X`) VC7.1
// ranks the `this` member above the parameter and loads LookAtPos first whatever the spelling; in the body both are
// members of the same object and either spelling gives retail's order. Focal position as a named local.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00853580, length 233 bytes (`ret`).
// PDB: ?Update@CScriptModuleTransitionBetweenPoints@NCameraModes@@UAEXXZ (vtable 0x012759F4 slot 1).
// Callees: CWorld::GetFrame @ 0x0049D870 (`__fastcall`), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times on
// PThing), CTCGraphicAppearance::GetCameraFocalPos(float) @ 0x004C12D0 (C3DVector by hidden pointer).
// Layout: Ego_r.pdb NCameraModes::CScriptModuleTransitionBetweenPoints (0x90 bytes): PThing +0x4c, Increment +0x54,
// LookAtIncrement +0x60, LookAtPos +0x6c, StartPos +0x78, EndFrame +0x84, FOV +0x88, PreventSelfTermination +0x8c, over
// the 0x4c-byte CScriptModuleBase (POwner +0x38: camera LookAt +0x10, Position +0x54, FOV +0x84); retail CThing keeps
// PTCGraphicAppearance at +0x64 and the dead bit in byte +0x91.
// Shape: `Position = Position + Increment` through the landed member operator+ (right operand first, the sum in a frame
// temporary copied by integer moves); the alive test is the GetPItem null test plus the raw dead bit; the focal position
// lands in a named local (same frame slot) copied to LookAtPos (read back from the frame; the bare assignment copies through
// the returned pointer and loads the component into eax); the drift is an inline `+=` straight into the member.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_CAMERAFOCALPOS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptModuleTransitionBetweenPoints.h"

void NCameraModes::CScriptModuleTransitionBetweenPoints::Update()
{
    if (CWorld::GetFrame() < EndFrame) {
        GetOwner().SetPosition(GetOwner().GetPosition() + Increment);
        if (IS_THING_ALIVE(PThing)) {
            C3DVector focal = PThing.Get()->GetTCGraphicAppearance()->GetCameraFocalPos(1.0f);
            LookAtPos = focal;
        }
        else {
            LookAtPos.X = LookAtIncrement.X + LookAtPos.X;
            LookAtPos.Y = LookAtIncrement.Y + LookAtPos.Y;
            LookAtPos.Z = LookAtIncrement.Z + LookAtPos.Z;
        }
    }
    GetOwner().SetObservedPos(LookAtPos);
    GetOwner().SetFOV(FOV);
}
