// CInputEvent::CInputEvent(const CInputEvent& other) -- copy constructor of the 0x34-byte input event
// Leaf: ??0CInputEvent@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E4850, length 117 bytes. No callees.
// Layout (PDB): UInputEventData Data +0x00 (0x20-byte union: raw words, a key word, the joystick
// position + button, the mouse block at +0xc), DeviceType +0x20, DeviceNumber +0x24, Type +0x28,
// CurrentTime +0x2c, StartTime +0x30.
// Shape: retail copies word 0, then the whole union word by word, then re-copies the overlapping views
// (the 16-bit key, the joystick C2DVector + button byte, the mouse word at +0xc) and finally the
// scalars: a user-written copy constructor whose statements copy every union view in turn. The
// destination and source may alias, so VC7.1 keeps every redundant load/store.
// Header port (HP2, 2026-11-29; R3 debt of Codex row 0x009F57A0): this row defined the copy constructor strongly from a local model,
//   which clashed (LNK4006) with the pick-any COMDAT that engine/CInputEvent.h's FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY body gives every
//   includer (Codex 0x009F57A0's copy). The row now takes that shared body (Ego_r.pdb / FableWin.pdb ??0CInputEvent@@QAE@ABV0@@Z; the
//   UInputEventData copy of FABLE_RETAIL_INPUT_EVENT_UNION_PASS29 copies every union view in turn) and emits it pick-any (GOTCHAS nf86 /
//   nf88; the 0x004371A0 / 0x0041C780 / 0x00434740 placement form).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_INPUT_EVENT_UNION_PASS29
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_PASS31_CINPUTEVENT_COPY_BODY
#include <new>
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CInputEvent.h"
namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf86 / nf88): a placement copy through the header's inline copy constructor with inline
//   expansion switched off for this one helper, so this object emits the constructor out of line as a pick-any COMDAT (retail
//   0x009E4850 is that out-of-line copy). Internal to this TU (hashed name); never called.
#pragma inline_depth(0)
void ReferenceInputEventCopyCtor(void* where, const CInputEvent& other)
{
    new (where) CInputEvent(other);
}
#pragma inline_depth()
}
