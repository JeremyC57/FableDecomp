// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C004fb320` replaced by the shared header
//   engine/CWorldMap.h (declaration line 70, opt-in FABLE_RETAIL_CWORLDMAP + FABLE_RETAIL_CWORLDMAP_WORLDLOAD); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C004fb320@@QAEXHH@Z. Fields by offset: none.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_WORLDLOAD
#include "engine/CWorldMap.h"
// Leaf: ?CreateStaticMaps@CWorldMap@@QAEXABVCWideString@@AAVCIEngine@@@Z
void CWorldMap::CreateStaticMaps(const CWideString & p0, CIEngine & p1)
{ }