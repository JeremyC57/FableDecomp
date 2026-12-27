// NThingShot::CTCShotDefinitionFireballSpell::GetClassTypeName() const -- the name "CTCShotDefinitionFireballSpell"
// Leaf: ?GetClassTypeName@CTCShotDefinitionFireballSpell@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004DCB01, 16 bytes. Slot 22 of the class table 0x01241064 (CTCShotDefinitionFireballSpell).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionFireballSpell::StatGetClassTypeName 0x004D553C.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionFireballSpell::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
