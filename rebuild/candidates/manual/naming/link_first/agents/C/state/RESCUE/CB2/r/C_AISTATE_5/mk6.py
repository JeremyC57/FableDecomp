# mk6.py : the six classes whose Alloc file had a local class although engine/<Class>.h exists: header switch + Alloc text on the header
import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_5/'; W=S+'wt_coord/rebuild/'
F={l[-12:-4]:l for l in subprocess.run(['git','-C',W,'ls-files','src/compiled'],capture_output=True,text=True).stdout.split()}
AL='static CAIStateGroupBase* FABLE_FASTCALL Alloc();'
def hdr(c,anchor,lines):
    p=W+'include/engine/CAIStateGroup_%s.h'%c; t=open(p,newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; an=anchor.replace('\n',nl); assert t.count(an)==1,(c,t.count(an)); i=t.index(an)+len(an)
    U='FABLE_RETAIL_CAISTATEGROUP_%s_ALLOC_UNIT'%c.upper()
    a='#ifdef %s   // opt-in (account C, 2026-12-26), off by default: the other members that Ego_r.pdb and FableWin.pdb name and the Alloc file needs; declarations only, no layout change\n%s#endif\n'%(U,lines)
    open(R+'inc/engine/CAIStateGroup_%s.h'%c,'w',newline='').write(t[:i]+a.replace('\n',nl)+t[i:]); return U
def cls(c): return 'class CAIStateGroup_%s : public CAIStateGroupBase {\npublic:\n'%c
D={}
D['MinionGuardFollowPlayer']=('008fed9b',hdr('MinionGuardFollowPlayer',cls('MinionGuardFollowPlayer'),'    '+AL+'          // 0x008FED9B\n'),'',None)
D['MinionMotherProtectFamily']=('00901fd1',hdr('MinionMotherProtectFamily',cls('MinionMotherProtectFamily'),'    '+AL+'          // 0x00901FD1\n    virtual void Update();                                               // slot 12 0x00933BB0\n'),'#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_MINION_MOTHER_PROTECT_PASS33\n','const CThingCreatureBase')
D['NonVillageGuardPatrol']=('00902302',hdr('NonVillageGuardPatrol',cls('NonVillageGuardPatrol'),'    '+AL+'             // 0x00902302\n    virtual void Cleanup();                                                 // slot 9  0x0093CA60\n    virtual void Update();                                                  // slot 12 0x0093CB20\n'),''.join('#define FABLE_RETAIL_%s\n'%x for x in 'CCHARSTRING CCLASS BASE_OBJECT DEF_CLASS_BASE C3DVECTOR CTCBASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CINTELLIGENTPOINTER CAISTATEGROUP_NONVILLAGEGUARDPATROL'.split()),None)
D['KidPlayHopscotch']=('0090243a',None,'#define FABLE_RETAIL_CINTELLIGENTPOINTER\n','CThing')
D['TellStory']=('0090248a',hdr('TellStory','class CAIStateGroup_TellStory : public CAIStateGroup_WorkAtSchool {\n','public:\n    '+AL+'          // 0x0090248A\n'),'#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_INITSTATEGROUP\n#define FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_VIRTUAL_MODEL\n#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC\n',None)
D['StayNearFoodHall']=('0090256c',None,'#define FABLE_RETAIL_CINTELLIGENTPOINTER\n','CThingBuilding')
SP={'const CThingCreatureBase':'0x0065AAEC','CThing':'0x004A9710','CThingBuilding':'0x0050F3A0'}
for c,(a,U,df,it) in D.items():
    old=open(W+F[a],encoding='latin-1').read().split('\n'); hd=[]; skip=False
    for x in old:
        if not x.startswith('//'):
            if x.startswith('#pragma optimize') and len(hd)==2: continue
            break
        if re.match(r'// (Plan phase 5|Layout:|Shape:|History:|NF\d|BEST AFTER|The class has no engine header|R1 )',x): skip=True; continue
        if skip and re.match(r'//   ',x): continue
        skip=False; hd.append(x)
    hd.insert(2,'#pragma optimize("s",on)')
    t='\n'.join(hd)+'\n// Class (account C, 2026-12-26): engine/CAIStateGroup_%s.h. Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated, so the class declares none (rule R1)\n//   and this object holds it.\n#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS\n%s'%(c,df)
    if U: t+='#define %s\n'%U
    t+='#include "rebuild_abi.h"\n#include "fable_compiler.h"\n#include "fable_string.h"\n'
    if it:
        k=it.replace('const ',''); t+='#include "engine/CIntelligentPointer.h"\n// The deleting destructor of CIntelligentPointer<%s> is speed-mode code in Fable.exe, this file is size-mode code.\n'%it
        if it!=k: t+='class %s;\n#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED\n'%k
        t+='#define FABLE_SPEED_DELETING_DTOR_ITEM %s\n#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"\n'%it
    if c=='NonVillageGuardPatrol': t+='#include "engine/C3DVector.h"\n#include "engine/CThing.h"\n'
    t+='#include "engine/CAIStateGroup_%s.h"\n\nCAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_%s::Alloc()\n{\n    return new CAIStateGroup_%s;\n}\n'%(c,c,c)
    open(R+'e/%s.cpp'%a,'w').write(t); print(a,c,len(hd),max(map(len,hd)))
