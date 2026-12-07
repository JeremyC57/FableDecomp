// CCombatSequence2StrikeCombo::GetName() const -- the sequence's name, CCharString("COMBAT_SEQUENCE_TWO_STRIKE") into the hidden result
// Leaf: ?GetName@CCombatSequence2StrikeCombo@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B4F10, 22 bytes, thiscall, ret 4. Identity: slot 2 of vftable 0x0127A0CC; Ego_r + FableWin
//   ?GetName@CCombatSequence2StrikeCombo@@UBE?AVCCharString@@XZ (the sibling 0x008B5410 form).
// Port + respell (agent BEH46, 2026-12-07, run uDG): was the made-up free __fastcall @CCombatSequence2StrikeCombo_GetName@12 over a row-local
//   CCharString; now the virtual member on engine/CCombatSequence2StrikeCombo.h (VIRTUAL_MODEL) with fable_string.h's CCharString(const char*, long = -1)
//   ??0CCharString@@QAE@PBDJ@Z 0x0099EBF0. Needed by the 0x008B4F50 ??_G port (its emitted vtable binds slot 2 here).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCE2STRIKECOMBO_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CCombatSequence2StrikeCombo.h"

CCharString CCombatSequence2StrikeCombo::GetName() const
{
    return CCharString("COMBAT_SEQUENCE_TWO_STRIKE");
}
