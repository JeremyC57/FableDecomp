// CCombatSequence_BattleCharge::IsValid() -- valid once more than ten seconds of logic frames have passed since the last use
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00908DA0, length 54 bytes (+ int3 padding).
// Callees: CMainGameComponent::GetCurrentWorldFrame on CMainGameComponent::Get() @ 0x013B86A0 (`mov ecx,[g] ; call 0x004167C8`,
// an incremental-link thunk onto GFGetCurrentFrame @ 0x0049D870).
// The frame difference is spilled to the one-dword frame for `fild`, divided by the integer logic frame
// rate @ 0x01375550 (`fidiv`, value 15) and compared with the float constant 10.0 @ 0x01237F0C; the
// bool is `test ah,41h` (not below-or-equal) behind `if (..) return true; return false;` (a bare
// `return cond;` widens to eax). m_frameOfLastUse is +0x28 in retail (PDB +0x2c, the base's
// 16-byte vector is 12 bytes here).
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/CMainGameComponent.h"

// NF166 (round 10, q11679 / q11691 / q11725): 0x01375550 (value 15) is ?ConstantFPS@CMainGameComponent@@1JA, declared in place in the
//   HEAD local CMainGameComponent model with its inline accessor GetConstantFPS() (the engine/CMainGameComponent.h spellings, as the
//   235 landed rows with the same local model); was the stand-in g_logicFramesPerSecond.

// Leaf: ?IsValid@CCombatSequence_BattleCharge@@UBE_NXZ
// Self + header port (agent BEH52, 2026-12-07, run uRS; landing beh51 DERIVED_skipped_conflict.txt): self_symbols.tsv still carried the HP7 pre-port
//   stand-in ?IsValid@CCombatSequence_BattleCharge_Retail@@UAE_NXZ (this row's Leaf has been the PDB spelling since HP7), which blocked the derived
//   vftable slot line; SELF_SYMBOLS.tsv now records the PDB self. The row-local CMainGameComponent model is replaced by engine/CMainGameComponent.h
//   (FABLE_RETAIL_CMAINGAMECOMPONENT + _WORLDFRAME: PMainGameComponent / ConstantFPS, the inline Get() / GetConstantFPS(), the out-of-line
//   GetCurrentWorldFrame 0x004167C8, as the landed 0x00909070 OnCreate of the same class); bytes unchanged.
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CCombatSequence_BattleCharge_Retail` replaced by the shared header
//   engine/CCombatSequence_BattleCharge.h (declaration line 33, virtual, opt-in FABLE_RETAIL_CCOMBATSEQUENCE_BATTLECHARGE_VIRTUAL_MODEL); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?IsValid@CCombatSequence_BattleCharge_Retail@@UAE_NXZ. Fields by offset: m_frameOfLastUse -> m_frameOfLastUse.
#define FABLE_RETAIL_CCOMBATSEQUENCE_BATTLECHARGE_VIRTUAL_MODEL
#include "engine/CCombatSequence_BattleCharge.h"

bool CCombatSequence_BattleCharge::IsValid() const
{
    long frames = CMainGameComponent::Get()->GetCurrentWorldFrame() - m_frameOfLastUse;
    if ((float)frames / CMainGameComponent::GetConstantFPS() > 10.0f)
        return true;
    return false;
}