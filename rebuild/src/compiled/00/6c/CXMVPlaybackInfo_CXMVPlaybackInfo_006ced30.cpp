// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C006ced30` replaced by the shared header
//   engine/CTCWife.h (declaration line 192, opt-in FABLE_RETAIL_CTCWIFE + FABLE_RETAIL_CTCWIFE_ONHERORETURNTOREGION); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C006ced30@@QAEXXZ. Fields by offset: f -> CourtingBlocked.
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCWIFE_ONHERORETURNTOREGION
#include "engine/CTCWife.h"
// Leaf: ?OnHeroReturnToRegion@CTCWife@@QAEXXZ
void CTCWife::OnHeroReturnToRegion()
{ this->CourtingBlocked = 0u; }