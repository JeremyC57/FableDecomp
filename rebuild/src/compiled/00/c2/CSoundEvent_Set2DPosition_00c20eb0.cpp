// CSoundEvent::Set2DPosition(float pan) -- settle the state, store the value in the parameter block and mark it dirty (bit 4) when it changed
// Leaf: ?Set2DPosition@CSoundEvent@@QAEXM@Z
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C20720 ?CheckState@CSoundEvent@@QAEXJ@Z (was ?ChangeState@CSoundEvent@@QAEXJ@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c20eb0, 38 bytes, thiscall, `ret 4`.
// Identity (descriptive): it stores through 0x00C34580 (float compare-and-set of params+0x28, event+0x60), the value the describer 0x00C21040 prints as "2D("; dirty bit 4; callers 0x00C21360 and 0x00C213C0. libpk: no PDB, no RTTI; CSoundEvent / ChangeState are the landed descriptive names
//   (CSoundEvent::CountInto 0x00C20F60).
// Callees: CSoundEvent::ChangeState(long) 0x00C20720 (-1 = no change), CQuadHolder::Set2DPosition 0x00C34580 (thiscall on the
//   block at +0x38; nonzero when the value changed).
// Shape (family L125): `push -1` before `mov esi,ecx`, the argument passed straight through, `or dword ptr [esi+0A8h],4`.
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundPosition.h"

void CSoundEvent::Set2DPosition(float pan)
{
    CheckState(-1);
    if (PositionHolder.Set2DPosition(pan))
        Dirty |= 4;
}
