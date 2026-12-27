// LHA::CInitialiseMusicOptions::SetGainSendFader(unsigned int fader, bool enable) -- set or clear the fader's bit in GainSendFaders through SetMaskBit16
// Leaf: ?SetGainSendFader@CInitialiseMusicOptions@LHA@@QAEXI_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C087C0, length 19 bytes.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the self was ?SetChannel@CSoundSystemConfig@@QAEXK_N@Z. FableWin.pdb and Ego_r.pdb hold the member of LHA::CInitialiseMusicOptions;
//   this one edits the word at +0x00, GainSendFaders. The only caller 0x00A3EF00 passes each set bit of the setup's channel mask.
// Callees: ?SetMaskBit16@@YIXK_NPAG1@Z 0x00C0AEE0 (`__fastcall`: the bit in ecx, the flag in dl, the word and 0 on the stack, `ret 8`).
#define FABLE_RETAIL_LHA_CINITIALISEMUSICOPTIONS_CTOR
#include "engine/LHA_CSystem.h"
void __fastcall SetMaskBit16(unsigned long bit, bool set, unsigned short* words, unsigned short* touched);   // 0x00C0AEE0

void LHA::CInitialiseMusicOptions::SetGainSendFader(unsigned int fader, bool enable)
{
    SetMaskBit16(fader, enable, &GainSendFaders, 0);
}
