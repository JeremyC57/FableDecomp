// Leaf: ?IsTimingCritical@CAIStateGroup_ApprenticeHero@@MBE_NXZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C_008fe87c` replaced by the shared header
//   engine/CAIStateGroup_ApprenticeHero.h (declaration line 44, virtual, opt-in FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C_008fe87c@@QAEEXZ. Fields by offset: f -> Critical.
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#include "engine/CAIStateGroup_ApprenticeHero.h"
bool CAIStateGroup_ApprenticeHero::IsTimingCritical() const
{ return this->Critical; }