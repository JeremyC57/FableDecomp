// CCombatSequence_TrollOpeningGroundPound::OnStart() -- schedule the next happening fifteen seconds of logic frames from now
// Naming wave 18: the global stand-in g_logicFramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00907670, length 40 bytes (+ int3 padding).
// Callees: GFGetCurrentFrame @ 0x0049D870 (`__fastcall`, no arguments), the compiler's __ftol2 @ 0x00BFEA70.
// The frame is parked in the one-dword frame while the FPU forms `(float)CMainGameComponent::GetConstantFPS() * 15.0f`
// (`fild [g] ; fmul [__real]`), adds the frame as the right operand (`fiadd`: the frame is the second
// summand in the source, VC7.1 still evaluates the call first) and the sum is truncated to the long member at
// +0x28 (PDB WFNextHappen +0x2c; the base's 16-byte vector is 12 bytes in retail).
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"

// Leaf: ?OnStart@CCombatSequence_TrollOpeningGroundPound@@UAEXXZ
// Self + header port (agent BEH52, 2026-12-07, run uRS; landing beh51 DERIVED_skipped_conflict.txt): self_symbols.tsv still carried the HP7 pre-port
//   stand-in ?OnStart@CCombatSequence_TrollOpeningGroundPound_Retail@@UAEXXZ (this row's Leaf has been the PDB spelling since HP7), which blocked the
//   derived vftable slot line; SELF_SYMBOLS.tsv now records the PDB self. The row-local CWorld / CMainGameComponent models are replaced by
//   engine/CWorld.h (static __fastcall ?GetFrame@CWorld@@SIJXZ 0x0049D870) and engine/CMainGameComponent.h (ConstantFPS, the inline
//   GetConstantFPS()); bytes unchanged.
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CCombatSequence_TrollOpeningGroundPound_Retail` replaced by the shared header
//   engine/CCombatSequence_TrollOpeningGroundPound.h (declaration line 36, virtual, opt-in FABLE_RETAIL_CCOMBATSEQUENCE_TROLLOPENINGGROUNDPOUND_VIRTUAL_MODEL); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?OnStart@CCombatSequence_TrollOpeningGroundPound_Retail@@UAEXXZ. Fields by offset: WFNextHappen -> WFNextHappen.
#define FABLE_RETAIL_CCOMBATSEQUENCE_TROLLOPENINGGROUNDPOUND_VIRTUAL_MODEL
#include "engine/CCombatSequence_TrollOpeningGroundPound.h"

void CCombatSequence_TrollOpeningGroundPound::OnStart()
{
    long frame = CWorld::GetFrame();
    WFNextHappen = CMainGameComponent::GetConstantFPS() * 15.0f + frame;
}