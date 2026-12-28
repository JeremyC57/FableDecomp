"""check2.py BATCH : what try.py does not show, for every claimed draft of a batch: new strong functions (LNK2005), new inline controls without a
`// Inline-budget:` line, forbidden words, new wrong unused copies. Run by check.py after the drafts are proved."""
import sys,os,re,json,subprocess,tempfile
S=os.environ.get('S') or '/tmp/claude-0/s/912842151751/scratchpad'
if not os.environ.get('CP_ENV'):
    os.execvp('bash',['bash','-c','. /tmp/claude-0/s/912842151751/scratchpad/tmp1/cps/env.sh; export S CP_ENV=1; exec nice -n 15 python3 "$@"','x',os.path.abspath(__file__)]+sys.argv[1:])
CP=S+'/tmp1/cp/';W=os.environ['W'];A=sys.argv[1:]
_a=sys.argv;sys.argv=['x','/dev/null',CP+'mech'];sys.path.insert(0,CP)
import mech
import lib
CT=re.compile(r'FABLE_FORCEINLINE|__forceinline|__declspec\(noinline\)|auto_inline|inline_depth|inline_recursion');code=lambda x:'\n'.join(re.sub(r'//.*','',l) for l in x.split('\n'))
bad=[];n=0
def obj(a,p,inc,fl,o):
    e=dict(os.environ,C32X_CC_TIMEOUT='120',C32X_TOOLSET=mech.c[a].get('Compiler',''));e['FABLE_HDR_OVERLAY']=os.pathsep.join(x for x in (inc,W+'/rebuild/include') if x)
    return subprocess.run(['python3','-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,o]+[f for f in fl.split() if f not in mech.DROP],capture_output=True,text=True,env=e).returncode
O=[json.loads(l) for l in open(CP+'out/%s.jsonl'%A[0]) if l.strip()];O=[o for o in O if o.get('draft') and o.get('kind') in('cured','cured-by-names','partly')]
i=int(A[1]) if len(A)>1 else 0;z=int(A[2]) if len(A)>2 else len(O)
with tempfile.TemporaryDirectory(dir=CP) as d:
    for o in O[i:z]:
        a=o['row'];p=CP+'out/drafts/'+os.path.basename(o['draft']);q=W+'/'+lib.src(a);x=open(p,errors='replace').read();y=open(q,errors='replace').read();n+=1
        for w in ('__asm','__declspec(naked)','_emit'):
            if code(x).count(w)>code(y).count(w):bad.append('%s: new %s'%(a,w))
        if len(re.findall(r'\bvolatile\b',code(x)))>len(re.findall(r'\bvolatile\b',code(y))):bad.append(a+': new volatile')
        if len(CT.findall(code(x)))>len(CT.findall(code(y))) and x.count('Inline-budget:')<=y.count('Inline-budget:'):bad.append(a+': new inline control without a new `// Inline-budget:` line')
        if re.search(r'^#pragma',x,re.M):
            dep=0
            for l in x.split('\n'):
                if re.match(r'\s*#\s*if',l):dep+=1
                elif re.match(r'\s*#\s*endif',l):dep-=1
                elif dep==0 and re.match(r'\s*#pragma\s+(auto_inline|inline_)',l) and l not in y:bad.append(a+': '+l.strip()[:50]+' outside #ifdef _MSC_VER')
        inc=o.get('inc');inc=inc and (inc if inc.startswith('/') else CP+'out/drafts/'+os.path.basename(inc.rstrip('/')));fl=o.get('flags') if o.get('flags') is not None else mech.c[a].get('CompilerFlags','')
        if obj(a,q,None,mech.c[a].get('CompilerFlags',''),d+'/0.obj') or obj(a,p,inc,fl,d+'/1.obj'):bad.append(a+': does not compile');continue
        m=re.search(r'^// Leaf:\s*(\S+)',y,re.M);m2=re.search(r'^// Leaf:\s*(\S+)',x,re.M);e0=mech.ev((a,d+'/0.obj',m and m[1]));e1=mech.ev((a,d+'/1.obj',m2 and m2[1]))
        if e1[3]-e0[3]:bad.append('%s: new STRONG function %s'%(a,sorted(e1[3]-e0[3])[:3]))
        N={k for k in (e1[1]|e1[2]) if k not in e0[1]|e0[2]}
        if N:bad.append('%s: new wrong copy (used or unused) %s'%(a,sorted(N)[:3]))
print('check2 %s: %d drafts, %d problems'%(A[0],n,len(bad)));print('\n'.join(bad[:60]));sys.exit(bool(bad))
