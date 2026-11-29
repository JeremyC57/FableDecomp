// Leaf: ?SetDefaultValue@CAnimComponentSetCreatureMode@@UAEXXZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C005db420` replaced by the shared header
//   engine/CAnimComponentSetCreatureMode.h (declaration line 35, virtual, opt-in FABLE_RETAIL_ANIMCOMPONENT); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?SetDefaultValue@C005db420@@QAEXXZ. Fields by offset: f -> Mode.
#define FABLE_RETAIL_ANIMCOMPONENT
#include "engine/CAnimComponentSetCreatureMode.h"
void CAnimComponentSetCreatureMode::SetDefaultValue()
{ this->Mode = 0u; }