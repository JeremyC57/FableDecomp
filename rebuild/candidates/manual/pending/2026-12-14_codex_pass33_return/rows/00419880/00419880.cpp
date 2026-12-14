// Flags: /O2 /Oy /W3
// Inline-budget: the editor calls CCharString equality sixteen times. Retail expands it while retaining the CBasicString equality calls.
// Leaf: ?GetAbilityEnumFromString@NGlobalConsole@@YI?AW4EHeroAbility@@ABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_GLOBALCONSOLE_ABILITY_PASS32
#include "fable_string.h"
#include "engine/NGlobalConsole.h"

EHeroAbility FABLE_FASTCALL NGlobalConsole::GetAbilityEnumFromString(const CCharString& abilname)
{
    EHeroAbility abil = HERO_ABILITY_NULL;
    if (abilname == "HERO_ABILITY_FORCE_PUSH")
        abil = HERO_ABILITY_FORCE_PUSH;
    else if (abilname == "HERO_ABILITY_TIME_SPELL")
        abil = HERO_ABILITY_TIME_SPELL;
    else if (abilname == "HERO_ABILITY_ENFLAME_SPELL")
        abil = HERO_ABILITY_ENFLAME_SPELL;
    else if (abilname == "HERO_ABILITY_PHYSICAL_SHIELD_SPELL")
        abil = HERO_ABILITY_PHYSICAL_SHIELD_SPELL;
    else if (abilname == "HERO_ABILITY_TURNCOAT_SPELL")
        abil = HERO_ABILITY_TURNCOAT_SPELL;
    else if (abilname == "HERO_ABILITY_DRAIN_LIFE_SPELL")
        abil = HERO_ABILITY_DRAIN_LIFE_SPELL;
    else if (abilname == "HERO_ABILITY_BERSERK")
        abil = HERO_ABILITY_BERSERK;
    else if (abilname == "HERO_ABILITY_DOUBLE_STRIKE")
        abil = HERO_ABILITY_DOUBLE_STRIKE;
    else if (abilname == "HERO_ABILITY_SUMMON_SPELL")
        abil = HERO_ABILITY_SUMMON_SPELL;
    else if (abilname == "HERO_ABILITY_LIGHTNING_SPELL")
        abil = HERO_ABILITY_LIGHTNING_SPELL;
    else if (abilname == "HERO_ABILITY_BATTLE_CHARGE")
        abil = HERO_ABILITY_BATTLE_CHARGE;
    else if (abilname == "HERO_ABILITY_ASSASSIN_RUSH")
        abil = HERO_ABILITY_ASSASSIN_RUSH;
    else if (abilname == "HERO_ABILITY_HEAL_LIFE_SPELL")
        abil = HERO_ABILITY_HEAL_LIFE_SPELL;
    else if (abilname == "HERO_ABILITY_GHOST_SWORD_SPELL")
        abil = HERO_ABILITY_GHOST_SWORD_SPELL;
    else if (abilname == "HERO_ABILITY_FIREBALL_SPELL")
        abil = HERO_ABILITY_FIREBALL_SPELL;
    else if (abilname == "HERO_ABILITY_MULTI_ARROW")
        abil = HERO_ABILITY_MULTI_ARROW;
    return abil;
}
