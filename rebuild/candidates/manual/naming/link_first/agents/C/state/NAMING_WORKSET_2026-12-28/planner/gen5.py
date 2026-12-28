"""gen5.py: the six rows whose edits are one rewrite on engine/CScriptThing.h (NS_CSCRIPTTHING entry 004aa890: 464 lines). The text follows the landed sibling that the edit names."""
from gen4 import *
EDT='#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CLEVELSCRIPTBASE\n#define FABLE_RETAIL_BASE_OBJECT\n'
DTOR='#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR\n'
def cut(f,drop=()):
    return '\n'.join(l for l in head(Q.wt(f).replace('\r\n','\n')) if l.strip() and not any(d in l for d in drop))+'\n'
def cands():
    C={};F=SXF
    f=F['00f00ae0'];h=cut(f)
    b='''#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/COracleMinigameTestScript.h"

void NScript::COracleMinigameTestScript::CGamesmasterOracleMarker::Main()
{
    %sGame->CreateCreature("CREATURE_SS_ORACLE_GAMES_MASTER", Me.GetPos(), "OracleGamesmaster", false);
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
'''
    C[f]=[('rewrite as the landed 00da6740',h+EDT+DTOR+b%'CScriptThing gamesmaster = ',None),('rewrite as the landed 00da6740, result not kept',h+EDT+DTOR+b%'',None)]
    f=F['00d1e310'];h=cut(f);s=Q.wt(F['00d1dff0']).replace('\r\n','\n');s=s[len('\n'.join(head(s))):].lstrip('\n')
    s=re.sub(r'// Literal \(NF420.*\n//.*\n','',s).replace('    bool                    ToldHeroToGatherGuards;   // +0x1c\n','').replace('CKG_Sheriff','CGuardHoldingBandit')
    i=s.index('void NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Init()\n{')
    for t,bd in(('named literal in the function block','    Interface->SetIsPushableByHero(Me, false);\n    CCharString village("VILLAGE_KNOTHOLEGLADE", -1);\n    Interface->EntityAttachToVillage(Me, Interface->GetThingWithScriptName(village));\n'),
                ('named literal in its own block','    Interface->SetIsPushableByHero(Me, false);\n    {\n        CCharString village("VILLAGE_KNOTHOLEGLADE", -1);\n        Interface->EntityAttachToVillage(Me, Interface->GetThingWithScriptName(village));\n    }\n')):
        C.setdefault(f,[]).append(('rewrite as the landed 00d1dff0, '+t,h+s[:i]+'void NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Init()\n{\n'+bd+'}\n',None))
    f=F['00d9c2b0'];h=cut(f)
    b='''%s#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HobbeToothContestScript.h"
#include "engine/fable_script_distance.h"
// The nested entity class, which the script's header only declares (Ego_r.pdb, 0x1c bytes)
class NScript::CQ_HobbeToothContestScript::CDrinkersReactMarker : public CEntityScriptBase {
protected:
    CQ_HobbeToothContestScript* ParentClass;            // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CQ_HobbeToothContestScript::CDrinkersReactMarker::Main()
{
    while (!IsDistanceBetweenThingsUnder(%s, Me, 4.0f)
           && !IsDistanceBetweenThingsUnder(Game->GetThingWithScriptName("Q_HobbeToothWhisper"), Me, 4.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (!IsActiveThreadTerminating())
        ParentClass->DrinkingHobbesNotHit = false;
}
'''
    C[f]=[('rewrite on the shared headers, form of 00da6740',h+EDT+DTOR+b%('','Game->GetHero()'),None),('rewrite on the shared headers, form of 00da6740 (&*)',h+EDT+DTOR+b%('','*&Game->GetHero()'),None)]
    f=F['00d408b0'];h=cut(f);s=Q.wt(F['00d43190']).replace('\r\n','\n');s=s[len('\n'.join(head(s))):].lstrip('\n').replace('CKillBird','CSpeedFriend').replace('_KILLBIRD','_SPEEDFRIEND')
    tail='    if (IsActiveThreadTerminating())\n        return;\n    do {';assert s.count(tail)==1
    s=s.replace(tail,'    if (IsActiveThreadTerminating())\n        return;\n    Game->SetIsPushableByHero(Me, false);\n    do {')
    C[f]=[('rewrite as the landed 00d43190',h+s,None),
          ('rewrite as the landed 00d43190, implicit copy',h+'#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY\n'+s,None),
          ('rewrite as the landed 00d43190, implicit copy, no vtable of the base',h+'#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY\n#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n'+s,None)]
    c1='inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }\n';assert c1 in s
    c2='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\nFABLE_FORCEINLINE NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }\n#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
    IB='// Inline-budget: inline_depth(0) round the predicate constructor -- Fable.exe calls the CScriptThing copy 0x004ABE90 there and expands the by-value copy of SetIsPushableByHero(Me, false); measured: with the plain inline constructor (copy declared, implicit copy, no vtable of the base) the bytes of the row differ. Form of 0x00EE3140 (FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY).\n'
    h2=h.replace('\n','\n'+IB,1);s2='#include "fable_compiler.h"\n'+s.replace(c1,c2)
    C[f]+=[('rewrite as the landed 00d43190, predicate constructor as in 00ee3140, no vtable of the base',h2+'#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY\n#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n'+s2,None),
          ('rewrite as the landed 00d43190, predicate constructor as in 00ee3140',h2+'#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY\n'+s2,None)]
    d=Q.wt(F['0089aa70']).replace('\r\n','\n');i=d.index('// CScriptThing: the retail model from');j=d.index('template <class T> FABLE_FORCEINLINE void _Destroy');mod=d[i:j].replace('#include "engine/CScriptThing.h"\n','#include "engine/CScriptThing.h"\n#include "engine/CScriptThingOperatorEq.h"\n')
    for a in('0089a880','0089a510'):
        f=F[a];x=Q.wt(f).replace('\r\n','\n');i=x.index('class CScriptThing : public CBaseClass');j=x.index('template <class T> FABLE_FORCEINLINE void _Destroy');y=x[:i]+mod+x[j:]
        o=re.search(r'\n *CScriptThing\* fromItem = from\.PImp\.Data;',y);z=y.replace(o[0],'').replace('!thing.PImp.Data->IsSameThing(fromItem)','!(thing == from)')
        z='\n'.join(l for l in z.split('\n'))
        C[f]=[('local CScriptThing replaced by the shared header as in 0089aa70',z,None)]
    return C
if __name__=='__main__':
    putsrc();H=how();C=cands();pickle.dump(C,open(BD+'cand5.pkl','wb'));L=improve(C,H,'rewrites',6);pickle.dump(dict(L),open(BD+'log5.pkl','wb'))
    for f in C:
        r=run({Q.fa(f)+'_%d'%0 if 0 else Q.fa(f):C[f][0][1]});print(Q.fa(f),[(o,) for o,*_ in C[f]],L.get(f) if hasattr(L,'get') else '')
