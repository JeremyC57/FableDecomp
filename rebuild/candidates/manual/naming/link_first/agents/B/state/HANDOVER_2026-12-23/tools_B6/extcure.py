"""extcure.py kNN OUT [ADDR..]: (env3) try `extern template` for every used differing copy of the kit's thin rows: all lines at once, then one by one; prints grade and the used copies left. One compile stream."""
import sys,os,re,subprocess,glob,shutil
P='LANEROOT/p9_b6/'; k,out=sys.argv[1:3]; only=set(sys.argv[3:]); sys.path.insert(0,P)
def names(o):
    if not os.path.exists(o): return set()
    b=open(o,'rb').read(); return set(x.decode() for x in re.findall(rb'\?[!-~]{3,}',b))
def used(f):
    r=[]; a=os.path.basename(os.path.dirname(f)); o=os.path.dirname(os.path.dirname(os.path.dirname(f)))+f'/{a[0]}/{a[1:]}.obj'; N=names(o)
    for l in open(f,errors='replace'):
        if re.match(r'  NEQ  NEQ ',l) and ('leaf=y' in l or 'reach=y' in l): q=l.split(); s=q[-1]; r.append((q[2],next((n for n in sorted(N) if n.startswith(s)),s)))
    return r
def decl(s):
    d=subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    d=re.sub(r'^(\[thunk\]: )?(public|protected|private): ','',d); d=re.sub(r'^(static|virtual) ','',d); d=d.replace('__thiscall ','').replace('__cdecl ','')
    while '>>' in d: d=d.replace('>>','> >')
    return d if '<' in d else None
def run(v,files):
    d=f'{out}/{v}'; shutil.rmtree(d,ignore_errors=True); os.makedirs(d+'/thin')
    for a,t in files.items(): open(f'{d}/thin/{a}.cpp','w',encoding='utf-8',newline='').write(t)
    if os.path.exists(P+k+'/CATEDITS.tsv'): shutil.copy(P+k+'/CATEDITS.tsv',d)
    subprocess.run(['bash','tools/nh3.sh',d,d+'/l','n'],capture_output=True)
    g={l.split()[1]:l.split()[3] for l in open(d+'/l/grades')}
    return {a:(g.get(a,'?'),used(f'{d}/l/w/n{a}/out') if os.path.exists(f'{d}/l/w/n{a}/out') else None,d) for a in files}
base={}; src={}
for f in sorted(glob.glob(P+k+'/l/w/n*/out')):
    a=os.path.basename(os.path.dirname(f))[1:]; u=used(f); s=f'{P}{k}/thin/{a}.cpp'
    if u and os.path.exists(s) and (not only or a in only): base[a]=u; src[a]=open(s,encoding='utf-8',newline='').read()
def put(a,ds):
    t=src[a]; i=[m.end() for m in re.finditer(r'^#include.*\n',t,re.M)]; i=i[-1] if i else 0
    return t[:i]+''.join('extern template %s;   // 0x%s\n'%(d,h.upper()) for h,d in ds)+t[i:]
D={a:[(h,decl(s)) for h,s in u] for a,u in base.items()}
for a in D: print(a,'no template:',[h for h,d in D[a] if not d])
D={a:[x for x in v if x[1]] for a,v in D.items()}
def show(v,r):
    for a,(g,u,d) in sorted(r.items()): print(v,a,g,'used left:',[h for h,_ in u] if u is not None else 'no object',flush=True)
A=run('all',{a:put(a,v) for a,v in D.items() if v}); show('all',A)
i=0
while True:
    files={a:put(a,[D[a][i]]) for a,(g,u,d) in A.items() if (g!='RELOCATION_MATCH' or u) and len(D[a])>i and len(D[a])>1}
    if not files: break
    r=run(f's{i}',files); 
    for a,(g,u,d) in sorted(r.items()): print('one',a,D[a][i][0],g,'used left:',len(u) if u is not None else 'no object','of',len(base[a]),flush=True)
    i+=1
