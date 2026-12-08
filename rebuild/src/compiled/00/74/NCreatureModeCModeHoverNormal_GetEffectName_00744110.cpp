// NCreatureMode::CModeHoverNormal::GetEffectName() const -- returns CCharString("FLIGHT")
// Leaf: ?GetEffectName@CModeHoverNormal@NCreatureMode@@MBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744110: push esi ; mov esi,[esp+8] ; push -1 ; push offset literal ; mov ecx,esi ; call CCharString::CCharString(const char*, long) ;
//   mov eax,esi ; pop esi ; ret 4 (thiscall, hidden result pointer; `this` unused).
// Identity: Ego_r 0x00756D00 + FableWin 0x024C0640 ?GetEffectName@CModeHoverNormal@NCreatureMode@@MBE?AVCCharString@@XZ (protected const virtual); slot 14 of 0x012687FC (rdata dwords; the uHN 0x00744040 / nWA 0x00744160 objects emit the slot by this spelling).
// Respell (agent BEH64, run uHS): was ?GetEffectName@CModeHoverNormal@NCreatureMode@@QAE?AVCCharString@@XZ (public non-virtual, where both PDBs have the protected const virtual). Class declared in the row (no shared header models it), the one virtual only.
#include "fable_string.h"
namespace NCreatureMode {
class CModeHoverNormal {
protected:
    virtual CCharString GetEffectName() const;
};
CCharString CModeHoverNormal::GetEffectName() const
{
    return CCharString("FLIGHT", -1);
}
}
