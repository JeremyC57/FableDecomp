// CInputTypeMouseButtonEvent::IsInputTypeWithMouseButton(long button) -- whether this event's button word (+4) is the given one
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00447A90, length 32 bytes.
// The manifest leaf is `vfunc_7`. Shape: `xor eax,eax ; cmp ; sete al`, `ret 4`.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/00447a90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsInputTypeWithMouseButton@CInputTypeMouseButtonEvent@@UBE_NW4EMouseButtonControl@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
bool CInputTypeMouseButtonEvent::IsInputTypeWithMouseButton(EMouseButtonControl button) const {return Button==button;}
