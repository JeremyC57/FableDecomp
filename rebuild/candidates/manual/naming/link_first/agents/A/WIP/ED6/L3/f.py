"""f.py : group F + 006d6870 -> w/f1"""
import os,glob,re
S=os.environ['S']; R=S+'/lanes/ED2/snap/rebuild/'; D='w/f1/'
def rd(a): p=glob.glob(R+'src/compiled/*/*/*_%s.cpp'%a)[0]; return p[len(S+'/lanes/ED2/snap/'):],open(p,encoding='latin1').read()
def wr(p,t): os.makedirs(os.path.dirname(D+p),exist_ok=True); open(D+p,'w',encoding='latin1').write(t)
rows=[]
for a in ('006d7430','006d77c0','006d8580'):
    p,t=rd(a); o='    long GetExperiencePickupMultiplierForParam(float param) const\n'; i=t.index(o); assert t.count(o)==1
    j=t.index('\n    }\n',i)+7; t=t[:i]+'private:\n'+o.replace('const\n','const   // ?GetExperiencePickupMultiplierForParam@CTCHeroExperience@@ABEJM@Z\n')+t[i+len(o):j]+'public:\n'+t[j:]; 
    t=t.replace('private:\n    const CComboMultiplierData& GetActiveComboMultiplierData() const;   // 0x006D72D0\npublic:\nprivate:\n','private:\n    const CComboMultiplierData& GetActiveComboMultiplierData() const;   // 0x006D72D0\n')
    wr(p,t); rows.append(a)
p,t=rd('006d6870')
t='''// CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplier() const -- the melee strike animation speed: the combat definition's low value plus the hero's stat share of the way to its high value
// Leaf: ?GetMeleeStrikeAnimationSpeedMultiplier@CTCHeroExperience@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6870, 82 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CHeroAbilityStatWeight::GetParameter 0x00851BD0; the definition's slot 1 when the copied pointer lets go of it.
// Form: the low value is a named local and both values are read through PHeroCombatDef again, not through the copied pointer. CFloatRange::GetValue
// with a reference to the range puts the range's address into a register first.
// Every class comes from the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKESPEED
#define FABLE_RETAIL_CTCHEROEXPERIENCE_GETPHEROCOMBATDEF
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCHeroExperience.h"

float CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplier() const
{
    CDefPointer<const CHeroCombatDef> combat = GetPHeroCombatDef();
    float fraction = combat->MeleeStrikeAnimationSpeedWeighting.GetParameter(*this);
    float low = PHeroCombatDef->MeleeStrikeAnimationSpeedFractionWithStats.LowValue;
    return low + (PHeroCombatDef->MeleeStrikeAnimationSpeedFractionWithStats.HighValue - low) * fraction;
}
'''
wr(p,t); rows.append('006d6870'); open(D+'rows','w').write('\n'.join(rows)+'\n')
