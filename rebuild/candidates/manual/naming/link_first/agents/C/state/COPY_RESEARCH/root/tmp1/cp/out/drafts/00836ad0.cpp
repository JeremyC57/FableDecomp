// CThingSoundEmitter::RenderUpdate(const CInterpolationInfo* info) -- per render frame: nothing when dead; the CThing base update first; when the attached thing has died either stop the loops (keep-playing emitters) or kill the emitter; kill it when its sound has finished; otherwise follow the attached thing's interpolated position and update the sound
// Leaf: ?RenderUpdate@CThingSoundEmitter@@UAE_NPBVCInterpolationInfo@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00836AD0, 245 bytes, thiscall `ret 4`; CThingSoundEmitter vtable 0x01272C24 slot 21.
// Identity: Ego_r.pdb ?RenderUpdate@CThingSoundEmitter@@UAE_NPBVCInterpolationInfo@@@Z; CTCPhysicsBase::GetPosition(float) const and
//   CThing::GetPhysicsTC() const are Ego_r.pdb/FableWin.pdb names; the catalog's
//   "CThingFilter_IsUnconscious_Apply" is a label propagated onto the vtable slot.
// Callees: CThing::RenderUpdate 0x004C7460 (the base `return false`; the catalog's CThingFilter_IsUnconscious name is
//   folded onto it), CBaseIntelligentPointer::GetPItem 0x00A01B50, IS_THING_ALIVE<CIntelligentPointer<const CThing> >
//   0x0069CE20 (__fastcall, landed), CTCPhysicsBase::GetPosition(float) const 0x0049D150 (landed),
//   CThing::Kill(bool) 0x004C9B80, the sound object's virtual slots 11 (+0x2c), 14 (+0x38), 16 (+0x40), 19 (+0x4c).
// Layout: retail CThing (0x98 bytes): PhysicsTC +0x60, the Dead bit = bit 0 of +0x91 (Ego_r.pdb +0x70/+0xA1: the
//   PDB's CThing is 0x10 longer); CThingSoundEmitter as the landed ctor 0x008367B0 (PSoundEmitter +0x98,
//   AttachedToThing +0x9c, PAttachedThing +0x9d unaligned, ContinuePlayingAfterAttachedThingDeath +0xa5);
//   CInterpolationInfo.Current.WFInterpolate +4 (Ego_r.pdb).
// Shape: the whole body under `if (!Dead) { ... } return false;` (one shared return-false tail; early returns per test
//   shrink-wrap the pushes); `CThing::RenderUpdate(info) == true` (`cmp al,1`); IS_THING_ALIVE is a plain __fastcall
//   template that VC7.1 inlines at its first call only (the attach test) and calls out of line at the second; the
//   physics component through the inline CThing::GetPhysicsTC() const accessor (`mov eax,[eax+60h]` ... `mov ecx,eax`);
//   the position ASSIGNED to a local (`pos = ...GetPosition(t)`), so the 12 bytes are copied from the call's
//   temporary into the local passed to the sound object (initialising `pos` lets VC7.1 construct it in place).
// Headers: the shared classes and engine/ThingAlive.h; the copy of IS_THING_ALIVE this object holds equals 0x0069CE20 (`mov al,1` on the
//   fall-through path), which the former row-local template text did not give.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_INTERPOLATED_POSITION
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_CTOR
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_MEMBERS
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_OVERRIDES
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CInterpolationInfo.h"
#include "engine/CThingSoundEmitter.h"
#include "engine/ThingAlive.h"

bool CThingSoundEmitter::RenderUpdate(const CInterpolationInfo* info)
{
    if (!Dead) {
        if (CThing::RenderUpdate(info) == true)
            return true;
        if (AttachedToThing && !IS_THING_ALIVE(PAttachedThing)) {
            if (!ContinuePlayingAfterAttachedThingDeath) {
                Kill(true);
                return true;
            }
            PSoundEmitter->StopAllLoops();
        }
        if (!PSoundEmitter->IsPlaying()) {
            Kill(true);
            return true;
        }
        if (AttachedToThing && IS_THING_ALIVE(PAttachedThing)) {
            C3DVector pos;
            pos = PAttachedThing->GetPhysicsTC()->GetPosition(info->Current.WFInterpolate);
            PSoundEmitter->MovePos(pos);
        }
        PSoundEmitter->Update();
    }
    return false;
}