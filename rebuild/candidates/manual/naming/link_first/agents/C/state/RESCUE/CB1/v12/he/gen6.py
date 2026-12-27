import os
from gen3 import d,i
D=os.environ['L']+'/v12/he/'
T=['CCHARSTRING','CCLASS','BASE_OBJECT','DEF_CLASS_BASE','CTCBASE','CTHING','CTHING_GETTC_EXPANDED']
X=['CTCHEROEXPERIENCE','EHEROTRAINABLESTATTYPE']
R={
'006d73d0':('CTCHeroExperience::GetExperienceFallbackMultiplierForMultiplier(long multiplier) const -- the largest fallback multiplier that is below the given one','?GetExperienceFallbackMultiplierForMultiplier@CTCHeroExperience@@ABEJJ@Z','Calls: GetRunningNumHits 0x006D63A0, std::__find_if 0x006DABE0.',
 d('CTCBASE','DEF_CLASS_BASE',*X,'CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS','CHEROEXPERIENCEDEF_LEVELTITLES','ICON_REVERSE_ITERATOR_PASS29','STLP_FIND_IF_INPUT','STLP_FIND_IF_RANDOM_ACCESS','STLP_FIND_IF_RANDOM_ACCESS_BODY')+i('rebuild_abi.h','stlport/fable_containers.h','engine/ETCInterfaceType.h','engine/CTCHeroExperience.h','engine/CHeroExperienceDef.h','stlport/fable_algorithm.h')+'''
extern const float DELTA_NOTIONAL_ZERO;                                  // 0x0129BA3C

namespace std {
template <class _Iterator>
inline typename reverse_iterator<_Iterator>::difference_type FABLE_FASTCALL operator-(const reverse_iterator<_Iterator>& __x, const reverse_iterator<_Iterator>& __y)
{
    return __y.base() - __x.base();
}
}

namespace {
class CPredIsFallbackMultiplierForMultiplier {
public:
    CPredIsFallbackMultiplierForMultiplier(float multiplier) : Multiplier(multiplier) { }
    bool operator()(long fallback_multiplier) const
    {
        return (float)fallback_multiplier < 2.0f || (float)fallback_multiplier - Multiplier < -DELTA_NOTIONAL_ZERO;
    }
    float Multiplier;
};
}

long CTCHeroExperience::GetExperienceFallbackMultiplierForMultiplier(long multiplier) const
{
    float m = (float)multiplier;
    if (GetRunningNumHits() > 0)
        m += 0.5f;
    const std::vector<long>& fallbacks = PDef->FallbackMultipliers;
    return *std::find_if(fallbacks.rbegin(), fallbacks.rend(), CPredIsFallbackMultiplierForMultiplier(m));
}
'''),
'006d8170':('CTCHeroExperience::UpdateAbilitiesForStat(EHeroTrainableStatType stat, bool silent) -- the new maximum of health or stamina after a stat change','?UpdateAbilitiesForStat@CTCHeroExperience@@AAEXW4EHeroTrainableStatType@@_N@Z','Calls: CThingPhysical::SetMaxHealth 0x006A5260, ModifyHealth (slot 59), CTCHeroStats::SetMaxStamina 0x0057A730, ModifyStaminaBy 0x0057B1DB.',
 d(*T,*X,'CTHING_ORIGINAL_VTABLE','CTHINGPHYSICAL','CTHINGPHYSICAL_HEALTHMODIFIERS','CTHINGPHYSICAL_MAXHEALTH','CTCHEROEXPERIENCE_STATVECTORS','CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS','CTCHEROEXPERIENCE_UPGRADESTAT','CHEROSTATSDEF_VECTORS','CTCHEROSTATS','CTCHEROSTATS_SERIALISE','CTCHEROSTATS_SELFSTATS','CTCHEROSTATS_EXTRAMAX','CTCHEROSTATS_STAMINA','CTCHEROSTATS_MODIFYSTAMINA','HUD_STAMINA_PASS30')+i('fable_string.h','engine/ETCInterfaceType.h','engine/CThing.h','engine/CThingPhysical.h','engine/CTCHeroExperience.h','engine/CHeroStatsDef.h','engine/CTCHeroStats.h')+'''
void CTCHeroExperience::UpdateAbilitiesForStat(EHeroTrainableStatType stat, bool silent)
{
    if (stat == HERO_STAT_STRENGTH_HEALTH) {
        CThingPhysical& creature = (CThingPhysical&)GetParentThing();
        float extra = 0.0f;
        const CTCHeroStats* hero_stats;
        if (creature.PeekTC(TCI_HERO_STATS, &hero_stats))
            extra = hero_stats->GetExtraMaxHealth();
        float max_health = PHeroStatsDef->MaxHitPointsPerHealthLevel[std::min(TrainableStatLevels[HERO_STAT_STRENGTH_HEALTH], (long)PHeroStatsDef->MaxHitPointsPerHealthLevel.size() - 1)] + extra;
        float increase = max_health - creature.GetMaxHealth();
        if (increase < 0.0f)
            increase = 0.0f;
        creature.SetMaxHealth(max_health, false);
        if (!silent)
            creature.ModifyHealth(increase, false);
    } else if (stat == HERO_STAT_WILL_MAGIC_POWER) {
        CTCHeroStats* hero_stats;
        if (GetParentThing().GetTC(TCI_HERO_STATS, &hero_stats)) {
            long extra = hero_stats->GetExtraMaxStamina();
            long max_stamina = PHeroStatsDef->MaxStaminaPointsPerMagicPowerLevel[std::min(TrainableStatLevels[HERO_STAT_WILL_MAGIC_POWER], (long)PHeroStatsDef->MaxStaminaPointsPerMagicPowerLevel.size() - 1)] + extra;
            long increase = max_stamina - hero_stats->GetMaxStamina();
            if (increase < 0)
                increase = 0;
            hero_stats->SetMaxStamina(max_stamina);
            if (!silent)
                hero_stats->ModifyStaminaBy(increase);
        }
    }
}
'''),
}
if __name__=='__main__':
    for a,(w,l,c,b) in R.items(): open(D+'src/%s.cpp'%a,'w').write('// '+w+'\n// Leaf: '+l+'\n'+('// '+c+'\n' if c else '')+b)
    print(' '.join(R))
