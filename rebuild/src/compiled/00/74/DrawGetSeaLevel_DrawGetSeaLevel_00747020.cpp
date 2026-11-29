// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00747020` replaced by the shared header
//   engine/CTCStealth.h (declaration line 88, opt-in FABLE_RETAIL_DEF_CLASS_BASE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00747020@@QAEMXZ. Fields by offset: f -> MaxSneakingSpeed.
//   Prerequisite includes (unknown types of the header alone): engine/C3DVector.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/C3DVector.h"
#include "engine/CTCStealth.h"
// Leaf: ?GetSneakingSpeed@CTCStealth@@QBEMXZ
float CTCStealth::GetSneakingSpeed() const
{ return this->MaxSneakingSpeed; }