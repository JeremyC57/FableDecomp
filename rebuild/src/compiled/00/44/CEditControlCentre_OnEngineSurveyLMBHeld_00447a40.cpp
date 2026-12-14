// CInputTypeMouseButtonEvent::CInputTypeMouseButtonEvent(EMouseButtonControl button, const C2DVector& direction) -- store the vftable, the
//   mouse button and the control direction
// Leaf: ??0CInputTypeMouseButtonEvent@@QAE@W4EMouseButtonControl@@ABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00447A40, 33 bytes, `ret 8`; stores vftable 0x012318C8 (RTTI .?AVCInputTypeMouseButtonEvent@@).
// Identity (two sources): FableWin.pdb 0x01A98580 ??0CInputTypeMouseButtonEvent@@QAE@W4EMouseButtonControl@@ABVC2DVector@@@Z; the vftable it
//   stores is CInputTypeMouseButtonEvent's (slot 0 0x00447AB0 its ??_G); Codex pass 33 row 0x00446EF0 CGamePlayerInterface::SetControlScheme
//   calls it with a fresh 0x10-byte block (Codex pass 33 respell unit, text unchanged).
// Pass 33 rows kit g44 (2026-12-14): respelt from the stand-in free function ?OnEngineSurveyLMBHeld@@YIPAUObj@@PAU1@PAX1PAUPayload@@@Z
//   (catalog CEditControlCentre::OnEngineSurveyLMBHeld, a propagated label; row-local Obj / Payload structs and a stand-in vftable global)
//   onto engine/CInputTypeMouseButtonEvent.h. Was: the stand-in body (11 lines).
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"

CInputTypeMouseButtonEvent::CInputTypeMouseButtonEvent(EMouseButtonControl button,const C2DVector& direction) : Button(button),ControlDirection(direction) {}
