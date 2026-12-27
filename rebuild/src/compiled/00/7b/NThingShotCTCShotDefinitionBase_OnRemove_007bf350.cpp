// NThingShot::CTCShotDefinitionBase::OnRemove() -- stops the trail of the thing's augmentations and kills the shot's effect if it is still alive
// Leaf: ?OnRemove@CTCShotDefinitionBase@NThingShot@@UAEXXZ
// Retail: Fable.exe 0x007BF350, 113 bytes. Slot 2 of 14 of the 14 class tables of the shot definitions.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CTCObjectAugmentations::StopTrailEffect 0x007664E0, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/ThingAlive.h"

void NThingShot::CTCShotDefinitionBase::OnRemove()
{
    CTCObjectAugmentations* augmentations;
    if (ParentThing->GetTC(TCI_OBJECT_AUGMENTATIONS, &augmentations))
        augmentations->StopTrailEffect();
    if (IS_THING_ALIVE(PEffect))
        PEffect->Kill(true);
}
