// NThingShot::CTCShotDefinitionDrainLife::~CTCShotDefinitionDrainLife() -- kills the soul effect if it is still alive, then the member pointer and the base
// Leaf: ??1CTCShotDefinitionDrainLife@NThingShot@@UAE@XZ
// Retail: Fable.exe 0x007BD80A, 59 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: IS_THING_ALIVE 0x004CC340, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80, CBaseIntelligentPointer::~CBaseIntelligentPointer
//   0x00A01C10, NThingShot::CTCShotDefinitionBase::~CTCShotDefinitionBase 0x007BF2B0.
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
