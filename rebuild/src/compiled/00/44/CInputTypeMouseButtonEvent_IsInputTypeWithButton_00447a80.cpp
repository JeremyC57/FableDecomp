// Constant-return member: returns false. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/00447a80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsInputTypeWithButton@CInputTypeMouseButtonEvent@@UBE_NW4EXboxControllerButton@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
bool CInputTypeMouseButtonEvent::IsInputTypeWithButton(EXboxControllerButton button) const {return false;}
