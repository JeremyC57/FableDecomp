// CFlagOverride::SetGainFaderSend(unsigned int, bool) -- under the library's lock, sets or clears one fader's gain bit and marks the fader as set here
// Leaf: ?SetGainFaderSend@CFlagOverride@@UAEXI_N@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C590, 105 bytes.
// Identity: SetGainFaderSend, slot 0 of LHA::CMixerConfiguration (type records of FableWin.pdb and Ego_r.pdb); the class name is descriptive. Table 0x012B4630.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?GetLeafDataFromWindow@CTCCameraPointFixedPoint_00c2c590@@QAEXPAX_N@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14
void __fastcall SetMaskBit16(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);   // 0x00C0AEE0

void CFlagOverride::SetGainFaderSend(unsigned int fader, bool on)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    SetMaskBit16(fader, on, &m_gainValue, &m_gainMask);
}
