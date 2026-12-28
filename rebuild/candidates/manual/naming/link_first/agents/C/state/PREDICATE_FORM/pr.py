import os,sys,re,subprocess,glob,concurrent.futures as cf
S=os.environ['S'];W=os.environ['W'];L=os.environ['L']; os.chdir(W)
D=S+'/lanes/CB2/kt/codex_review/kits/C_PREDICATE_1/stage/rebuild/src/compiled/00/ef/'
SRC={a:open(glob.glob(D+'*%s.cpp'%a)[0]).read() for a in ('00ef6f40','00ef6fe0','00ef7060')}
def run(j):
    n,a,t,fl=j; d=S+'/tmp1/pr/%s_%s'%(n,a); os.makedirs(d,exist_ok=True); open(d+'/x.cpp','w').write(t); o=d+'/%s.obj'%a
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',d+'/x.cpp',o]+fl,capture_output=True,text=True)
    if not os.path.exists(o): return n,a,'ERR '+(r.stdout+r.stderr)[-160:].replace('\n',' ')
    own=re.search(r'^// Leaf: (\S+)',SRC[a],re.M).group(1)
    c=subprocess.run(['python3','-c',"import cmpx;print(cmpx.cmpr(%r,%r,%r))"%(a,o,own)],cwd=L+'/t',capture_output=True,text=True).stdout.strip()
    h=subprocess.run(['python3',L+'/t/homes.py',o],capture_output=True,text=True).stdout
    def sh(x):
        return x.replace('?$CPredicate_And@','&').replace('VCIsThingAlive@NScript@@','A')[:40]
    return n,a,c+' | '+' ; '.join('%s %s'%(sh(x),y) for x,y in re.findall(r'DIFFERS (\S+).*?(\d+)\)\)\]',h))
def rep(J):
    with cf.ThreadPoolExecutor(4) as ex:
        for n,a,r in ex.map(run,J): print('%-16s %s %s'%(n,a,r))
F0=['/O2','/Oy','/W3']
SW='#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR\n#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31\n'
IA='inline NScript::CIsThingAlive::~CIsThingAlive() { }\n'
INC='#include "engine/CPredicate_And.h"\n'
P1='void ZThing(const CScriptThing& t) { CScriptThing a(t); }\n'
PA='void ZAlive(NScript::CIsThingAlive& a) { a.NScript::CIsThingAlive::~CIsThingAlive(); }\n'
T2='NScript::CPredicate_And<NScript::CIsThingAlive, NScript::CIsThingAlive>'
T3='NScript::CPredicate_And<%s, NScript::CIsThingAlive>'%T2
def pd(n,T): return 'typedef %s ZT%s;\nvoid ZEnd%s(ZT%s& a) { a.~ZT%s(); }\n'%(T,n,n,n,n)
P2=pd('2',T2); P3=pd('3',T3)
def mk(a,sw=1,pre='',noend=0):
    t=SRC[a]
    if sw: t=t.replace('#include "engine/CCountedPointer.h"\n',SW+'#include "engine/CCountedPointer.h"\n').replace(INC,INC+IA+pre)
    else: t=t.replace(INC,INC+pre)
    if noend: t=re.sub(r'template void End\(.*\n','',t)
    return t
if __name__=='__main__':
    J=[('base',a,mk(a,0),F0) for a in SRC]
    for n,p in (('ia',''),('ia_T',P1),('ia_A',PA),('ia_TA',P1+PA),('ia_TA2',P1+PA+P2),('ia_TA23',P1+PA+P2+P3)):
        for ne in (0,1):
            for a in SRC:
                if ne and a=='00ef6f40': continue
                J.append((n+('_ne' if ne else ''),a,mk(a,1,p,ne),F0))
    rep(J)
