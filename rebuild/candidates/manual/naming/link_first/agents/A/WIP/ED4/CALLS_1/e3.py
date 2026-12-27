import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
import re
CH='''#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_SETSPENTONSTAT
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
'''
p=path('006d65c0'); wr(p,'''// CTCHeroExperience::SetExperienceSpentOnStat(EHeroTrainableStatType, long) -- store the experience spent on one trainable stat
// Leaf: ?SetExperienceSpentOnStat@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z
// Retail: Fable.exe @ 0x006D65C0, `ExperienceSpentOnStats[stat] = amount` (+0x44). The name is the PDB's; the only caller in Fable.exe is
//   CTCInventoryExperience::UpdateExternalExperienceSpendStat 0x00572672. Was the made-up S::M (label "OnRegistedZSortingPatchRelocation", propagated).
'''+CH.replace('#include "engine/ETC','#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS\n#include "engine/ETC')+'''
void CTCHeroExperience::SetExperienceSpentOnStat(EHeroTrainableStatType stat, long amount)
{
    ExperienceSpentOnStats[stat] = amount;
}
''','\n')
cut('00572672','#include "engine/CTCInventoryExperience.h"','{\n    GetTCHeroExperience()',CH+'''#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_EXTERNALSPEND_DECL
#include "engine/CTCInventoryExperience.h"

void CTCInventoryExperience::UpdateExternalExperienceSpendStat(EHeroTrainableStatType stat, long amount)
''')
ed('00572672',('// Leaf: UpdateExternalExperienceSpendStat','// Leaf: ?UpdateExternalExperienceSpendStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@J@Z'),('; manifest "OnRegistedZSortingPatchRelocation" is propagated)',')'))
for a in ('008b8cb0','008ec3f0'):
    t,n=rd(path(a)); o='GetAnimationFraction' if a=='008b8cb0' else 'GetProgressRatio'
    t=re.sub(r'    float %s\(\);.*\n'%o,'',t); t=t.replace('if (%s()'%o,'if (reinterpret_cast<const CCreatureActionBase*>(this)->GetPercentageComplete()')
    t=t.replace('#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n','#define FABLE_RETAIL_CTHING_GETTC_EXPANDED\n#define FABLE_RETAIL_CCREATUREACTIONBASE\n#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS\n#define FABLE_RETAIL_DRAGON_SWOOP_PASS29\n',1)
    t=t.replace('#include "engine/CIntelligentPointer.h"\n','#include "engine/CIntelligentPointer.h"\n#include "engine/CCreatureActionBase.h"         // GetPercentageComplete 0x006925E0\n',1); wr(path(a),t,n)
W1='''#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_WHEEL
#define FABLE_RETAIL_CCOMBATWHEEL_RINGQUERIES
#include "engine/CDefendingCombatantInfo.h"                 // CCombatWheel
'''
for a in ('006e9680','006e9700','006e9d10'):
    cut(a,'template <class T> struct CRetailVector','class CAttackingCombatantInfo',''); ed(a,('#include "stlport/fable_map.h"\n','#include "stlport/fable_map.h"\n'+W1),('    CCombatWheel CombatWheel; ','    CDefendingCombatantInfo::CCombatWheel CombatWheel; '))
