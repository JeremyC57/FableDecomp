"""fid.py KIT ROW.. : puts the mark '// Fidelity: scaffolding, not retail' into the comment of the unused helper functions (Reference*/Define*) of a finished kit, comment text only: stage, w_ stage, e/, patches, keep/edits.patch;
compiles ROW.. from the stage before and after at the same path and compares the objects; updates FILES.tsv. Prints every changed file."""
import sys,os,re,subprocess,hashlib,shutil,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; G=S+'/wt_cb2_h'; K=sys.argv[1]; rows=sys.argv[2:]; X=f'{S}/codex_review/kits/{K}'; R=f'{L}/r/{K}'
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],R+'/fid/cmp']; os.makedirs(R+'/fid/cmp',exist_ok=True); sys.path.insert(0,L+'/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
def comp(tag):
    o={}
    for a in rows:
        p=glob.glob(f'{X}/stage/rebuild/src/compiled/*/*/*{a}.cpp'); assert len(p)==1,(a,p); ob=f'{R}/fid/k/{a}.obj'
        if os.path.exists(ob): os.remove(ob)
        r=subprocess.run(['python3','-I',C.CC,p[0],ob]+C.fl(a)+[f'-IZ:{X}/stage/rebuild/include'],capture_output=True,text=True,cwd=G,env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G),timeout=100)
        assert os.path.exists(ob),(a,r.stdout[-500:],r.stderr[-300:]); shutil.copy(ob,f'{R}/fid/k/{tag}/{a}.obj')
M='// Fidelity: scaffolding, not retail; unused: '
pat=re.compile(r'(?m)^([ +]?)(\w[\w :*&<>,]*\b(?:Reference|Define)\w*\([^\n]*\})\s+// unused: ')
def ed(p):
    t=open(p,encoding='latin-1',newline='').read(); n,k=pat.subn(lambda m:m[1]+m[2]+'   '+M,t)
    if k: open(p+'.new','w',encoding='latin-1',newline='').write(n); os.replace(p+'.new',p); print(k,p.replace(S+'/',''))
    return k
comp('before')
fs=[p for p in glob.glob(f'{X}/stage/rebuild/src/compiled/*/*/*.cpp')]; ch=[p for p in fs if ed(p)]
for p in glob.glob(f'{L}/w_{K}/{K}/stage/rebuild/src/compiled/*/*/*.cpp')+glob.glob(R+'/e/*.cpp')+glob.glob(R+'/patches/*.patch')+[R+'/b.patch',R+'/patch.final',f'{L}/keep/{K}/edits.patch']+glob.glob(R+'/ov/src/compiled/*/*/*.cpp'):
    if os.path.exists(p): ed(p)
comp('after')
for a in rows:
    r=subprocess.run(['python3',S+'/research/objcmp.py',f'{R}/fid/k/before/{a}.obj',f'{R}/fid/k/after/{a}.obj'],capture_output=True,text=True)
    A,B=[open(f'{R}/fid/k/{t}/{a}.obj','rb').read() for t in('before','after')]; d=[i for i in range(min(len(A),len(B))) if A[i]!=B[i]]
    print('OBJ',a,'length',len(A),len(B),'differing byte positions',d[:8],'| objcmp:',(r.stdout+r.stderr).strip()[:300] or 'nothing')
q=[l.rstrip('\n').split('\t') for l in open(X+'/FILES.tsv')]; i=q[0].index('sha1')
for l in q[1:]:
    f=X+'/stage/'+l[0]
    if os.path.exists(f):
        h=hashlib.sha1(open(f,'rb').read()).hexdigest()
        if l[i]!=h:
            old=l[i]; l[i]=h; print('FILES.tsv',l[0],old[:10],'->',h[:10]); os.system(f'grep -rl {old} {X} --include=* | grep -v FILES.tsv')
open(X+'/FILES.tsv','w').write('\n'.join('\t'.join(l) for l in q)+'\n')
print('stage files changed',len(ch))
