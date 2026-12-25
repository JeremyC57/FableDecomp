import subprocess,re
W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h'; K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SUMMONER_1/'
def show(p): return subprocess.check_output(['git','-C',W,'show','HEAD:'+p]).decode('latin-1')
def rep(t,a,b,n=1): assert t.count(a)>=1,(a,t.count(a)); return t.replace(a,b,n)
D='(account C, 2026-12-25)'
for c,e in (('SummonerCharge',''),('SummonerLightningAttack','''
#ifdef FABLE_RETAIL_SUMMONERLIGHTNING_ACTIONS
// Opt-in %s: the lightning action of the retail file's anonymous namespace. Member functions: the FableWin.pdb / Ego_r.pdb name sets (?A0x0ef6cb01). The compiler-made members are not declared.
class CThingCreatureBase;
#include "engine/CCombatActionBase.h"
namespace {
class CCreatureAction_SummonerLightningIdle : public CCombatActionBase {   // retail sizeof 0x114, table 0x0129708C
public:
    CCreatureAction_SummonerLightningIdle(CThingCreatureBase& creature);
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
};
}
#endif // FABLE_RETAIL_SUMMONERLIGHTNING_ACTIONS
'''%D)):
    h=show('rebuild/include/engine/CAIStateGroup_%s.h'%c); s='FABLE_RETAIL_CAISTATEGROUP_%s_TYPED_MEMBERS'%c.upper()
    a='''    unsigned char    PTarget[0x8];                           // +0x14 CIntelligentPointer<CThing>
    CDefPointeeBase* PDef_Object;                            // +0x1c CDefPointer<CSummonerDef_const_>::Object
'''
    h=rep(h,a,'''#ifdef %s
    // Opt-in %s, off by default: the two members with their type of Ego_r.pdb.
    CIntelligentPointer<CThing>     PTarget;                 // +0x14
    CDefPointer<const CSummonerDef> PDef;                    // +0x1c
#else
%s#endif
'''%(s,D,a))
    h=rep(h,'#include "engine/CAIStateGroupBase.h"\n','#include "engine/CAIStateGroupBase.h"\n#ifdef %s\n#include "engine/CIntelligentPointer.h"\n#include "engine/CDefPointer.h"\n#include "engine/CSummonerDef.h"\nclass CThing;\n#endif\n'%s)
    x=re.search(r'FABLE_STATIC_ASSERT_AT\(44, .*\n',h)[0]; h=rep(h,x,'#ifndef %s\n%s#endif\n'%(s,x))
    if e: h=rep(h,'\n#endif // FABLE_ENGINE_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_H',e+'#endif // FABLE_ENGINE_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_H')
    open(K+'inc/engine/CAIStateGroup_%s.h'%c,'w').write(h)
h=show('rebuild/include/engine/CThingAICreature.h')
h=rep(h,'#ifdef FABLE_RETAIL_CTHINGAICREATURE_ONCREATE\n','''#ifdef FABLE_RETAIL_CTHINGAICREATURE_ISAISUSPENDED
    // Opt-in (account C, 2026-12-25, row 0x0096FCD0 CAIStateGroup_SummonerLightningAttack::Update): FableWin.pdb / Ego_d.pdb ?IsAISuspended@CThingAICreature@@QBE_NXZ,
    // inline in retail (bit 1 of +0x1C8 = AISuspended below). Body only, no layout change.
    bool IsAISuspended() const { return AISuspended; }
#endif
#ifdef FABLE_RETAIL_CTHINGAICREATURE_ONCREATE
''')
open(K+'inc/engine/CThingAICreature.h','w').write(h)
h=show('rebuild/include/engine/CCreatureAction_SummonerLightningOrbInto.h')
h=rep(h,'''#ifdef FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_FINISHACTION
''','''#ifdef FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_DTOR_CALLED
    // Opt-in (account C, 2026-12-25, row 0x0096FCD0 CAIStateGroup_SummonerLightningAttack::Update): that row calls the separate copy 0x00719C30 of the
    // destructor the compiler makes (??1CCreatureAction_SummonerLightningOrbInto@@UAE@XZ); a declaration gives the call.
    virtual ~CCreatureAction_SummonerLightningOrbInto();                 // 0x00719C30
#endif
#ifdef FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_FINISHACTION
''')
open(K+'inc/engine/CCreatureAction_SummonerLightningOrbInto.h','w').write(h)
