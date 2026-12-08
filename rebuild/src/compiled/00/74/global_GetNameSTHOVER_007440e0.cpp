// NCreatureMode::CModeHoverNormal::GetAnimPrefix() const -- returns CCharString("ST_HOVER_")
// Leaf: ?GetAnimPrefix@CModeHoverNormal@NCreatureMode@@MBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007440E0: push esi ; mov esi,[esp+8] ; push -1 ; push offset literal ; mov ecx,esi ; call CCharString::CCharString(const char*, long) ;
//   mov eax,esi ; pop esi ; ret 4 (thiscall, hidden result pointer; `this` unused).
// Identity: Ego_r 0x00756CE0 + FableWin 0x024C05E0 ?GetAnimPrefix@CModeHoverNormal@NCreatureMode@@MBE?AVCCharString@@XZ (protected const virtual); slot 12 of 0x012687FC (rdata dwords; the uHN 0x00744040 / nWA 0x00744160 objects emit the slot by this spelling).
// Respell (agent BEH64, run uHS): was ?GetName_STHOVER@global_Methods@@QAE?AVCCharString@@XZ (a made-up global_Methods stand-in). Class declared in the row (no shared header models it), the one virtual only.
#include "fable_string.h"
namespace NCreatureMode {
class CModeHoverNormal {
protected:
    virtual CCharString GetAnimPrefix() const;
};
CCharString CModeHoverNormal::GetAnimPrefix() const
{
    return CCharString("ST_HOVER_", -1);
}
}
