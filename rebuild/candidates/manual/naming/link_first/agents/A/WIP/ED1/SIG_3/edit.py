"""edit.py ROOT : E1_SIG_3 texts: base constructors (creature action, shot definition) and four functions take their PDB signature together with all their callers. LENT rows of C: only the declaration and the call change"""
import sys,re,os,subprocess
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from refparam import conv,balanced,split
from allocrow import alloc
K=os.path.dirname(os.path.abspath(__file__))+'/'; root=sys.argv[1]; plain=set(sys.argv[2:]); tx={}; F={}
RS2='rebuild/candidates/manual/naming/link_first/name_risk/research/RS2/rows/'
LENT=set('004d545a 004d5500 004d5575 007bbc65 004dca3a 004dca91 004dcae9 007ee7e0 00842370 008424f0 00842570 00842960 00842c70 00843510 008440c0 00860060 00865940 0087e7a0 008ab9d0 008d5200 008d5280 008ed650 00945410 004859ad 00a2f2d0 00aeb2d0 00b9ab30'.split())
def rd(p): return open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def g(a):
    if a not in tx:
        F[a]=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; src=F[a]
        if os.path.exists(RS2+a+'.cpp') and a not in LENT|plain and 'ALLPLAIN' not in plain:
            assert not subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',F[a]]).returncode,a; src=RS2+a+'.cpp'
        tx[a]=rd(src)
    return tx[a]
def r(a,*prs):
    t=g(a)
    for q in prs:
        o,n,c=q if len(q)==3 else q+(1,); code=re.sub(r'(?m)^\s*//[^\n]*','',t); k=code.count(o) if '//' not in o else t.count(o)
        if k!=c and t.count(o)!=c: print('LOOK',a,repr(o[:90]),k,t.count(o)); continue
        t=t.replace(o,n)
    tx[a]=t
def cv(a,name,pos,want=None):
    log=[]; tx[a]=conv(g(a),name,pos,log); k=[l[1] for l in log]
    if (want and k!=want) or not want: print(a,name,k)
D,X='decl','call'
# 00693B30 CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long)
ACT='007eb2d0 007ee7e0 00842370 008424f0 00842570 00842740 00842960 00842c70 008430b0 00843510 00843790 00843840 008438c0 008440c0 00860060 00865940 0087e7a0 008ab9d0 008c7fd0 008d5200 008d5280 008ed650 00916590 00945410'.split()
for a in ACT:
    t=g(a)
    if a not in LENT:   # the animation lookup 0x006924B0 is a protected static of the base class (PDB name, landed)
        m=re.search(r'(?m)^(?:const )?CAnimationEntry\s*[*&] __fastcall (\w+)\(CThingCreatureBase\s*\* \w+, const CCharString& \w+\);[^\n]*\n',t)
        if not m: print('LOOK no lookup',a)
        else:
            fn=m[1]; t=t[:m.start()]+t[m.end():]
            q=re.search(r'(?m)^[ \t]+CCreatureActionBase\(CThingCreatureBase\s*\* owner,',t); assert q,a
            t=t[:q.start()]+'protected:\n    static const CAnimationEntry& __fastcall GetRandomAnimFromName(const CThingCreatureBase& creature, const CCharString& name);   // 0x006924B0\npublic:\n'+t[q.start():]
            t=re.sub(r'\*?\b%s\((&?)((?:\([\w* ]+\))?[\w]+(?:\(\))?), '%fn,lambda k:'GetRandomAnimFromName(%s, '%(k[2] if k[1] else '*'+k[2]),t)
    pos=[0] if re.search(r'CCreatureActionBase\(CThingCreatureBase\s*\* owner, float \w+, float \w+, const CAnimationEntry& ',t) else [0,3]
    t,n=re.subn(r'(CCreatureActionBase\(CThingCreatureBase\s*)\*( owner, float \w+, float \w+, )(?:const )?CAnimationEntry\s*[*&] ',r'\1&\2const CAnimationEntry& ',t); assert n==1,(a,n)
    x=re.search(r'(?m)^\s*:\s*CCreatureActionBase\(',t); assert x,a; i=x.end()-1
    e=balanced(t,i); A=split(t[i+1:e-1]); w=A[0].strip(); A[0]=w[1:] if w.startswith('&') else '*'+w
    v=A[3]; s=v.strip(); ld=v[:len(v)-len(v.lstrip())]
    if pos==[0,3] and not s.startswith('GetRandomAnimFromName('): A[3]=ld+'*'+s
    tx[a]=t[:i+1]+','.join(A)+t[e-1:]
r('00693b30',('CCreatureActionBase(CThingCreatureBase*,float,float,const','CCreatureActionBase(CThingCreatureBase&,float,float,const')); cv('00693b30','CCreatureActionBase::CCreatureActionBase',[0],[D])
# the constructors of that list that take pointers themselves (none of them calls the target form 0x00857F30)
cv('007eb2d0','CCreatureAction_AddRealObjectToInventory',[0,1],[D,D]); tx['007eb2d0']=re.sub(r'(CCreatureAction_AddRealObjectToInventory\(CThingCreatureBase& \w+, )CThing&',r'\1CThingObject&',tx['007eb2d0'])
r('007eb390',('(class CThingCreatureBase* creature, CThingObject* object);','(class CThingCreatureBase& creature, CThingObject& object);'),('CCreatureAction_AddRealObjectToInventory(creature, static_cast<CThingObject*>(ParentThing))','CCreatureAction_AddRealObjectToInventory(*creature, *static_cast<CThingObject*>(ParentThing))'))
cv('00842740','CCreatureAction_PlayIntoLoopOutOfAnimation',[0],[D,D]); cv('00843790','CCreatureAction_DowseFire',[0,1],[D,D]); cv('00916590','CCreatureAction_PickUpGoods',[0,1],[D,D])
r('00915890',('CCreatureAction_FetchGoods','CCreatureAction_PickUpGoods',3),('(CThingCreatureBase* creature, CThing* target, long good);   // 0x00916590','(CThingCreatureBase& creature, CThing& target, const CCharString& animation);   // 0x00916590'),
 ('action(GetCreature(), item, data[index]);','action(*GetCreature(), *item, *data[index]);'),('struct CLongVector {                            // STLport vector<long>, 12 bytes\n    long* Start;\n    long* Finish;\n    long* EndOfStorage;','class CCharString;\nstruct CLongVector {                            // STLport vector<const CCharString*>, 12 bytes\n    const CCharString** Start;\n    const CCharString** Finish;\n    const CCharString** EndOfStorage;'),
 ('long* data = goods.Start;','const CCharString** data = goods.Start;'))
# 007BF460 / 004DC991 shot definitions (namespace NThingShot)
def ns(a,c,extra=''):
    t=g(a); m=re.search(r'(?ms)^(struct|class) %s \{.*?^\};\n'%c,t); assert m,(a,c); tx[a]=t[:m.start()]+'namespace NThingShot {\n'+m[0]+'}\nusing NThingShot::%s;\n'%c+t[m.end():]
cv('007bf460','CTCShotDefinitionBase',[0],[D,D])
for a in ('004d545a','004d5500','004d5575'): cv(a,'CTCShotDefinitionBase',[0],[D,X]); ns(a,'CTCShotDefinitionBase')
r('004db15e',('CTCShotDefinitionBase_Calls','CTCShotDefinitionBase',4)); cv('004db15e','CTCShotDefinitionBase',[0],[D,X]); cv('007bbc65','CTCShotDefinitionBase',[0],[D,X])
cv('004dc991','CTCShotDefinitionBase',[0],[D,X]); cv('004dc991','CTCShotDefinitionProjectile',[0],[D,D])
for a in ('004dca3a','004dca91','004dcae9','004dcab9'): cv(a,'CTCShotDefinitionProjectile',[0],[D,X]); ns(a,'CTCShotDefinitionProjectile')
g('004dea57'); tx['004dea57'],_=alloc(tx['004dea57'],'CTCShotDefinitionProjectile','NThingShot')
# persist, generator, emitter, scene
r('0047cf3f',('TransferBinaryIn(CMemoryDataInputStream* stream, T* value);','TransferBinaryIn(CMemoryDataInputStream& stream, T& value);')); cv('0047cf3f','CPersistTraits<C3DVector>::TransferBinaryIn',[0,1],[D])
r('004859ad',('    void TransferBinaryIn(CDataInputStream* stream, T& value);','    void TransferBinaryIn(CMemoryDataInputStream& stream, T& value);'),('class CDataInputStream;','class CMemoryDataInputStream;'),('CDataInputStream*  LoadStream;','CMemoryDataInputStream* LoadStream;'),('traits.TransferBinaryIn(LoadStream, value);','traits.TransferBinaryIn(*LoadStream, value);'))
cv('00a2e5b0','LoadBinary',[0],[D,D]); r('00a2f2d0',('    void LoadBinary(CMemoryDataInputStream* in); ','    void LoadBinary(CMemoryDataInputStream& in); '),('.LoadBinary((&in));','.LoadBinary(in);'))
r('00aed2f0',('IsVisible(float distance, const CEnginePrimitivePrepareInfo* info)','IsVisible(float distance, const CEnginePrimitivePrepareInfo& info)',2),('            Visible = info->Engine','            Visible = info.Engine'),('BuildBoundingSphere(distance, info, alpha)','BuildBoundingSphere(distance, &info, alpha)'))
r('00aeb2d0',('IsVisible(float distance, const CEnginePrimitivePrepareInfo* info);','IsVisible(float distance, const CEnginePrimitivePrepareInfo& info);'),('istance, &info)','istance, info)',2))
t=g('00b94d30'); i=t.index('class CEngineScene {'); u=conv(t[i:],'AddPrimitive',[0]); tx['00b94d30']=t[:i]+u; print('00b94d30',[l.strip() for l in tx['00b94d30'].split('\n') if 'AddPrimitive(' in l and not l.startswith('//')])
r('00b9ab30',('    void AddPrimitive(CEngineInternalPrimitiveNative* primitive, unsigned long flags);','    void AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags);'),('AddPrimitive(primitive, 1);','AddPrimitive(*(CEngineInternalPrimitiveBase*)primitive, 1);'),('class CEngineScene { public:','class CEngineInternalPrimitiveBase;\nclass CEngineScene { public:'))
g('00bacdd0'); tx['00bacdd0']='''// Leaf: ?AddPrimitive@CEnginePrimitiveManager@@QAEXAAVCEngineInternalPrimitiveBase@@K@Z
// CEnginePrimitiveManager::AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags) -- the primitive goes to the first scene of the list
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BACDD0, 12 bytes: the scene list at +0x04, its first element, a tail jump to CEngineScene::AddPrimitive 0x00B94D30.
// Naming: Ego_r + FableWin; five landed callers (0x00B324A0, 0x00B396E0, 0x00B91840, 0x00BA0FC0, 0x00BAE160) already use the name. The earlier row name came
// from another function.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED   // declares AddPrimitive
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE    // SceneList as the PDB has it (a reference)
#include "engine/CEnginePrimitiveManager.h"
class CEngineScene { public:
    void AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags);   // 0x00B94D30
};

void CEnginePrimitiveManager::AddPrimitive(CEngineInternalPrimitiveBase& primitive, unsigned long flags)
{
    SceneList[0]->AddPrimitive(primitive, flags);
}
'''
r('00baba70',(' void RegisterPrimitive(CEngineInternalPrimitiveNative*,bool); //00bacdd0\n',''),(' RegisterPrimitive(primitive,true);',' AddPrimitive(*(CEngineInternalPrimitiveBase*)primitive,1);'))
for a,t in tx.items():
    os.makedirs(os.path.dirname(root+'/'+F[a]),exist_ok=True); open(root+'/'+F[a],'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
if root=='.': open(K+'rows.txt','w').write('\n'.join(sorted(tx))+'\n')
print(len(tx),'rows')
