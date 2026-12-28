# rnd.py : clean text of the three rows with the compile rounds, and each part taken out alone
import os,sys,re,subprocess,concurrent.futures as cf
S=os.environ['S']; W=S+'/wt_cb2_h'; B1=S+'/lanes/CB1'; R=S+'/lanes/CB2/r/C_PREDICATE_1/'; O=S+'/tmp1/mv/o/rnd/'
A=('00ef6f40','00ef6fe0','00ef7060'); K=dict(zip(A,(3,4,5)))
HEAD={a:''.join(l for l in open(R+'e/%s.cpp'%a) if l.startswith('//')) for a in A}
def text(a,sw=('CSCRIPTTHING_INLINE_DTOR','CISTHINGALIVE_CTOR','CISTHINGALIVE_DTOR'),d1=True,d3=True,r2=True,r4=True,eA=True,e2=True,e3=True,own=True,n3=True,cs=None,first=True,anon=True,ctor=True):
    k=K[a]; P=lambda n:'CPredicate_And%d'%n
    real={'CISTHINGALIVE_CTOR':'EMPTY_SCRIPT_ALIVE_CTOR_PASS31','CISTHINGALIVE_DTOR':'BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30'}
    t='class CCPPointerInfo;\n#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n'
    t+=''.join('#define FABLE_RETAIL_%s\n'%real.get(x,x) for x in sw)
    t+='#include "engine/CScriptThing.h"\n#include "engine/CIsThingAlive.h"\n#include "engine/CPredicate_And.h"\n\nnamespace NScript {\n'
    if ctor: t+='template <class P1, class P2>\ninline CPredicate_And<P1, P2>::CPredicate_And(const P1& first, const P2& second) : Predicate1(first), Predicate2(second) { }\n\n'
    t+='typedef CPredicate_And<CIsThingAlive, CIsThingAlive> CPredicate_And2;\n'+''.join('typedef CPredicate_And<%s, CIsThingAlive> %s;\n'%(P(n-1),P(n)) for n in range(3,k+1))+'\n'
    ar=', '.join(['CIsThingAlive& alive','CPredicate_And2& two']+[P(n)+'& '+{3:'three',4:'four',5:'five'}[n] for n in range(3,k+1)])
    V={2:'two',3:'three',4:'four',5:'five'}; nm=[2]+([] if not r2 else [3]); 
    end=lambda n:'    %s.%s::~%s();\n'%(V[n],P(n),P(n)); cp=cs if cs is not None else {3:[3],4:[4],5:[3,4,5]}[k]
    # bodies of the rounds, first to last
    b1=('    alive.CIsThingAlive::~CIsThingAlive();\n' if eA else '')+(end(2) if e2 else '')+('    new CPredicate_And3(two, alive);\n' if n3 else '')
    b2=''.join(end(n) for n in range(3,k+1) if k>3 and (n==k and own or n<k and e3))+''.join('    MakeCopy(%s);\n'%V[n] for n in cp)
    RD=([('',False)] if r2 else [])+[(b1,d1)]+([('',False)] if r4 else [])+[(b2,d3 and k>3)]
    h='template <class T> T* MakeCopy(const T& other) { return new T(other); }\n\ntemplate <int Round> class CCompileRound {\npublic:\n    virtual void Next(%s);\n};\n\n'%ar
    for i in range(len(RD),0,-1):
        b,d=RD[i-1]; 
        if i<len(RD): b+='    new CCompileRound<%d>;\n'%(i+1)
        h+=('#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n' if d else '')+'template <> inline void CCompileRound<%d>::Next(%s)\n{\n%s}\n'%(i,ar,b)+('#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n' if d else '')+'\n'
    f='CPredicateBase* StartRounds(const CScriptThing& thing)\n{\n    new CCompileRound<1>;\n    return new CIsThingAlive(thing);\n}\n' if first else 'void* StartRounds() { return new CCompileRound<1>; }\n'
    t+=('namespace {\n'+h+'}\n\n' if anon else h)+f+'}\n'
    return HEAD[a]+t
def run(j):
    n,a,t,fl=j; d=O+'%s_%s'%(n,a); os.makedirs(d,exist_ok=True); open(d+'/x.cpp','w').write(t); o=d+'/%s.obj'%a
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',d+'/x.cpp',o]+fl,cwd=W,capture_output=True,text=True)
    if not os.path.exists(o): return n,a,'ERR '+(r.stdout+r.stderr)[-300:].replace('\n',' ')
    E=dict(os.environ,L=B1); own=re.search(r'^// Leaf: (\S+)',HEAD[a],re.M).group(1)
    c=subprocess.run(['python3','-c',"import cmpx;print(cmpx.cmpr(%r,%r,%r))"%(a,o,own)],cwd=B1+'/t',env=E,capture_output=True,text=True).stdout.strip()
    h=subprocess.run(['python3',B1+'/t/homes.py',o],env=E,capture_output=True,text=True).stdout
    sh=lambda x:x.replace('?$CPredicate_And@','&').replace('VCIsThingAlive@NScript@@','A')[:46]
    return n,a,c+' | '+(' ; '.join('%s %s'%(sh(x),y) for x,y in re.findall(r'DIFFERS (\S+).*?(\d+)\)\)\]',h)) or 'no copy differs')+' | lines %d'%len(h.splitlines())+(' WARN '+r.stdout[:120].replace('\n',' ') if 'warning' in r.stdout else '')
F0=['/O2','/Oy','/W3']
def rep(J,n=2):
    with cf.ThreadPoolExecutor(n) as ex:
        for x in ex.map(run,J): print('%-14s %s %s'%x,flush=True)
if __name__=='__main__':
    V={'full':{},'noctorsw':dict(sw=('CSCRIPTTHING_INLINE_DTOR','CISTHINGALIVE_DTOR')),'nothingsw':dict(sw=('CISTHINGALIVE_CTOR','CISTHINGALIVE_DTOR')),'nodtorsw':dict(sw=('CSCRIPTTHING_INLINE_DTOR','CISTHINGALIVE_CTOR')),'nodepth1':dict(d1=0),'nodepth3':dict(d3=0),'noround1':dict(r2=0),'noround3':dict(r4=0),'noEndA':dict(eA=0),'noEnd2':dict(e2=0),'noEnd3':dict(e3=0),'noEndOwn':dict(own=0),'noNew3':dict(n3=0),'copyOwn':dict(cs='own'),'noFirst':dict(first=0),'noAnon':dict(anon=0)}
    J=[]
    for n,o in V.items():
        for a in A:
            o2=dict(o); 
            if o2.get('cs')=='own': o2['cs']=[K[a]]
            J.append((n,a,text(a,**o2),F0))
    rep(J)
