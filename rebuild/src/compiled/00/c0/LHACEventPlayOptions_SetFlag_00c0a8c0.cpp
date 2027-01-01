// LHA::CEventPlayOptions::OverridePitchFaderSend(unsigned int index, bool set) -- set or clear bit `index` (of 8) in Params.PitchSendFaders (+0x4e) and mark it as given in WhichPitchSendFaders (+0x2c)
// Leaf: ?OverridePitchFaderSend@CEventPlayOptions@LHA@@QAEXI_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A8C0, 24 bytes, thiscall, `ret 8`.
// Name (proven): the method list of LHA::CEventPlayOptions in the type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb; its order is the order of the functions
//   here (0x00C0A800..0x00C0A8C0), and parameter types, bits and members agree. No PDB has a symbol for it.
// Callee: SetMaskBit8 0x00C0AF00 (`__fastcall`: ecx = index, dl = set, stack = the mask, then the touched mask); it forwards to SetMaskBit 0x00C0AE70 with a bit
//   count of 8, which ORs `1 << index` into the touched mask and sets or clears it in the mask.
// Callers: CSoundEmitterLH::PlaySoundEvent 0x00AABD50 and ::PlaySample 0x00AABF60, one call for every send fader.
#define FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
#include "engine/LHA_CEventPlayOptions.h"

void __fastcall SetMaskBit8(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);   // 0x00C0AF00

void LHA::CEventPlayOptions::OverridePitchFaderSend(unsigned int index, bool set)
{
    SetMaskBit8(index, set, &Params.PitchSendFaders, &WhichPitchSendFaders);
}
