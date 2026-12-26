# mkhdr.py : the 17 new shared headers of C_AISTATE_6 from Fable.exe's class tables (rttivt.tsv), the class records (mem_all.py) and the PDB names
import re,os,subprocess,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_6/'
B={'FireflyWander':'FlyingThingBase','SmallBirdWander':'FlyingThingBase','BirdFlyToFood':'FlyingThingBase','ButterflyWander':'FlyingThingBase','CleanWork':'Clean','MinionSitAtSchool':'MinionSitOnSeatBase','MinionBehaviourSad':'BehaviourBase'}
SZ=dict(FireflyWander=0x34,SmallBirdWander=0x24,BirdFlyToFood=0x34,StayNearSchool=0x14,CleanWork=0x28,CreatureGoUnderground=0x14,CreatureIdleUnderground=0x14,MinionReactToUnconsciousPerson=0x1c,MinionReactToEnemy=0x1c,MinionSitAtSchool=0x3c,ButterflyWander=0x30,NymphFloatAround=0x24,MinionBehaviourGreetCreature=0x1c,MinionReactToBurglary=0x1c,BoastingCrowdMember=0x1c,SleepOnFloor=0x20,MinionBehaviourSad=0x44)
AL=dict(l.split() for l in open(R+"alloc.tsv")); GN=dict(l.split() for l in open(R+"getname.tsv"))
vt={}
for l in open(L+'tt/rttivt.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('CAIStateGroup_'): vt.setdefault(p[0][14:],{})[int(p[2])]=(p[3],p[1])
nm={}
for f in ('Ego_r','FableWin'):
    for l in open(S+'research/pdbnames/%s.txt'%f,errors='replace'):
        m=re.match(r'\?(\w+)@CAIStateGroup_(\w+)@@(\w)',l)
        if m and m[2] in SZ: nm.setdefault(m[2],{}).setdefault(m[1],l.strip())
rec={}
for f in ('Ego_r','FableWin'):
    o=subprocess.run(['python3',L+'tools/mem_all.py',S+'research/tpi/%s.tpi'%f,'^CAIStateGroup_(%s)$'%'|'.join(SZ)],capture_output=True,text=True).stdout
    for l in o.splitlines():
        m=re.match(r'0x\w+ CAIStateGroup_(\w+) (.*)',l); rec[f,m[1]]=eval(m[2])
SIG={'Update':'void Update()','IsRunnable':'bool IsRunnable()','OnActivate':'void OnActivate()','OnReplace':'void OnReplace()','InitLeaf':'void InitLeaf()','IsRunnableLeaf':'bool IsRunnableLeaf()','OnActivateLeaf':'void OnActivateLeaf()','CleanupLeaf':'void CleanupLeaf()',
 'Initialise':'void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority script_priority, const CCharString& name)','IsStillValid':'bool IsStillValid() const','GetLeafConfrontationSpeech':'EReactionSpeechType GetLeafConfrontationSpeech() const',
 'GetBuilding':'CThingBuilding* GetBuilding()','InitCreaturePosition':'bool InitCreaturePosition()','IsStateGroupStillValid':'bool IsStateGroupStillValid() const','AllocChairSittingMode':'NCreatureMode::CModeSitBase* AllocChairSittingMode() const','GetPOwnerObject':'bool GetPOwnerObject(CThing** owner)'}
NV={'MinionReactToUnconsciousPerson':[('FindUnconsciousPerson','CThingCreatureBase* FindUnconsciousPerson() const','00937c20'),('FindUndiscoveredUnconsciousPerson','CThingCreatureBase* FindUndiscoveredUnconsciousPerson() const','00937b10')],
 'MinionBehaviourSad':[('FoundDeadSpouse','bool FoundDeadSpouse()','0096f180')]}
TY={'C3DVector':'C3DVector','ulong':'unsigned long','bool':'bool','float':'float'}
lay={}
for l in open(S+'wt_coord/ghidra_out/struct_layouts_egor.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('CAIStateGroup_') and p[0][14:] in SZ and p[4]!='_padding_': lay.setdefault(p[0][14:],[]).append((int(p[2]),p[3],p[4]))
STD={1:'Initialise',2:'OnActivate',3:'InitCreaturePosition',5:'IsStillValid',10:'OnReplace',11:'IsRunnable',12:'Update'}
BEH={14:'InitLeaf',15:'IsRunnableLeaf',16:'OnActivateLeaf',17:'CleanupLeaf',18:'GetLeafConfrontationSpeech'}
SIT={14:'IsStateGroupStillValid',15:'AllocChairSittingMode',16:'GetPOwnerObject'}
for c in SZ:
    b=B.get(c,''); base={'':'CAIStateGroupBase','BehaviourBase':'CAIStateGroupBehaviourBase'}.get(b,'CAIStateGroup_'+b); base='CAIStateGroup_WorkBase<CAIStateGroupBase>' if c=='StayNearSchool' else base; G='FABLE_ENGINE_CAISTATEGROUP_%s_H'%c.upper(); n='CAIStateGroup_'+c
    tab=vt[c][0][1]; meth={0:[],1:[],2:[]}
    for s,(f,_) in sorted(vt[c].items()):
        if s==0: continue
        g=STD.get(s) or (BEH if b=='BehaviourBase' else SIT if c=='MinionSitAtSchool' else {14:'GetBuilding'})[s]
        k=nm[c][g].split('@@',1)[1][0]; acc={'U':2,'M':1,'E':0}[k]
        for q in ('Ego_r','FableWin'):
            at=[x for x in rec[q,c] if x[0]==g][0][1].split()[0][5:]; assert int(at,16)&3==acc+1,(c,g,at)
        meth[acc].append(('    virtual '+SIG[g]+';','slot %d 0x%s'%(s,f.upper())))
    h=[]; w=h.append; w('#ifndef '+G); w('#define '+G); m=lay.get(c,[])
    w('// %s : %s. Class table 0x%s (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.'%(n,base,tab.upper()))
    if m:
        fo={x[0]:int(x[1].split('off=')[1]) for x in rec['FableWin',c] if x[1].startswith('MEMBER')}; d={fo[y]-o for o,_,y in m}; assert len(d)==1,(c,d); d=d.pop()
        w('// Offsets: those of Fable.exe, which are Ego_r.pdb\'s; FableWin.pdb has every member %d bytes later.'%d if d else '// Offsets: those of Fable.exe, the same in both PDBs.')
    for q in ('Ego_r','FableWin'):
        for x in rec[q,c]:
            if x[0].strip('~')==n: assert 'compgen=1' in x[1],(c,x)
    w('// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.')
    w('// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS'+{'FlyingThingBase':'; a file that creates one, FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR','Clean':'; a file that creates one, FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR','MinionSitOnSeatBase':', FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27, FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL and _REAL_POWNER','BehaviourBase':' and FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE'}.get(b,'')+('; FABLE_RETAIL_CINTELLIGENTPOINTER for the pointer member' if any('CIntell' in t for _,t,_ in m) else '')+'.')
    w('#include "fable_compiler.h"'); w('#include "rebuild_abi.h"')
    if any(t=='C3DVector' for _,t,_ in m): w('#include "engine/C3DVector.h"')
    if any('CIntell' in t for _,t,_ in m): w('#include "engine/CIntelligentPointer.h"')
    w('#include "engine/%s.h"'%base.split('<')[0])
    if c=='CleanWork': w('class CThingBuilding;')
    if c=='MinionSitAtSchool': w('class CThing;\nnamespace NCreatureMode { class CModeSitBase; }')
    if any(re.search(r'\bCThing(_|>|$)',t) for _,t,_ in m): w('class CThing;')
    if any('CThingCreatureBase' in t for _,t,_ in m) or c=='MinionReactToUnconsciousPerson': w('class CThingCreatureBase;')
    w('class CCharString;')
    if any(s==1 for s in vt[c]): w('class CAIBrain; class CThingAICreature;')
    w('class %s : public %s {'%(n,base)); w('public:')
    ln=lambda x,y: w(x.ljust(72)+' // '+y)
    ln('    static CAIStateGroupBase* FABLE_FASTCALL Alloc();','0x'+AL[c].upper())
    ln('    static CCharString FABLE_FASTCALL GetName();','0x'+GN[c].upper())
    for x,y in meth[2]: ln(x,y)
    if meth[1]: w('protected:'); [ln(x,y) for x,y in meth[1]]
    if m or c in NV:
        w('private:')
        for g,sg,a in NV.get(c,[]): assert nm[c][g].split('@@',1)[1][0]=='A'; ln('    '+sg+';','0x'+a.upper())
        for o,t,y in m:
            at=[x for x in rec['Ego_r',c] if x[0]==y][0][1].split()[1]; assert at=='attr=1',(c,y,at)
            t=t.replace('CThing_const_','const CThing'); ln('    %s %s;'%(TY.get(t,t),y),'+0x%02x'%o)
    w('};'); w('FABLE_STATIC_ASSERT(sizeof(%s) == 0x%x);'%(n,SZ[c])); w('#endif // '+G)
    open(R+'inc/engine/%s.h'%n,'w').write('\n'.join(h)+'\n')
