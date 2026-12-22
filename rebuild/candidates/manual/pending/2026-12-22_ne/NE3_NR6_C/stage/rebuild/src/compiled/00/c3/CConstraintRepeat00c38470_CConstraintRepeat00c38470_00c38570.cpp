// CConstraintRepeat_00c38470::CConstraintRepeat_00c38470(CProgram_00c38470* program, void* target, float value) -- EH-framed constructor: stores the program and target, clears the interpolated value's angle flag, builds the +0x40 slot, resets the value, then registers with the program's update registry (+8) and its owner's constraint registry (+0x40), both virtual slot 9
// Name: the base is LHA::CChannel (Ego_r / FableWin type record), whose destructor 0x00C383A0 the clean-up code calls.
// Leaf: ??0CConstraintRepeat_00c38470@@QAE@PAUCProgram_00c38470@@PAXM@Z
// Vendor naming wave V1 (one address, one name): 0x00C0B510 ?SetImmediate@CRampedParam@@QAEXM@Z (was ?Reset@CInterpolatedFloat@@QAEXM@Z); 0x00C2C6B0 ??0CFlagOverride@@QAE@XZ (was ??0CConstraintSlot_00c38470@@QAE@XZ)
// Flags: /EHsc
// Label: manifest "Matrix_Rotation::Constructor" is propagated; the vtable 0x012B53B0 and the unwind map (state 0 -> base dtor 0x00C383A0, state 1 -> +0x40 slot dtor 0x00C147D0) tie it to the landed destructor 0x00C38470 (same class model). Sole caller 0x00C2C895 allocates 0x4c bytes.
#define FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_DECLARED
#include "libpk/CConstraintRepeat_00c38470.h"

CConstraintRepeat_00c38470::CConstraintRepeat_00c38470(CProgram_00c38470* program, void* target, float value)
    : m_pProgram(program), m_pTarget(target)
{
    m_value.SetImmediate(value);
    m_pProgram->m_updates.Add(this);
    m_pProgram->m_pOwner->m_constraints.Add(this);
}