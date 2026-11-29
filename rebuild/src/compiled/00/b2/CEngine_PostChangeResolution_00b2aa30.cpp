// Leaf: ?PostChangeResolution@CEngine@@UAE_NKKK@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C00b2aa30` replaced by the shared header
//   engine/CEngine.h (declaration line 139, virtual, opt-in FABLE_RETAIL_CENGINE + FABLE_RETAIL_CENGINE_OVERRIDES); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C00b2aa30@@QAE_NHHH@Z. Fields by offset: none.
//   Prerequisite includes (unknown types of the header alone): engine/CEngineInterpolationInfo.h.
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
bool CEngine::PostChangeResolution(unsigned long p0, unsigned long p1, unsigned long p2)
{ return true; }