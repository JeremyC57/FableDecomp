// CSoundEvent::SetUserPitch(float value) -- settle the state, store the value in the parameter block and mark it dirty (bit 1) when it changed
// Leaf: ?SetUserPitch@CSoundEvent@@QAEXM@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C20720 ?CheckState@CSoundEvent@@QAEXJ@Z (was ?ChangeState@CSoundEvent@@QAEXJ@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c20c50, 38 bytes, thiscall, `ret 4`.
// Identity (descriptive): it stores through the parameter-block setter 0x00C344D0 (float compare-and-set of params+0x38, event+0x70) and sets dirty bit 1; the describer 0x00C21040 does not print this field, so the method is named by its event offset; callers 0x00C20F60 region and 0x00C213C0. libpk: no PDB, no RTTI; CSoundEvent / ChangeState are the landed descriptive names
//   (CSoundEvent::CountInto 0x00C20F60).
// Callees: CSoundEvent::ChangeState(long) 0x00C20720 (-1 = no change), CQuadHolder::SetUserPitch 0x00C344D0 (thiscall on the
//   block at +0x38; nonzero when the value changed).
// Shape (family L125): `push -1` before `mov esi,ecx`, the argument passed straight through, `or dword ptr [esi+0A8h],1`.
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundPosition.h"

void CSoundEvent::SetUserPitch(float pitch)
{
    CheckState(-1);
    if (PositionHolder.SetUserPitch(pitch))
        Dirty |= 1;
}
