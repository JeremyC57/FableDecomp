// NCreatureMode::CModeHoverBase::GetEffectName() const -- returns CCharString("")
// Leaf: ?GetEffectName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743DD0: push esi ; mov esi,[esp+8] ; push -1 ; push offset literal ; mov ecx,esi ; call CCharString::CCharString(const char*, long) ;
//   mov eax,esi ; pop esi ; ret 4 (thiscall, hidden result pointer; `this` unused).
// Identity: FableWin 0x024C08A0 (one PDB, used as proven) ?GetEffectName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ (protected const virtual); slot 14 of 0x01287D14 (CModeHoverBase), 0x012687AC (WalkInAllDirections) (rdata dwords; the uHN 0x00744040 / nWA 0x00744160 objects emit the slot by this spelling).
// Respell (agent BEH64, run uHS): was ?GetEffectName@CModeBase@NCreatureMode@@QAE?AVCCharString@@XZ (a made-up NCreatureMode::CModeBase). Class declared in the row (no shared header models it), the one virtual only.
// Port (agent DEF63, run hover1; PRIORITY beh71, the landing_beh68_uTD DEBT "~21 row-local CModeHoverBase models"): the row-local
//   NCreatureMode::CModeHoverBase -> the shared engine/NCreatureMode_CModeHoverBase.h (slot 14, protected const virtual, as declared there),
//   with the 0x00744160 macro set the header needs (CCHARSTRING .. CMODEBASE_VIRTUALS, CINTELLIGENTPOINTER, C3DVECTOR). Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/NCreatureMode_CModeHoverBase.h"
namespace NCreatureMode {
CCharString CModeHoverBase::GetEffectName() const
{
    return CCharString("", -1);
}
}
