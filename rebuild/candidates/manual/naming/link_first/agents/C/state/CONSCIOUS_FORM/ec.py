import os,sys,re,subprocess,concurrent.futures as cf
S=os.environ['S'];W=os.environ['W'];L=os.environ['L']
sys.path.insert(0,L+'/t'); os.chdir(W)
SRC=open(S+'/tmp1/ec/A/x.cpp').read()
OWN='?Main@CLeader@CPersonalScript_EmptyScript@NScript@@EAEXXZ'
def run(j):
    n,t,fl=j; d=S+'/tmp1/ec/'+n; os.makedirs(d,exist_ok=True); open(d+'/x.cpp','w').write(t); o=d+'/00ef3f00.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',d+'/x.cpp',o]+fl,capture_output=True,text=True)
    if not os.path.exists(o): return n,'ERR '+(r.stdout+r.stderr)[-200:]
    c=subprocess.run(['python3','-c',"import cmpx;print(cmpx.cmpr('00ef3f00',%r,%r))"%(o,OWN)],cwd=L+'/t',capture_output=True,text=True).stdout.strip()
    h=subprocess.run(['python3',L+'/t/homes.py',o],capture_output=True,text=True).stdout
    return n,c+' | '+' ; '.join(re.findall(r'DIFFERS (\S{0,34})\S*.*?(\d+)\)\)\]',h) and ['%s %s'%x for x in re.findall(r'DIFFERS (\S{0,34})\S*.*?(\d+)\)\)\]',h)])
def rep(J):
    with cf.ThreadPoolExecutor(4) as ex:
        for n,r in ex.map(run,J): print('%-14s %s'%(n,r))
F0=['/O2','/Oy','/W3']
D1P='#pragma inline_depth(1)\n'
FD='FABLE_FORCEINLINE NScript::CIsThingConscious::~CIsThingConscious()'
def bud(t): return '#pragma optimize("g", on)\n'+t
def nod1(t): return t.replace(D1P,'#pragma inline_depth()\n')
def inl(t): return nod1(t).replace(FD,FD.replace('FABLE_FORCEINLINE','inline'))
def norets(t): return t.replace('#pragma inline_depth(0)\n','#pragma inline_depth()\n')
