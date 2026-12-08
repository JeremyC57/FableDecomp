# autoret.py <batchdir> <addr>...: draft rows for headers whose polymorphic class sits in a (non-VM) retail branch.
import sys,os,re,subprocess,glob
A=os.environ['A']; W=os.environ['W']; INC=W+'/rebuild/include'
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
CL=['clang++','-m32','-target','i686-pc-windows-msvc','-fms-extensions','-fms-compatibility','-fms-compatibility-version=13.10','-w','-I',A+'/HEADERS','-I',INC]
def closure(h,seen=None):
    seen=seen or set()
    if h in seen: return ''
    seen.add(h); p=A+'/HEADERS/'+h if os.path.exists(A+'/HEADERS/'+h) else INC+'/'+h
    if not os.path.exists(p): return ''
    t=open(p,errors='replace').read(); out=t
    for i in re.findall(r'#include "([^"]+)"',t): out+=closure(i,seen)
    return out
def enclosing(t,pos):
    st=[]
    for l in t[:pos].splitlines():
        s=l.strip()
        if re.match(r'#\s*if',s): st.append(s)
        elif re.match(r'#\s*endif',s): st and st.pop()
    return [e for e in st if 'FABLE_ENGINE' not in e and not e.startswith('#ifndef')]
def pp(defs,h,extra_inc=()):
    src=''.join(f'#define {d}\n' for d in defs)+''.join(f'#include "{i}"\n' for i in extra_inc)+f'#include "{h}"\n'
    r=subprocess.run(CL+['-E','-P','-x','c++','-'],input=src,capture_output=True,text=True); return r.stdout,r.stderr
d=sys.argv[1]
for a in sys.argv[2:]:
    r=pool[a]; cls=r[2]; h=r[11]; ctor=r[6]
    t=open(INC+'/'+h).read()
    m=re.search(r'^(?:class|struct) '+re.escape(cls)+r'\s*:\s*public',t,re.M)
    if not m: print(a,cls,'NO POLY HEAD'); continue
    enc=enclosing(t,m.start()); M=None
    for e in enc:
        mm=re.match(r'#\s*if(?:def\s+|\s+defined\s*\(?\s*)(FABLE_RETAIL_\w+)',e)
        if mm: M=mm.group(1)
    clo=closure(h)
    if M:
        fs=subprocess.run(['grep','-rlw',f'#define {M}',W+'/rebuild/src'],capture_output=True,text=True).stdout.split()
    else:
        fs=subprocess.run(['grep','-rl',f'engine/{os.path.basename(h)}',W+'/rebuild/src'],capture_output=True,text=True).stdout.split()
    fs=[f for f in fs if f'engine/{os.path.basename(h)}' in open(f).read()]
    best=sorted(fs,key=lambda f:len(re.findall(r'^#define',open(f).read(),re.M)))
    D=[]
    if best:
        for x in re.findall(r'^#define (FABLE_RETAIL_\w+)',open(best[0]).read(),re.M):
            if x in clo and x not in D: D.append(x)
    for x in ['FABLE_RETAIL_CAISTATEGROUPBASE','FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS']+([M] if M else []):
        if x not in D: D.append(x)
    if 'CIntelligentPointer' in clo and 'FABLE_RETAIL_CINTELLIGENTPOINTER' not in D: D.insert(2,'FABLE_RETAIL_CINTELLIGENTPOINTER')
    extra_inc=[]
    out,err=pp(D,h)
    def count(o):
        body=o
        return len(re.findall(r'(?<![\w:~])'+re.escape(cls)+r'\s*\(\s*\)\s*;',body)), len(re.findall(r'\bAlloc\s*\(\s*\)\s*;',body))
    nc,na=count(out)
    use_gn=False
    if na==0 and 'GETNAME_ALLOC' in t:
        o2,_=pp(D+['FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC'],h); nc2,na2=count(o2)
        if na2==1: use_gn=True; na=1
    print(f'== {a} {cls} M={M} preamble={os.path.basename(best[0]) if best else "-"} ctor_decl={nc} alloc_decl={na} getname={use_gn}')
    print('   D=',','.join(D))
    open(f'{d}/auto_{a}.txt','w').write(f'{cls}\t{M}\t{",".join(D)}\t{nc}\t{na}\t{int(use_gn)}\n')
