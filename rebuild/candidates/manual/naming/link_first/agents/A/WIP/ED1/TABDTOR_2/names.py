"""names.py ROOT : slot functions of TABDTOR_2's tables under their right names: four kraken actions over the shared headers (anonymous namespace), DragonFlight::IsToFaceTarget over its class header"""
import sys,re,subprocess
root=sys.argv[1]; D='#define FABLE_RETAIL_'
SW='''BASE_OBJECT CCLASS DEF_CLASS_BASE CCHARSTRING CTHING CTHING_STATTYPEFLAGS CTHING_GETTC_ORIGINAL_CHAIN CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_DEREFERENCE CTCBASE CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS CTCKRAKEN_SETHEADTRACKING_INLINE KRAKEN_ROAR KRAKEN_ATTACK_ACTIONS'''.split()
INC='rebuild_abi.h fable_string.h engine/C3DVector.h engine/CIntelligentPointer.h engine/CCountedPointer.h stlport/fable_containers.h engine/CThingCreatureBase.h engine/CTCKraken.h engine/CDefPointer.h engine/CCreatureAction_KrakenRoar.h'.split()
FU='''{
    if (!Interrupt) {
        CTCKraken* kraken;
        PCreature->GetTC(&kraken);
        if (kraken->HasTargetBeenHitByKraken()) {
            if (!Interrupt)
                FinishAction();
        }
    }
    CCombatActionBase::FrameUpdate();
}
'''
B={'00923fd0':('Low','Initialise','''{
    if (LoopNum == 0) {
        CTCKraken* kraken;
        PCreature->GetTC(&kraken);
        kraken->SetHeadTracking(false);
    }
    CCombatActionBase::Initialise();
}
'''),'00924260':('High','Initialise','''{
    if (LoopNum == 0) {
        CTCKraken* kraken;
        PCreature->GetTC(&kraken);
        kraken->StartHighAttackBeam();
        kraken->SetHeadTracking(true);
    }
    CCombatActionBase::Initialise();
}
'''),'00924040':('Low','FrameUpdate',FU),'009242d0':('High','FrameUpdate',FU)}
def rd(a):
    f=root+'/'+subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; return f,open(f,encoding='utf-8',newline='').read().replace('\r\n','\n')
def wr(f,t): open(f,'w',encoding='utf-8',newline='').write(t)
for a,(k,m,b) in B.items():
    f,t=rd(a); h=t[:t.index('#include')]; o='// Leaf: ?%s@\n'%m; assert h.count(o)==1; c='CCreatureAction_Kraken%sAttackLoop'%k; h=h.replace(o,'// Leaf: ?%s@%s@?A0x\n'%(m,c))
    h=re.sub(r'// Plan phase 3 [^\n]*\n','',h)
    wr(f,h+''.join(D+x+'\n' for x in SW)+''.join('#include "%s"\n'%x for x in INC)+'namespace {\nvoid %s::%s()\n%s}\n'%(c,m,b))
f,t=rd('008f55f0')
wr(f,'''// CCreatureAction_DragonFlight::IsToFaceTarget() const -- returns the FaceTarget member
// Leaf: ?IsToFaceTarget@CCreatureAction_DragonFlight@@UBE_NXZ
// Name: slot 73 of vftable 0x01288544 (RTTI .?AVCCreatureAction_DragonFlight@@), Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFLIGHT_VIRTUAL_MODEL
#include "engine/CCreatureAction_DragonFlight.h"
bool CCreatureAction_DragonFlight::IsToFaceTarget() const { return FaceTarget; }
'''); print('5 rows')
