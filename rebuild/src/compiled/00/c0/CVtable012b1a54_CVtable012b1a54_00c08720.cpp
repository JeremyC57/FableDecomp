// LHA::CET::CET(CBank* bank, const char* textId) -- a text event key: no number type and no number id (-1 / -1), the text and its bank
// Leaf: ??0CET@LHA@@QAE@PAVCBank@1@PBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08720, 34 bytes, thiscall, `ret 8`. Callers: 0x00A0BA85 (CSoundBankLH), 0x00AABECA (CSoundEmitterLH).
// Name: Ego_r.pdb and FableWin.pdb hold the type record of LHA::CET (0x14 bytes, one virtual, NumType / NumId / TextId / Bank) with this constructor.
//   The body stores exactly those members and the one-slot vftable 0x012B1A54 (no RTTI). No PDB lists a function symbol of the class.
//   Was the stand-in class CVtable_012b1a54.
// Shape: `or ecx,-1` feeds both -1 stores ahead of the vftable store.
#include "engine/LHA_CET.h"

LHA::CET::CET(CBank* bank, const char* textId)
    : NumType(-1)
    , NumId(-1)
    , TextId(textId)
    , Bank(bank)
{
}
