// CFlagOverride::SetPitchFaderSend(unsigned int, bool) -- under the library's lock, sets or clears one fader's pitch bit and marks the fader as set here
// Leaf: ?SetPitchFaderSend@CFlagOverride@@UAEXI_N@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C600, 105 bytes.
// Identity: SetPitchFaderSend, slot 1 of LHA::CMixerConfiguration (type records of FableWin.pdb and Ego_r.pdb); the class name is descriptive. Table 0x012B4630.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?GetLeafDataFromWindow@CTCCameraPointFixedPoint_00c2c600@@QAEXPAX_N@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14
void __fastcall SetMaskBit8(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);   // 0x00C0AF00

void CFlagOverride::SetPitchFaderSend(unsigned int fader, bool on)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    SetMaskBit8(fader, on, &m_pitchValue, &m_pitchMask);
}
