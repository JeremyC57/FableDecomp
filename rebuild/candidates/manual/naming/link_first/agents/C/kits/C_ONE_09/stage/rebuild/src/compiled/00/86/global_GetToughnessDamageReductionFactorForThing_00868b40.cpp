// GetToughnessDamageReductionFactorForThing(const CThing&) -- the thing's damage multiplier: the toughness def's high/low range scaled by its component, then three optional state multipliers (each only while the component's current count is below its total)
// Flags: /O2 /Oy /W3 
// Leaf: ?GetToughnessDamageReductionFactorForThing@?A0xfad1ec8b@@YIMABVCThing@@@Z
// (Leaf is a prefix: the anonymous-namespace hash varies with the file path.)
// Identity (sweep3; was the descriptive "CTCBase_CalculateEffectiveDamageMultiplier"): Ego_r.pdb
//   ?GetToughnessDamageReductionFactorForThing@?A0x23f4dc30@@YIMABVCThing@@@Z, one of the five anonymous-namespace armour
//   helpers of the combat-damage TU (with GetArmourThresholdValueFromArmourWeights 0x008686E0,
//   GetArmourResponseDamageAttributeDamageMultiplier 0x008687A0, GetArmourResponseAugmentationDamageMultiplier 0x00868A80,
//   GetArmourWeightsFromThing 0x00868E50); the only one taking just a const CThing& and returning a float (__fastcall,
//   plain `ret`); its caller CHitParameters::SetAsModifiedByArmour 0x00869020 scales the damage by it. Body unchanged.
// The component of TCI_HERO_EXPERIENCE is CTCHeroExperience: its CHeroCombatDef holds HitDamageMultiplierWithStats (+0xBC) and HitDamageWeighting (+0xC4).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_GETPHEROCOMBATDEF
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBERSERK_DAMAGETOME_ONE
#define FABLE_RETAIL_CTCDIVINEWRATH_INLINE_ACCESSORS
#define FABLE_RETAIL_CTCUNHOLYPOWER_INLINE_ACCESSORS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCBerserk.h"
#include "engine/CTCDivineWrath.h"
#include "engine/CTCUnholyPower.h"

namespace {
float __fastcall GetToughnessDamageReductionFactorForThing(const CThing& thing)
{
    float value = 1.0f;
    const CTCHeroExperience* experience;
    if (thing.PeekTC(TCI_HERO_EXPERIENCE, &experience)) {
        CDefPointer<const CHeroCombatDef> def = experience->GetPHeroCombatDef();
        float scale = def->HitDamageWeighting.GetParameter(*experience);
        const float low = def->HitDamageMultiplierWithStats.LowValue;
        value = (def->HitDamageMultiplierWithStats.HighValue - low) * scale + low;
    }
    const CTCBerserk* berserk;
    if (thing.PeekTC(TCI_BERSERK, &berserk))
        value *= berserk->GetBerserkDamageToMeMultiplier();
    const CTCDivineWrath* divineWrath;
    if (thing.PeekTC(TCI_DIVINE_WRATH, &divineWrath)) {
        if (divineWrath->IsCharging())
            value *= divineWrath->GetDamageMultiplier();
    }
    const CTCUnholyPower* unholyPower;
    if (thing.PeekTC(TCI_UNHOLY_POWER, &unholyPower)) {
        if (unholyPower->IsCharging())
            return unholyPower->GetDamageMultiplier() * value;
    }
    return value;
}
}
