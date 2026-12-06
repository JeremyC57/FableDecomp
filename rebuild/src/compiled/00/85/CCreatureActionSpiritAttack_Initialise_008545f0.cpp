// CCreatureAction_SpiritAttack::Initialise() -- the base CCreatureActionBase::Initialise, then the attack's total time: 0.7 s of world frames
//   (TotalTime = (long)((float)CMainGameComponent::GetConstantFPS() * 0.7f))
// Leaf: ?Initialise@CCreatureAction_SpiritAttack@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008545F0, 30 bytes: `push esi; mov esi,ecx; call 0x00694D10; fild [0x01375550]; fmul dword [0x01255318]
//   (0.7f); call __ftol2; mov [esi+10h],eax; pop esi; ret` -- virtual, retail vftable 0x01275D74 slot 12.
// Identity: Ego_r.pdb + FableWin.pdb ?Initialise@CCreatureAction_SpiritAttack@@UAEXXZ (FableWin 0x0287A970: base Initialise, GetConstantFPS,
//   `* 0.7`, ftol, store [this+10h]). Base: ?Initialise@CCreatureActionBase@@UAEXXZ 0x00694D10 (landed, PDB self). +0x10 = CCreatureActionBase::
//   TotalTime (Ego_r.pdb layout, engine/CCreatureActionBase.h). 0x01375550 = ?ConstantFPS@CMainGameComponent@@1JA through the inline static
//   accessor ?GetConstantFPS@CMainGameComponent@@SIJXZ (Ego_r + FableWin); 0x01255318 = the float literal 0.7f (0x3F333333, __real@3f333333).
// BEH5 respell run (spiritinit, 2026-12-06; NAME_FIXES_QUEUE `PRIORITY beh4`): the row-local stand-in class CCreatureAction_SpiritAttack_Methods
//   (self ?Initialise@CCreatureAction_SpiritAttack_Methods@@UAEXXZ) ported onto engine/CCreatureAction_SpiritAttack.h's ctorref opt-in
//   (_TYPED + _CTOR, which declares Initialise for vftable slot 12), the base call `SpiritHelper()` (extern "C" stand-in bound as _SpiritHelper)
//   spelled as the qualified base call it is, the stand-in global g_spiritMul (?g_spiritMul@@3MA) as the literal 0.7f, field10 as TotalTime,
//   and the row-local CMainGameComponent as engine/CMainGameComponent.h (same inline accessor). Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_TYPED
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_CTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_SpiritAttack.h"
#include "engine/CMainGameComponent.h"

void CCreatureAction_SpiritAttack::Initialise()
{
    CCreatureActionBase::Initialise();
    TotalTime = (long)((float)CMainGameComponent::GetConstantFPS() * 0.7f);
}
