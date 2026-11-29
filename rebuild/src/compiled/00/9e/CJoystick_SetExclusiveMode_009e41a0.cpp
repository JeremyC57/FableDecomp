// Leaf: ?SetExclusiveMode@CJoystick@@UAE_N_N@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C009e41a0` replaced by the shared header
//   engine/CJoystick.h (declaration line 47, virtual, opt-in FABLE_RETAIL_CJOYSTICK + FABLE_RETAIL_CJOYSTICK_VIRTUALS); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C009e41a0@@QAE_NH@Z. Fields by offset: none.
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#include "engine/CJoystick.h"
bool CJoystick::SetExclusiveMode(bool p0)
{ return true; }