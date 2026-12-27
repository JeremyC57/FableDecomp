# gen5.py : thin rows of C_AISTATE_5 (constructors, slot 0, destructors) from the trial objects of the Alloc files; HAND0.tsv, new_names.tsv, HOME_CHANGE.tsv
import re,sys,os,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_5/'; W=S+'wt_coord/'
sys.path.insert(0,L+'r/AIS/'); import genthin as GT
A={'ApprenticeHero':'00901dc5','SkillPractice':'00901dc5','MinionReactToCrime':'009028e3','MinionReactToCrimeFromSleep':'009028e3','DeedReactionRoot':'00902acc','DeedReactionRootFromSleep':'00902acc','CarryCrateAndFollow':'00902bce','WhisperRetreat':'00902c29','Guildmaster':'009032fc','HoverHornetQueen':'00903351','WhisperPotionCombat':'00903479','HoverWanderAroundThing':'00902e5f','SummonerCharge':'00902f17','SummonerLightningAttack':'00902ebd','WorkInWarehouse':'009024ae','TavernServer':'00902be4','TavernKeeper':'00902bfd','MinionGuardFollowPlayer':'008fed9b','MinionMotherProtectFamily':'00901fd1','NonVillageGuardPatrol':'00902302','KidPlayHopscotch':'0090243a','TellStory':'0090248a','StayNearFoodHall':'0090256c'}
OWN={'00901dc5':'SkillPractice','009028e3':'MinionReactToCrimeFromSleep','00902acc':'DeedReactionRootFromSleep'}
CT={'ApprenticeHero':'008fe862','SkillPractice':'008fe8a6','MinionReactToCrime':'00900b41','DeedReactionRoot':'00901178','DeedReactionRootFromSleep':'009011b8','CarryCrateAndFollow':'00901658','WhisperRetreat':'00901867','Guildmaster':'009030cb','HoverHornetQueen':'0090310e','WhisperPotionCombat':'009031ba','HoverWanderAroundThing':'00902907','SummonerCharge':'00902d2f','SummonerLightningAttack':'00902d03','WorkInWarehouse':'008ffd3a','TavernServer':'009016d9','TavernKeeper':'00901783','MinionGuardFollowPlayer':'008fd38f','MinionMotherProtectFamily':'008fee89','NonVillageGuardPatrol':'008ff5d6','KidPlayHopscotch':'008ffbee','TellStory':'008ffcf0','StayNearFoodHall':'00900129'}
G0={'ApprenticeHero':('00901da9','0128aec4'),'SkillPractice':('00901de9','0128af1c'),'MinionReactToCrime':('00900b65','0128c558'),'MinionReactToCrimeFromSleep':('00900b93','0128c594'),'DeedReactionRoot':('0090119c','0128c9c0'),'DeedReactionRootFromSleep':('009011ca','0128c9fc'),'CarryCrateAndFollow':('0090169a','0128ccd8'),'WhisperRetreat':('00901892','0128cdcc'),'Guildmaster':('00903312','0128d444'),'HoverHornetQueen':('00903367','0128d484'),'WhisperPotionCombat':('0090348f','0128d5ec'),'HoverWanderAroundThing':('0090292e','0128d1bc'),'SummonerCharge':('00902f2d','0128d2dc'),'SummonerLightningAttack':('00902ed3','0128d2a0'),'WorkInWarehouse':('008ffd5e','0128bc80'),'TavernServer':('00901734','0128cd14'),'TavernKeeper':('009017d6','0128cd50'),'MinionGuardFollowPlayer':('008fedbf','01288dcc'),'MinionMotherProtectFamily':('008feead','0128b2e4'),'NonVillageGuardPatrol':('008ff5fa','0128b87c'),'KidPlayHopscotch':('008ffc12','0128bb90'),'TellStory':('008ffd02','0128bc44'),'StayNearFoodHall':('0090014d','0128be88')}
D1={'ApprenticeHero':'008fe880','MinionReactToCrime':'008fe094','DeedReactionRoot':'008fe394','CarryCrateAndFollow':'009016b6','Guildmaster':'0090332e','HoverHornetQueen':'00903383','SummonerLightningAttack':'00902eef','SummonerCharge':'00902f49','TavernServer':'00901750','TavernKeeper':'009017f2'}
F={}
for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split(): F[l[-12:-4]]=l
SS={q[0]:q[1] for q in (l.split('\t') for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}
def head_leaf(a):
    m=re.search(r'^// Leaf: (\S+)',open(W+F[a],encoding='latin-1').read(),re.M); return SS.get(a) or (m[1] if m else '?')
def eq(p,a,leaf):
    o=subprocess.run(['python3',L+'tools/eqretail.py',R+'e/%s.obj'%p,a,'^'+re.escape(leaf)],capture_output=True,text=True,cwd=W).stdout
    m=re.search(r' (\d+) (EQ|NEQ)',o); return (int(m[1]),m[2],o) if m else (0,'MISSING',o)
pdb={}
for n,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv')):
    for l in open(L+'tt/act2/vt/ghidra_out/'+f,errors='replace'):
        for x in l.rstrip('\n').split('\t')[1:]: pdb.setdefault(x,set()).add(n)
wh=lambda p,c:'CAIStateGroup_%s::Alloc 0x%s'%(OWN.get(p,c),p.upper())
H=['']; N=[]; HC=[]; bad=0
def put(a,leaf):
    global bad
    o=head_leaf(a); N.append('%s\t%s'%(a,leaf))
    if o!=leaf: H.append('%s\t%s\t%s\t%s'%(a,o,leaf,a))
own=lambda p:F[p][len('rebuild/'):]
for c,a in CT.items():
    p=A[c]; leaf='??0CAIStateGroup_%s@@QAE@XZ'%c; n,k,o=eq(p,a,leaf); print(a,c,'ctor',n,k); bad+=k!='EQ'
    GT.thin('C_AISTATE_5',a,p,'// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of\n//   %s writes it, together with the class table, so this row includes that file and has no code of its own.'%wh(p,c)); put(a,leaf)
    HC.append('%s\tNODUPLICATES\tANY\tdefault constructor, compiler-generated in Ego_r.pdb and FableWin.pdb; the class has an Alloc factory (rule R1) (home_change.py MAY list)'%a)
for c,(a,t) in G0.items():
    p=A[c]; leaf='??_GCAIStateGroup_%s@@UAEPAXI@Z'%c; n,k,o=eq(p,a,leaf); print(a,c,'slot 0',n,k); bad+=k!='EQ'
    q=sorted(pdb.get(leaf,()),reverse=True)
    open(R+'e/%s.cpp'%a,'w').write('''// CAIStateGroup_%s::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the destructor, then operator delete when bit 0 of flags is set; returns this
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall, `ret 4`; slot 0 of the class table 0x%s (RTTI .?AVCAIStateGroup_%s@@). Name: %s.
// Unit (account C, 2026-12-26): the file of %s, whose object emits the class table and with it this function (no code of its own).
#include "../%s"
'''%(c,leaf,a.upper(),n,t.upper(),c,', '.join(q) if q else 'the class name of the RTTI',wh(p,c),own(p))); put(a,leaf)
CN={'00a01c10':'CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10','008fd288':'CAIStateGroupBase::~CAIStateGroupBase 0x008FD288','004406d0':'std::vector<CIntelligentPointer<CThing> >::~vector 0x004406D0','008fd769':'CAIStateGroup_EnemyCreatureBase::~CAIStateGroup_EnemyCreatureBase 0x008FD769','008fe0b2':'CAIStateGroup_VersusEnemyBase'}
for c,a in D1.items():
    p=A[c]; leaf='??1CAIStateGroup_%s@@UAE@XZ'%c; n,k,o=eq(p,a,leaf); print(a,c,'dtor',n,k); bad+=k!='EQ'
    cal=[]; 
    for x,y in re.findall(r'0x\w+ 0x(\w+) \S+ (\S+)',o):
        x=x.zfill(8); s=CN.get(x) or '%s 0x%s'%(y,x.upper())
        if s not in cal: cal.append(s)
    q=sorted(pdb.get(leaf,()))
    open(R+'e/%s.cpp'%a,'w').write('''// CAIStateGroup_%s::~CAIStateGroup_%s() -- compiler-generated: the class's own members from the last to the first, then the base class
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall, `ret`; both PDBs mark it compiler-generated. Name: %s.
// Callees: %s. Caller: the deleting destructor 0x%s.
// Unit (account C, 2026-12-26): the file of %s, whose object writes this function (no code of its own).
#include "../%s"
'''%(c,c,leaf,a.upper(),n,', '.join(q) or 'NO PDB',', '.join(cal),G0[c][0].upper(),wh(p,c),own(p))); put(a,leaf)
    HC.append('%s\tNODUPLICATES\tANY\tdestructor, compiler-generated in Ego_r.pdb and FableWin.pdb (class records), implicit in the class (home_change.py MAY list)'%a)
for a in ('00903134','00903137','0090292b','0095aa00','0095ab30','00966930','009685c0'):   # homes of table slots whose name was a stand-in, and ClearUpBabies
    put(a,re.search(r'^// Leaf: (\S+)',open(R+'e/%s.cpp'%a).read(),re.M)[1])
I=sorted(set(A.values())|{l.split('\t')[0] for l in N}); open(R+'in.txt','w').write('\n'.join(I)+'\n'); open(R+'all.txt','w').write('\n'.join(I)+'\n')
for p in sorted(set(A.values())): N.append('%s\t%s'%(p,head_leaf(p)))
HD=[]
for l in HC:
    a=l.split('\t')[0]; HD.append(l)
open(R+'HOME_CHANGE.all','w').write('\n'.join(HD)+'\n')
open(R+'HAND0.tsv','w').write('\n'.join(H[1:])+'\n'); open(R+'new_names.tsv','w').write('\n'.join(N)+'\n')
os.makedirs(L+'extra/C_AISTATE_5',exist_ok=True); open(L+'extra/C_AISTATE_5/HOME_CHANGE.tsv','w').write('address\tfrom\tto\trule\n'+'\n'.join(HC)+'\n')
print('rows',len(I),'not EQ',bad,'renamed',len(H)-1)
