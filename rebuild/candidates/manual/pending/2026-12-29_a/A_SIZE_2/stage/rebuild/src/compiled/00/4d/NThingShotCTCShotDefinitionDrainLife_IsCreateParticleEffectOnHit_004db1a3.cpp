// NThingShot::CTCShotDefinitionDrainLife::IsCreateParticleEffectOnHit() const -- false
// Leaf: ?IsCreateParticleEffectOnHit@CTCShotDefinitionDrainLife@NThingShot@@MBE_NXZ
// Retail: Fable.exe 0x004DB1A3, 3 bytes. Slot 43 of the class table 0x012403F4 (CTCShotDefinitionDrainLife).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Size mode: 0x004DB1A3 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"

bool NThingShot::CTCShotDefinitionDrainLife::IsCreateParticleEffectOnHit() const
{
    return false;
}
