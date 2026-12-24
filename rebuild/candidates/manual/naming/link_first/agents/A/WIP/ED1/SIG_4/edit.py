"""edit.py ROOT [ALLPLAIN|ADDR..] : E1_SIG_4 texts: CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30 with all its callers, and the constructors among them that take references in the PDBs"""
import sys,re,os,subprocess
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from refparam import conv,balanced,split,mask
K=os.path.dirname(os.path.abspath(__file__))+'/'; root=sys.argv[1]; plain=set(sys.argv[2:]); tx={}; F={}
RS2='rebuild/candidates/manual/naming/link_first/name_risk/research/RS2/rows/'
LENT=set('008ccbd0 008ccc10 008ccd70 00953630 0096af60 0096ff10 009702d0'.split())
HOMES={'008c95b0':('CCreatureAction_BanditKingUnstuck',[0,1]),'008cbca0':('CCreatureAction_SummonerFlameSlice',[0,1]),'008ccbd0':('CCreatureAction_BalverineDropInFromSky',[0]),'008ccc10':('CCreatureAction_BalverineDropInFromSky',[0,1]),
 '008e49c0':('CCreatureAction_SnapDragonOutOf',[0,1]),'008f4d00':('CCreatureAction_DragonFlight',[0,1]),'00962920':('CCreatureAction_IceTrollIcicleAttack',[0,1]),'0096c010':('CCreatureAction_WhisperJumpIntoSky',[0,1])}
def rd(p): return open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def g(a):
    if a not in tx:
        F[a]=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; src=F[a]
        if os.path.exists(RS2+a+'.cpp') and a not in LENT|plain and 'ALLPLAIN' not in plain:
            if subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',F[a]]).returncode: print('changed since the snapshot, kept plain',a)
            else: src=RS2+a+'.cpp'
        tx[a]=rd(src)
    return tx[a]
def ref(w):
    s=w.strip(); ld=w[:len(w)-len(w.lstrip())]
    if s.startswith('&') : return ld+s[1:]
    if s.startswith('(CThing*)&'): return ld+'(CThing&)'+s[10:]
    m=re.match(r'reinterpret_cast<CThing\*>\(&(\w+)\)$',s)
    if m: return ld+'reinterpret_cast<CThing&>(%s)'%m[1]
    if re.fullmatch(r'\w+',s) or s.startswith('('): return ld+'*'+s
    return ld+'*('+s+')'
rows=open(K+'group.txt').read().split()
for a in rows:
    t=g(a); n0=0
    t,n0=re.subn(r'(CCombatActionBase\(CThingCreatureBase\s*)\*( \w+, CThing\s*)\*( \w+, long \w+,)',r'\1&\2&\3',t)
    t,n1=re.subn(r'(CCombatActionBase\(CThingCreatureBase\s*)\*( \w+, long \w+,)',r'\1&\2',t)
    if a=='00857f30': tx[a]=t; continue
    x=re.search(r'(?m)^\s*:\s*CCombatActionBase\(',t)
    if x:
        i=x.end()-1; e=balanced(t,i); A=split(t[i+1:e-1])
        # what the declaration in this text takes now
        if len(A)==4 and (n0 or re.search(r'CCombatActionBase\(CThingCreatureBase& \w+, CThing& \w+, long',t)):
            if n0: A[0]=ref(A[0]); A[1]=ref(A[1])
            else: print('header or reference already',a,A[:2])
        elif len(A)==3 and n1: A[0]=ref(A[0])
        t=t[:i+1]+','.join(A)+t[e-1:]
    else: print('no base call',a,n0,n1)
    tx[a]=t
from refparam import body_ref
t=tx['00857f30']; i=t.index('CCombatActionBase::CCombatActionBase(CThingCreatureBase& owner, CThing& target, long actionCode'); j=t.index('{',i); 
m=mask(t); q=t.index(')',i)+1; f=balanced(m,m.index('{',i)); b=body_ref(body_ref(t[q:f],'owner'),'target'); tx['00857f30']=t[:q]+b+t[f:]
for a,(n,p) in HOMES.items():
    log=[]; tx[a]=conv(tx[a],n,p,log); print(a,n,[l[1] for l in log])
def r(a,*prs):
    t=g(a)
    for q in prs:
        o,n,c=q if len(q)==3 else q+(1,); code=re.sub(r'(?m)^\s*//[^\n]*','',t); k=code.count(o) if '//' not in o else t.count(o)
        if k!=c and t.count(o)!=c: print('LOOK',a,repr(o[:90]),k,t.count(o)); continue
        t=t.replace(o,n)
    tx[a]=t
r('0096af60',('struct CCreatureAction_WhisperLand : CCombatActionBase {   // ctor 0x008CCBD0\n    CCreatureAction_WhisperLand(CThingCreatureBase* creature);','class CCreatureAction_BalverineDropInFromSky : public CCombatActionBase { public:   // ctor 0x008CCBD0\n    CCreatureAction_BalverineDropInFromSky(CThingCreatureBase& creature);'),('CCreatureAction_WhisperLand(GetCreature())','CCreatureAction_BalverineDropInFromSky(*GetCreature())'))
r('008ccd70',('    CCreatureAction_BalverineDropInFromSky(CThingCreatureBase* owner); // 0x008CCBD0\n};\nnamespace N_008ccc10 { struct CCreatureAction_BalverineLungeAttack : CCreatureAction_BalverineDropInFromSky {   // vtable 0x01283A54\n    CCreatureAction_BalverineLungeAttack(CThingCreatureBase* owner, CThing* target);    // 0x008CCC10\n}; } using N_008ccc10::CCreatureAction_BalverineLungeAttack;\n','    CCreatureAction_BalverineDropInFromSky(CThingCreatureBase& owner); // 0x008CCBD0\n    CCreatureAction_BalverineDropInFromSky(CThingCreatureBase& owner, CThing& target);    // 0x008CCC10\n};\n'),
 ('new CCreatureAction_BalverineLungeAttack(PCreature, ((CThing*)PTarget.GetPItem()));','new CCreatureAction_BalverineDropInFromSky(*(CThingCreatureBase*)PCreature, *((CThing*)PTarget.GetPItem()));'),('new CCreatureAction_BalverineDropInFromSky(PCreature.GetPItem());','new CCreatureAction_BalverineDropInFromSky(*PCreature.GetPItem());'))
r('008c8f70',('    CCreatureAction_BanditKingUnstuck(CThingCreatureBase* owner)\n        : CCombatActionBase(*owner,','    CCreatureAction_BanditKingUnstuck(CThingCreatureBase& owner)\n        : CCombatActionBase(owner,'),('    CCreatureAction_BanditKingUnstuck(CThingCreatureBase* owner, CThing* target);','    CCreatureAction_BanditKingUnstuck(CThingCreatureBase& owner, CThing& target);'),
 ('CCreatureAction_BanditKingUnstuck(creature, ((CThing*)PTarget.GetPItem()))','CCreatureAction_BanditKingUnstuck(*creature, *((CThing*)PTarget.GetPItem()))'),('CCreatureAction_BanditKingUnstuck(PCreature.GetPItem())','CCreatureAction_BanditKingUnstuck(*PCreature.GetPItem())'))
r('008e06e0',('    CCreatureAction_SnapDragonOutOf(CThingCreatureBase* owner, CThing* thing);','    CCreatureAction_SnapDragonOutOf(CThingCreatureBase& owner, CThing& thing);'),('CCreatureAction_SnapDragonOutOf(creature, PTarget.GetPItem())','CCreatureAction_SnapDragonOutOf(*creature, *PTarget.GetPItem())'))
for a,t in tx.items():
    os.makedirs(os.path.dirname(root+'/'+F[a]),exist_ok=True); open(root+'/'+F[a],'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
if root=='.': open(K+'rows.txt','w').write('\n'.join(sorted(tx))+'\n')
print(len(tx),'rows')
