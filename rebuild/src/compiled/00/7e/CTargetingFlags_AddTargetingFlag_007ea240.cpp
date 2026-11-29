// Retail 0x007EA240. Load / or / store against the flag word at +0x0C.
// Leaf: ?AddTargetingFlag@CTCTargeted@@QAEXW4ETargetingType@@@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CTargetingFlags` replaced by the shared header
//   engine/CTCTargeted.h (declaration line 54, opt-in FABLE_RETAIL_CTCTARGETED + FABLE_RETAIL_DEF_CLASS_BASE); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?AddTargetingFlag@CTargetingFlags@@QAEXI@Z. Fields by offset: m_targetingFlags -> TargetingFlags.
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCTargeted.h"

void CTCTargeted::AddTargetingFlag(ETargetingType flag)
{
    TargetingFlags = TargetingFlags | flag;
}