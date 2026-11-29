// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00a23ce0` replaced by the shared header
//   engine/C3DAnimationInfo.h (declaration line 55, opt-in FABLE_RETAIL_C3DANIMATIONINFO + FABLE_RETAIL_C3DANIMATIONINFO_BUILD); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00a23ce0@@QAEMXZ. Fields by offset: f -> NonLoopingDuration.
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#include "engine/C3DAnimationInfo.h"
// Leaf: ?GetNonLoopingDuration@C3DAnimationInfo@@QBEMXZ
float C3DAnimationInfo::GetNonLoopingDuration() const
{ return this->NonLoopingDuration; }