// NThingShot::CTCShotDefinitionFireballSpell::~CTCShotDefinitionFireballSpell() -- fades out or kills the shot's effect if it is still alive, then the projectile's
//   destructor
// Leaf: ??1CTCShotDefinitionFireballSpell@NThingShot@@UAE@XZ
// Retail: Fable.exe 0x007BD7CA, 64 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::GetPItem 0x00A01B50, IS_THING_ALIVE 0x0040DCE0, CTCSpecialAbilities::FadeOrKillEffect 0x0072AC40,
//   NThingShot::CTCShotDefinitionProjectile::~CTCShotDefinitionProjectile 0x004DC9D2.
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
