// Leaf: ??0CTCShotDefinitionDrainLife@NThingShot@@QAE@AAVCThing@@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // called at 0x004A96F0
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"   // slot 0 of the pointer's class table 0x01238C6C is the speed-mode 0x004A9710
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"
#include "engine/CThing.h"

NThingShot::CTCShotDefinitionDrainLife::CTCShotDefinitionDrainLife(CThing& thing)
    : CTCShotDefinitionBase(thing), AmountToHeal(0.0f), PSoulEffect(0)
{
}
