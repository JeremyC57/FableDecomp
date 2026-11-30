// CAnimComponentStrikeSpeedMultiplier::SetDefaultValue -- the speed multiplier defaults to 1.0
// Leaf: ?SetDefaultValue@CAnimComponentStrikeSpeedMultiplier@@UAEXXZ
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n36, R520-2 port_onto_header): defined on the real class of
//   engine/CAnimComponentStrikeSpeedMultiplier.h (AnimationSpeedMultiplier +0x08; RTTI vtable 0x01255800, the Ego_r.pdb / FableWin.pdb
//   spelling), in the preamble of the landed 0x005DB340. Was ?SetDefaultValue@CAnimComponentStrikeSpeedMultiplier@@QAEXXZ (a local pad model).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"

void CAnimComponentStrikeSpeedMultiplier::SetDefaultValue()
{
    AnimationSpeedMultiplier = 1.0f;
}
