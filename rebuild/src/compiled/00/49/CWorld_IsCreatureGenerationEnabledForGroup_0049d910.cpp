// Leaf: ?IsCreatureGenerationEnabledForGroup@CWorld@@QBE_NK@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `S` replaced by the shared header
//   engine/CWorld.h (declaration line 476, opt-in FABLE_RETAIL_CWORLD + FABLE_RETAIL_CWORLD_ISCREATUREGENERATIONENABLEDFORGROUP); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?M@S@@QAEHI@Z. Fields by offset: fd0 -> CreatureGenerationDisabledGroups.
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ISCREATUREGENERATIONENABLEDFORGROUP
#include "engine/CWorld.h"
bool CWorld::IsCreatureGenerationEnabledForGroup(unsigned long a0) const
{ unsigned int v = this->CreatureGenerationDisabledGroups & a0; return v == 0; }