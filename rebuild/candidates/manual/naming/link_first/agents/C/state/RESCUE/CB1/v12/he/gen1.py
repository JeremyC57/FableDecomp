# gen1.py: the nine CGameScriptInterface rows of the hero experience on the shared headers
import os
L=os.environ['L']; D=L+'/v12/he/'
PRE='''#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROEXPERIENCE
%s#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CGameScriptInterface.h"

'''
def body(sig,use,ret):
    t='''%s
{
    const CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().PeekPControlledCreature();
    if (hero && !hero->IsDead())
    {
        const CTCHeroExperience* tc;
        hero->PeekTC(TCI_HERO_EXPERIENCE, &tc);
%s    }
    return %s;
}
'''
    return t%(sig,use,ret)
R={
'00899000':('GiveHeroExperience(long amount) const -- gives experience points to the hero, when there is one and it is alive','?GiveHeroExperience@CGameScriptInterface@@UBEXJ@Z','CTCHeroExperience::AddExperience 0x006D77C0','#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION\n','''void CGameScriptInterface::GiveHeroExperience(long amount) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    CTCHeroExperience* experience;
    if (hero && !hero->IsDead() && hero->GetTC(TCI_HERO_EXPERIENCE, &experience))
        experience->AddExperience(amount);
}
'''),
'00899060':('SetHeroAbleToGainExperience(bool) const -- lets the hero gain experience, or stops it','?SetHeroAbleToGainExperience@CGameScriptInterface@@UBEX_N@Z','','#define FABLE_RETAIL_CTCHEROEXPERIENCE_SETABLETOGAIN\n','''void CGameScriptInterface::SetHeroAbleToGainExperience(bool able) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    CTCHeroExperience* tc;
    if (hero && !hero->IsDead() && hero->GetTC(TCI_HERO_EXPERIENCE, &tc))
        tc->SetAsAbleToGainExperience(able);
}
'''),
}
def g(a,name,sig,leaf,what,callee,define,use,ret):
    R[a]=(what,leaf,callee,define,body(sig,use,ret))
S='        return tc->%s;\n'; T='        if (tc)\n            return tc->%s;\n'
g('00899290','','long CGameScriptInterface::GetHeroStatLevel(EHeroTrainableStatType stat) const','?GetHeroStatLevel@CGameScriptInterface@@UBEJW4EHeroTrainableStatType@@@Z','GetHeroStatLevel(EHeroTrainableStatType) const -- the level of the hero in one stat; -1 without a living hero','CTCHeroExperience::GetTrainableStatLevel 0x006D6520','',S%'GetTrainableStatLevel(stat)','-1')
g('00899310','','long CGameScriptInterface::GetHeroStatMax(EHeroTrainableStatType stat) const','?GetHeroStatMax@CGameScriptInterface@@UBEJW4EHeroTrainableStatType@@@Z','GetHeroStatMax(EHeroTrainableStatType) const -- the highest level that a stat can reach; -1 without a living hero','CTCHeroExperience::GetTrainableStatMaxLevel 0x006D6770','',S%'GetTrainableStatMaxLevel(stat)','-1')
for a,n,k in(('00899390','Strength','STRENGTH'),('00899400','Skill','SKILL'),('00899470','Will','WILL')):
    g(a,'','long CGameScriptInterface::GetHero%sLevel() const'%n,'?GetHero%sLevel@CGameScriptInterface@@UBEJXZ'%n,'GetHero%sLevel() const -- the sum of the levels of the hero in %s; -1 without a living hero'%(n,n.lower()),'CTCHeroExperience::GetTotalStatLevel 0x006D6660','#define FABLE_RETAIL_CTCHEROEXPERIENCE_TOTALSTAT\n',S%('GetTotalStatLevel(HERO_STAT_%s)'%k),'-1')
g('00899770','','long CGameScriptInterface::GetHeroRoughExperienceLevel() const','?GetHeroRoughExperienceLevel@CGameScriptInterface@@UBEJXZ','GetHeroRoughExperienceLevel() const -- how far the hero is, as one number; 0 without a living hero','CTCHeroExperience::GetRoughExperienceLevel 0x006D64B0','#define FABLE_RETAIL_CREATOR_UPDATE_PASS29\n',T%'GetRoughExperienceLevel()','0')
g('008997e0','','long CGameScriptInterface::GetHeroExperienceAvailableToSpend() const','?GetHeroExperienceAvailableToSpend@CGameScriptInterface@@UBEJXZ','GetHeroExperienceAvailableToSpend() const -- the points that the hero can still spend; 0 without a living hero','','',T%'GetExperiencePointsAvailableToSpend()','0')
if __name__=='__main__':
    for a,(w,l,c,d,b) in R.items():
        open(D+'src/%s.cpp'%a,'w').write('// CGameScriptInterface::'+w+'\n// Leaf: '+l+'\n'+PRE%d+b)
