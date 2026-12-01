// C3DAnimation2::GetMovementAtTime(float time) const -- the animation's root movement at a time: the linear movement vector scaled by the clamped time fraction, plus the movement track's keyframe position
// Leaf: ?GetMovementAtTime@C3DAnimation2@@UBE?AVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A4E150, 256 bytes (`ret 8`: hidden C3DVector result + time).
// Callees: C3DAnimationSequenceData::GetKeyframeInterpolate(C3DKeyframe*, float) 0x00A4DEA0; 0.0f pool 0x0122DEDC.
// Shape: Duration is loaded first and kept on the x87 stack; time is clamped in its own argument slot
// (`< 0` = `test ah,5 ; jp`, `> duration` = `test ah,41h ; jne`, the `fst` stores the duration);
// the result starts at zero, a positive duration adds MovementVector * (time / duration) (the fraction a
// named float spilled to [esp]); with a movement track the interpolated keyframe position is added
// (`fld key ; fadd sum` for all three terms: the operator+= copies the source components into named float
// locals first -- a plain `X += o.X` body commutes the X term to `fld sum ; fadd key`).
// Layout: C3DAnimationStats base (Ego_r.pdb): Duration +0x0C, LoopFlag +0x10, MovementFlag +0x11,
// MovementVector +0x12 (2-byte packed); retail C3DAnimation2 MovementTrack +0x40 (PDB +0x44, landed 0x00A4E100).
// NF563 (2026-12-01, NF554-1 slot-named row, slot 3 of vftable 0x0129D548, RTTI .?AVC3DAnimation2@@): onto engine/C3DAnimation2.h (declaration
//   line 104, public virtual const) in the include recipe of the landed slot 6 row 0x00A4E300 (GetDeltaMovement), with C3DAnimationStats' TIMINGEVENTS branch (Duration reachable from the derived class) as 0x00A50C20; Ego_r.pdb / FableWin.pdb
//   ?GetMovementAtTime@C3DAnimation2@@UBE?AVC3DVector@@M@Z. Second check (NF542-2): Ego_r's twin 0x00BA3E40 calls
//   ?GetKeyframeInterpolate@C3DAnimationSequenceData@@QBEXAAVC3DKeyframe@@M@Z once, as retail; Ego_r's vftable 0x010C0338 has retail's slot
//   order (2 GetMovementOffsetAtTime, 4 HasRotation, 5 GetRotationAtTime, 6 GetDeltaMovement agree_pdb by name).
//   Was the row-local stand-in ?GetMovementAtTime@C3DAnimation2@@QBE?AVC3DVector@@M@Z.
#include "fable_compiler.h"
#include <stddef.h>
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DANIMATIONSTATS_MOVEMENTVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATS_TIMINGEVENTS
#define FABLE_RETAIL_C3DANIMATIONSEQUENCE_GETKEYFRAME
#define FABLE_RETAIL_C3DKEYFRAME_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DKeyframe.h"
#include "engine/C3DAnimation2.h"

C3DVector C3DAnimation2::GetMovementAtTime(float time) const
{
    float duration = Duration;
    if (time < 0.0f)
        time = 0.0f;
    else if (time > duration)
        time = duration;
    C3DVector movement(0.0f, 0.0f, 0.0f);
    if (duration > 0.0f) {
        C3DVector vector = GetMovementVector();
        float fraction = time / duration;
        movement = vector * fraction;
    }
    if (MovementTrack.Get()) {
        C3DKeyframe keyframe;
        MovementTrack->GetKeyframeInterpolate(keyframe, time);
        C3DVector position = keyframe.GetPosition();
        float x = position.X;
        float y = position.Y;
        float z = position.Z;
        movement.X += x;
        movement.Y += y;
        movement.Z += z;
    }
    return movement;
}
