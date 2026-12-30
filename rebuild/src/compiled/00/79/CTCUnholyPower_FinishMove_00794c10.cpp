// CTCUnholyPower::FinishMove() -- finish the spell: start the level's fade-out wait, fade the environment back to its default theme, release the ability mutex, fade the build-up and hand effects, kill the dark-faces effect and stop the looping sound
// Leaf: ?FinishMove@CTCUnholyPower@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00794C10, plain `ret`.
// Callees: CTCBase::GetWorld @ 0x00686A70, CEnvironment::TransitionToDefaultThemeAllChannels @ 0x006B3950, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020,
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CTCSpecialAbilities::FadeOrKillEffect @ 0x0072ABD0, CTCSoundPlayer::StopAttachedSound @ 0x0066ADD0.
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_DEFAULTTHEME
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/CThing.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCUnholyPower.h"
#include "engine/CSpecialAbilitiesUnholyPowerDef.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"

void CTCUnholyPower::FinishMove()
{
    Finished = true;
    NumFramesToWaitForFadeOut = (long)(CMainGameComponent::GetConstantFPS() * PDef->EnvReturnSecs[SpellLevel]);
    GetWorld().GetEnvironment().TransitionToDefaultThemeAllChannels(2, PDef->EnvReturnSecs[SpellLevel]);
    CTCSpecialAbilities* abilities;
    if (GetParentThing().GetTC(&abilities))
        abilities->UnLockAbilitiyMutex();
    if (IS_THING_ALIVE(BuildUpEffect))
        CTCSpecialAbilities::FadeOrKillEffect(BuildUpEffect);
    if (IS_THING_ALIVE(HandEffect1))
        CTCSpecialAbilities::FadeOrKillEffect(HandEffect1);
    if (IS_THING_ALIVE(HandEffect2))
        CTCSpecialAbilities::FadeOrKillEffect(HandEffect2);
    if (IS_THING_ALIVE(DarkFacesEffect))
        DarkFacesEffect->Kill(true);
    unsigned long sound = LoopingSound;                  // StopSound, expanded in Fable.exe
    CTCSoundPlayer* player;
    if (GetParentThing().GetTC(TCI_SOUND_PLAYER, &player))
        player->StopAttachedSound(sound);
}
