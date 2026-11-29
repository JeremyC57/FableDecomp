// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C_00733230` replaced by the shared header
//   engine/CTCCombat.h (declaration line 210, opt-in FABLE_RETAIL_CTCCOMBAT + FABLE_RETAIL_CTCCOMBAT_HP7_DECLS + FABLE_RETAIL_DEF_CLASS_BASE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C_00733230@@QAEXE@Z. Fields by offset: f -> StartingToBlock.
//   Prerequisite includes (unknown types of the header alone): engine/ECombatAbilityDataType.h.
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_HP7_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
// Leaf: ?SetStartingToBlock@CTCCombat@@QAEX_N@Z
void CTCCombat::SetStartingToBlock(bool v)
{ this->StartingToBlock = v; }