// CJoystick::CInitRumble::CInitRumble(float, float, float, float, bool) -- four float arguments and one byte copied into a 20-byte record
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A92B0, length 39 bytes.
// Leaf: ??0CInitRumble@CJoystick@@QAE@MMMM_N@Z
// Callees: none. `ret 14h` = five argument slots (the byte is passed in a full slot and read with `mov cl`);
// the loads alternate between ecx and edx (the scheduler pipelines the copy). Name: Ego_r.pdb
// and FableWin.pdb.
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT                 // the header's nested CInitRumble
// Home: the header has the body inline (FABLE_RETAIL_CJOYSTICK_INITRUMBLE_BODY_PASS26), because retail expands it in other units; this is its COMDAT copy.
#define FABLE_RETAIL_CJOYSTICK_INITRUMBLE_BODY_PASS26
#include <new>
#include "engine/CJoystick.h"

namespace {
// Fidelity: scaffolding, not retail. Makes the compiler write the inline constructor out. Internal to this TU, never called.
void EmitConstructor(void* where) { new (where) CJoystick::CInitRumble(0.0f, 0.0f, 0.0f, 0.0f, false); }
}
