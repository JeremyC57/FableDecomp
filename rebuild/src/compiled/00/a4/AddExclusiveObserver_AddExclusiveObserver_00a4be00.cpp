// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C_00a4be00` replaced by the shared header
//   engine/C3DAnimation2.h (declaration line 41, opt-in FABLE_RETAIL_C3DANIMATION2 + FABLE_RETAIL_C3DANIMATIONINFO_BUILD); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@C_00a4be00@@QAEXK@Z. Fields by offset: f -> MemoryPool.
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#include "engine/C3DAnimation2.h"
// Leaf: ?SetMemoryPool@C3DAnimation2@@QAEXPAVCMovableResourceMemoryPool@@@Z
void C3DAnimation2::SetMemoryPool(CMovableResourceMemoryPool * v)
{ this->MemoryPool = v; }