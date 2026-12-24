"""edit.py SRCDIR|--tree ROOT : SIG_1 texts. Every home takes its PDB signature together with all its callers (kit 1: homes with no row of C among the callers)"""
import sys,re,glob,os
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from refparam import conv
T=[('008b9150','CCreatureAction_ScreamerDrainOutOf',[0],''),('0085bb10','CCreatureActionHero180RunningTurn',[0],'')]
def add(home,name,pos,*callers): JOBS.append((home,name,pos,callers))
JOBS=[]
C='CTC'
add('0047df8a','CTCInGameMenu',[0]); add('0056ac10','CTCBoastUI',[0]); add('0059eb0c','CTCInventoryTrade',[0],'004d3075'); add('006ddae0','CTCTrophy',[0],'004d36ce')
add('007026a0','CTCQuestCard',[0],'004d2e44'); add('007266c0','CTCPhysicsNavigator',[0],'004d29e1'); add('007710d0','CTCDegradableBarrier',[0])
add('0077c3e0','CTCGraphicAppearanceSprite',[0]); add('007a66a0','CTCGraphicAppearanceReplaceableMesh',[0]); add('007e14c0','CTCGraphicAppearanceMultipleStaticMeshes',[0],'004d5e44'); add('007e2730','CTCFineDialogue',[0])
add('00741b60','CModeDragonHover',[0],'008d8620'); add('008d8620','CModeDragonFireBeam',[0],'0073a540')
add('008530b0','CScriptModuleOpenChest',[0,1]); add('00853190','CScriptModuleOpenGate',[0]); add('006e7630','CScriptGameResourceObjectMovie',[0])
for h,n,*c in [('0085bb10','CCreatureActionHero180RunningTurn'),('008b9150','CCreatureAction_ScreamerDrainOutOf'),('008bb320','CCreatureAction_FinishWillForceSpell'),('008bbe40','CCreatureAction_BuildHealLifeSpell'),
 ('008bbeb0','CCreatureAction_FinishHealLifeSpell'),('008c5b30','CCreatureAction_WaspQueenDie'),('008c9620','CCreatureAction_BanditKingUnstuck'),('008cdef0','CCreatureAction_CastTimeSpell'),('008cdf40','CCreatureAction_CastTimeSpell'),
 ('008ce340','CCreatureAction_CastBattleCharge'),('008ce4b0','CCreatureAction_BattleChargeImpact','007a7bf0'),('008ce570','CCreatureAction_BattleChargeMiss'),('008ce900','CCreatureAction_CastSkillMultiArrow'),
 ('008f4cb0','CCreatureAction_DragonFlight','007ddcc0','007ddda0'),('008f4d60','CCreatureAction_DragonFlight'),('008f4ef0','CCreatureAction_DragonRetreat'),('008f4f40','CCreatureAction_DragonSwoop'),('0090a760','CCreatureAction_ForcePushInto')]: add(h,n,[0],*c)
add('008bc5e0','CCreatureAction_CastWillReclaimUndeadFollower',[0,1]); add('008c2cb0','CCreatureAction_BriarRoseConcentrateOutof',[0,1],'008e8760'); add('00922ee0','CCreatureAction_RemoveFoodFromTable',[0,1],'009236c0')
K=os.path.dirname(os.path.abspath(__file__))+'/'
RS2='rebuild/candidates/manual/naming/link_first/name_risk/research/RS2/rows/'
ALLOC=[('004d29e1','CTCPhysicsNavigator',''),('004d2e44','CTCQuestCard',''),('004d3075','CTCInventoryTrade',''),('004d36ce','CTCTrophy',''),('004d4488','CTCGraphicAppearanceSprite','NGraphicAppearance'),
 ('004d4d71','CTCGraphicAppearanceReplaceableMesh','NGraphicAppearance'),('004d559d','CTCInGameMenu',''),('004d5fab','CTCBoastUI','')]
def one(t,a,b,n=1):
    assert t.count(a)==n,(a,t.count(a)); return t.replace(a,b)
if __name__=='__main__':
    from allocrow import alloc
    import subprocess
    root=sys.argv[1]; plain=set(sys.argv[2:]); tx={}; F={}
    def g(a):
        if a not in tx:
            F[a]=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
            src=F[a]
            if os.path.exists(K+'base/%s.cpp'%a): src=K+'base/%s.cpp'%a
            elif a in ('008530b0','00853190','007a7bf0','00741b60') and a not in plain:
                assert not subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',F[a]]).returncode,a; src=os.environ['S']+'/research/RS3/rows/'+os.path.basename(F[a])
            elif os.path.exists(RS2+a+'.cpp') and a not in plain and 'ALLPLAIN' not in plain:
                assert not subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',F[a]]).returncode,a; src=RS2+a+'.cpp'
            tx[a]=open(src,encoding='utf-8',errors='surrogateescape',newline='').read()
        return tx[a]
    ow={a for a,_,_ in ALLOC}
    for h,n,p,cs in JOBS:
        for a in (h,)+tuple(cs):
            if a in ow: continue
            log=[]; tx[a]=conv(g(a),n,p,log); k=[l[1] for l in log]
            if k.count('decl')!=(2 if a==h else 1): print('LOOK',a,k)
    for a,c,n in ALLOC: g(a); tx[a],s=alloc(tx[a],c,n)
    t=g('004d3e99'); t=one(t,'CTCDegradableBarrier(void* owner);','CTCDegradableBarrier(CThing& owner);'); t=one(t,'    void* owner = (void*)&thing;\n',''); tx['004d3e99']=one(t,'new CTCDegradableBarrier(owner);\n}','new CTCDegradableBarrier(thing);\n}')
    t=g('004d60a2'); t=one(t,'CTCFineDialogue(CThing* owner);','CTCFineDialogue(CThing& owner);'); t=one(t,'    CThing* owner = (CThing*)&thing;\n',''); tx['004d60a2']=one(t,'new CTCFineDialogue(owner);\n}','new CTCFineDialogue(thing);\n}')
    tx['007ddcc0']=one(g('007ddcc0'),'action(Creature, animation);','action(*Creature, animation);')
    t=g('0089b110'); t=one(t,'struct MovieResource:','struct CScriptGameResourceObjectMovie:'); t=one(t,'MovieResource(CGameScriptInterface*,bool);','CScriptGameResourceObjectMovie(CGameScriptInterface&,bool);')
    t=one(t,'sizeof(MovieResource)','sizeof(CScriptGameResourceObjectMovie)'); tx['0089b110']=one(t,'new MovieResource(this,true)','new CScriptGameResourceObjectMovie(*this,true)')
    tx['007026a0']=conv(g('007026a0'),'CTCBase',[0])
    # 0x00742FA0 is the static factory (ecx = the thing), not a clone: its PDB name, and the constructor from the thing
    t=g('00742fa0'); i=t.index('// Virtual clone:')
    s='?Alloc@CModeDragonHover@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z'
    t='// Leaf: '+s+'\n'+t[:i].replace('; the stand-in passes the incoming register as `*this`','').replace('CModeDragonHover::CModeDragonHover(const CModeDragonHover&)','CModeDragonHover::CModeDragonHover(CThing&)')+"""// A __fastcall factory: allocates sizeof(CModeDragonHover) = 0x80, null-checks the block and runs the constructor @ 0x00741B60 on it
// with the incoming thing (ecx). Naming: Ego_r + FableWin """+s+""";
// the registry at 0x0073B130 calls it by that name. The sibling factory is 0x0073A540 (CModeDragonFireBeam).
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"      // CTCCreatureModeManager::CModeBase, the factory's PDB return type
class CThing;

namespace NCreatureMode {
class CModeDragonHover { public:
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0x80];       // sizeof(CModeDragonHover) = 0x80
    CModeDragonHover(CThing& owner);                   // 0x00741B60
};
}

CTCCreatureModeManager::CModeBase* __fastcall NCreatureMode::CModeDragonHover::Alloc(CThing& thing)
{
    return (CTCCreatureModeManager::CModeBase*)new CModeDragonHover(thing);
}
"""
    tx['00742fa0']=t
    t=g('007a7d10'); t=one(t,'class CTCBattleCharge {\n','class CTCBattleCharge { private: void FinishMove(CThingCreatureBase& creature, bool hitSomething);   // 0x007A7BF0\n')
    t=one(t,'    void FinishMove(CThingCreatureBase* creature, bool hitSomething);   // 0x007A7BF0\n',''); tx['007a7d10']=one(t,'FinishMove((CThingCreatureBase*)Thing, false);','FinishMove(*(CThingCreatureBase*)Thing, false);')
    for a,t in tx.items():
        os.makedirs(os.path.dirname(root+'/'+F[a]),exist_ok=True); open(root+'/'+F[a],'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
    if root=='.': open(K+'rows.txt','w').write('\n'.join(sorted(tx))+'\n')
    print(len(tx),'rows')
