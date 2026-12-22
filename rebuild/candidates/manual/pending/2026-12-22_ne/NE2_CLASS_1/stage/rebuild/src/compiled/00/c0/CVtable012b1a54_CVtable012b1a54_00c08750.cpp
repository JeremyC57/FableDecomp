// LHA::CET::CET(CBank* bank, ETypes type, unsigned int numId) -- a numeric event key: type and id, no text, the bank
// Leaf: ??0CET@LHA@@QAE@PAVCBank@1@W4ETypes@01@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08750, 39 bytes, thiscall, `ret 0Ch`. Callers: 0x00A0B7C2, 0x00A0B87E, 0x00A0B92E (CSoundBankLH),
//   0x00AAC10A (CSoundEmitterLH).
// Name: Ego_r.pdb and FableWin.pdb hold the type record of LHA::CET with this constructor; the body stores its members and the one-slot vftable
//   0x012B1A54 (no RTTI). No PDB lists a function symbol of the class. Was the stand-in class CVtable_012b1a54.
#include "engine/LHA_CET.h"

LHA::CET::CET(CBank* bank, ETypes type, unsigned int numId)
    : NumType(type)
    , NumId(numId)
    , TextId(0)
    , Bank(bank)
{
}
