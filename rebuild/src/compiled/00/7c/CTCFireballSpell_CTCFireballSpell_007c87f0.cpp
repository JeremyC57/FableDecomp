// CTCFireballSpell::CTCFireballSpell(CThing& parent) -- the fireball component: marks the ability as the current one, fetches its def, starts the loop sound, finds the highest level that the hero's stamina allows, sets the release delay
// Leaf: ??0CTCFireballSpell@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C87F0, `ret 4`; vtable 0x0126E964.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_DIVINE_WRATH_CTOR_PASS28
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CTCFIREBALLSPELL
#define FABLE_RETAIL_CTCFIREBALLSPELL_MEMBERS
#define FABLE_RETAIL_VT_CTCFIREBALLSPELL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCHeroStats.h"
#include "engine/CSpecialAbilitiesFireballSpellDef.h"
#include "engine/CTCFireballSpell.h"

CTCFireballSpell::CTCFireballSpell(CThing& parent)
    : CTCBase(parent), Timer(HERO_ABILITY_FIREBALL_SPELL, GetParentThing()), InitLoopingSound(0), ImmediateCastMode(false), OneAnimCastMode(false),
      PTarget(0), PItemRemoved(0), WeaponState(0), LeftHandAnim(true), FireballAttachmentName(""), StartEffect(true),
      MaxLevelAllowableByStamina(0), ReleaseDelayFrameCount(0), SpellFinished(false)
{
    CTCSpecialAbilities* special_abilities;
    if (GetParentThing().GetTC(&special_abilities))
        special_abilities->LockAbilitiyMutex(HERO_ABILITY_FIREBALL_SPELL);
    long def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("SPECIAL_ABILITIES_FIREBALL_SPELL_DEF", 1);
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    CTCSoundPlayer* sound_player;
    if (GetParentThing().GetTC(&sound_player))
        InitLoopingSound = sound_player->PlayAttachedCriteria("HERO_ABILITY_FIREBALL_LOOP", true, false, false, -1);
    CTCHeroStats* hero_stats;
    if (GetParentThing().GetTC(&hero_stats)) {
        long stamina = hero_stats->GetStamina();
        long level;
        for (level = 0; level < 4; ++level)
            if ((float)stamina < PDef->StaminaCost[level])
                break;
        MaxLevelAllowableByStamina = level - 1;
        if (MaxLevelAllowableByStamina < 0)
            MaxLevelAllowableByStamina = 0;
    }
    ReleaseDelayFrameCount = (long)(CMainGameComponent::GetConstantFPS() * PDef->ReleaseDelay);
}
