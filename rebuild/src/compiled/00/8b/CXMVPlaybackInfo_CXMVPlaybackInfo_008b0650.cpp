// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C008b0650` replaced by the shared header
//   engine/CCombatSequenceBase.h (declaration line 11, virtual, opt-in FABLE_RETAIL_COMBAT_SEQUENCE_SELECTION_PASS27); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C008b0650@@QAEXXZ. Fields by offset: f -> CreateCalled.
#define FABLE_RETAIL_COMBAT_SEQUENCE_SELECTION_PASS27
#include "engine/CCombatSequenceBase.h"
// Leaf: ?OnCreate@CCombatSequenceBase@@UAEXXZ
void CCombatSequenceBase::OnCreate()
{ this->CreateCalled = 1u; }