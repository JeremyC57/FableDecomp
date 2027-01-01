// LHA::CEventPlayOptions::OverrideGainFaderSend(unsigned int index, bool set) -- set or clear bit `index` (of 16) in Params.GainSendFaders (+0x4c) and mark it as given in WhichGainSendFaders (+0x2a)
// Leaf: ?OverrideGainFaderSend@CEventPlayOptions@LHA@@QAEXI_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A8A0, 24 bytes, thiscall, `ret 8`.
// Name (proven): the method list of LHA::CEventPlayOptions in the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb; its order is the order of the functions
//   here (0x00C0A800..0x00C0A8C0), and parameter types, bits and members agree. No PDB has a symbol for it.
// Callee: SetMaskBit16 0x00C0AEE0 (`__fastcall`: ecx = index, dl = set, stack = the mask, then the touched mask); it forwards to SetMaskBit 0x00C0AE70 with a bit
//   count of 16, which ORs `1 << index` into the touched mask and sets or clears it in the mask.
// Callers: CSoundEmitterLH::PlaySoundEvent 0x00AABD50 and ::PlaySample 0x00AABF60, one call for every send fader.
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
#include "engine/LHA_CEventPlayOptions.h"

void __fastcall SetMaskBit16(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);   // 0x00C0AEE0

void LHA::CEventPlayOptions::OverrideGainFaderSend(unsigned int index, bool set)
{
    SetMaskBit16(index, set, &Params.GainSendFaders, &WhichGainSendFaders);
}
