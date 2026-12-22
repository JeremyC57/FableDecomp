// CConstraintRepeat_00c38470::SetGain(float gain, float time) -- under the library's lock, ramp the channel's value to the gain over the given time
// Leaf: ?SetGain@CConstraintRepeat_00c38470@@UAEXMM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38600, 104 bytes, EH-framed for the scoped lock.
// Name: descriptive: slot 1 of the class table 0x012B53B0; the slot is SetGain(float, float) in the LHA::CChannel type records of Ego_r.pdb and FableWin.pdb. The class carries the address of its destructor.
// Callee: CRampedParam::SetTarget(float target, float rate, float time) 0x00C0B570 on the member at +0x0C.
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CConstraintRepeat_00c38470.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14

void CConstraintRepeat_00c38470::SetGain(float gain, float time)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_value.SetTarget(gain, 0.0f, time);
}
