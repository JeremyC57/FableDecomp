// Constant-return member: returns 0x1. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/00447a70 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetType@CInputTypeMouseButtonEvent@@UBE?AW4EInputType@NControlSystem@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
NControlSystem::EInputType CInputTypeMouseButtonEvent::GetType()const{
    return NControlSystem::INPUT_TYPE_MOUSE_BUTTON;
}
