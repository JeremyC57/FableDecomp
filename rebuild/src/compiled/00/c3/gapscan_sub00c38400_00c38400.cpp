// CConstraintRepeat_00c38470::GetMixerConfiguration() -- the address of the flag override at +0x40
// Leaf: ?GetMixerConfiguration@CConstraintRepeat_00c38470@@UAEPAXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38400.
// Name: descriptive: slot 2 of the class table 0x012B53B0; the slot is GetMixerConfiguration in the LHA::CChannel type records of Ego_r.pdb and FableWin.pdb. The class carries the address of its destructor.
#include "libpk/CConstraintRepeat_00c38470.h"

void* CConstraintRepeat_00c38470::GetMixerConfiguration()
{
    return &m_slot;
}
