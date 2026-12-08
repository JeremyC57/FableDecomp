// NCreatureMode::CModeHoverBase::GetEffectName() const -- returns CCharString("")
// Leaf: ?GetEffectName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743DD0: push esi ; mov esi,[esp+8] ; push -1 ; push offset literal ; mov ecx,esi ; call CCharString::CCharString(const char*, long) ;
//   mov eax,esi ; pop esi ; ret 4 (thiscall, hidden result pointer; `this` unused).
// Identity: FableWin 0x024C08A0 (one PDB, used as proven) ?GetEffectName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ (protected const virtual); slot 14 of 0x01287D14 (CModeHoverBase), 0x012687AC (WalkInAllDirections) (rdata dwords; the uHN 0x00744040 / nWA 0x00744160 objects emit the slot by this spelling).
// Respell (agent BEH64, run uHS): was ?GetEffectName@CModeBase@NCreatureMode@@QAE?AVCCharString@@XZ (a made-up NCreatureMode::CModeBase). Class declared in the row (no shared header models it), the one virtual only.
#include "fable_string.h"
namespace NCreatureMode {
class CModeHoverBase {
protected:
    virtual CCharString GetEffectName() const;
};
CCharString CModeHoverBase::GetEffectName() const
{
    return CCharString("", -1);
}
}
