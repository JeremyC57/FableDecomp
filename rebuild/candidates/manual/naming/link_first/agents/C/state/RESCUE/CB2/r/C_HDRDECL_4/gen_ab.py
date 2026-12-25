import glob
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g/rebuild/'; R=S+'/lanes/CB2/r/C_HDRDECL_4/'
def rep(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
t=open(G+'include/engine/CTCInventoryAbilities.h').read()
a='''#ifdef FABLE_RETAIL_CTCINVENTORYABILITIES_PRIORITISED
'''
t=rep(t,a,'''#ifdef FABLE_RETAIL_CTCINVENTORYABILITIES_ADDABILITYTOCORRECTLIST
    // Opt-in (row 0x005EEFB7 and its caller 0x005F05E5; needs FABLE_RETAIL_CCHARSTRING): Ego_r.pdb / FableWin.pdb private const members.
    // Declarations only: no layout change.
private:
    CCharString GetAbilityInventoryThingName(EHeroAbility ability) const;                                        // 0x005EDD04
    void AddAbilityToCorrectList(EHeroAbility ability, std::vector<CCharString>& owned, std::vector<CCharString>& notOwned) const;   // 0x005EEFB7
public:
#endif
'''+a)
open(R+'inc/engine/CTCInventoryAbilities.h','w').write(t)
s=open(glob.glob(G+'src/compiled/00/5e/*_005eefb7.cpp')[0]).read(); i=s.index('class CCharString {'); h=s[:i]
open(R+'e/005eefb7.cpp','w').write(h.rstrip('\n')+'''
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ADDABILITYTOCORRECTLIST
#include "fable_string.h"
#include "engine/CTCInventoryAbilities.h"

void CTCInventoryAbilities::AddAbilityToCorrectList(EHeroAbility ability, std::vector<CCharString>& owned, std::vector<CCharString>& notOwned) const
{
    if (Abilities[ability].first >= 0)
        owned.push_back(GetAbilityInventoryThingName(ability));
    else
        notOwned.push_back(GetAbilityInventoryThingName(ability));
}
''')
