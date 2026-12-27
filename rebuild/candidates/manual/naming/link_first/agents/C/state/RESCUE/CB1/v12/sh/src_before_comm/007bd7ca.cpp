// Leaf: ??1CTCShotDefinitionFireballSpell@NThingShot@@UAE@XZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_TURNCOAT
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCSpecialAbilities.h"
#pragma optimize("s", on)

template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0

NThingShot::CTCShotDefinitionFireballSpell::~CTCShotDefinitionFireballSpell()
{
    if (IS_THING_ALIVE<CThing*>(PEffect.Get()))
        CTCSpecialAbilities::FadeOrKillEffect(PEffect.Get());
}
