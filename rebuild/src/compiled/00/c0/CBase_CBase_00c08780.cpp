// LHA::CET::~CET() -- nothing to release: VC7.1 only stores the vftable 0x012B1A54 back
// Leaf: ??1CET@LHA@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C08780, 7 bytes, thiscall. Callers: the four CSoundBankLH and two CSoundEmitterLH bodies that build a key on the
//   stack, and the deleting destructor 0x00C08790.
// Name: Ego_r.pdb and FableWin.pdb hold the type record of LHA::CET with this virtual destructor. Was ??1T@@QAE@XZ.
// TU: retail keeps this destructor out of line in the deleting destructor (`call 0x00C08780`), so automatic inlining is off for this definition (the
//   landed form of ~CCodaObject 0x00C4CF40).
#include "engine/LHA_CET.h"
#pragma auto_inline(off)

LHA::CET::~CET()
{
}
#pragma auto_inline(on)
