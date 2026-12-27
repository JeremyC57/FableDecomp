// Leaf: ??1CTCShotDefinitionDrainLife@NThingShot@@UAE@XZ
#pragma optimize("s", on)
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"
#include "engine/CThing.h"

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004CC340

NThingShot::CTCShotDefinitionDrainLife::~CTCShotDefinitionDrainLife()
{
    if (IS_THING_ALIVE(PSoulEffect))
        PSoulEffect->Kill(true);
}
