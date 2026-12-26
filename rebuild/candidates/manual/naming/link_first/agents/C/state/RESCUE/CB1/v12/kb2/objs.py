# compiles each row of diff.rows from base and new at one path (cur -> base | new) and compares the objects (objcmp.py); result objs.tsv
import os,re,sys,glob,subprocess
S=os.environ['S'];L=os.environ['L'];X=L+'/v12/kb2'; T=S+'/wt_cb4'; os.environ.update(FABLE_ROOT=T,FABLE_REPO=T)
cat=open(T+'/rebuild/build_candidates.ps1',encoding='latin-1').read(); FL={}
for m in re.finditer(r"@\{([^{}]*?Address = '([0-9a-f]{8})'.*?)\n\s*\}",cat,re.S):
    q=re.search(r"CompilerFlags = '([^']*)'",m[1]); FL[m[2]]=q[1].split() if q else []
for k in('C_EVENT_LISTS_1','C_ATMOS_1','C_BANK_CLASS_1'):
    for l in open(L+'/k/%s.spec.tsv'%k):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[1]=='=flags': FL[q[0]]=q[3].split()
rows=[a for a in open(X+'/diff.rows').read().split()]; only=sys.argv[1:]; out={}
f=X+'/objs.tsv'
if only: rows=only
os.makedirs(X+'/obj',exist_ok=True)
def link(v):
    c=X+'/cur'
    if os.path.islink(c): os.remove(c)
    os.symlink(X+'/'+v,c)
R=[]
for a in rows:
    src=glob.glob(X+'/new/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0][len(X+'/new/'):]; e=''
    for v in('base','new'):
        link(v); o=f'{X}/obj/{a}.{v}.obj'
        if os.path.exists(o): os.remove(o)
        r=subprocess.run(['nice','-n','19','timeout','170','python3','-I',T+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f'{X}/cur/{src}',o,f'-I{X}/cur/rebuild/include']+[x for x in FL.get(a,[]) if x not in('/O2','/Oy','/W3')],cwd=T,capture_output=True,text=True)
        if not os.path.exists(o): e+=v+' '+' | '.join(x for x in (r.stdout+r.stderr).split('\n') if 'error' in x)[:300]
    if e: s='FAIL '+e
    else: s=subprocess.run(['python3',S+'/research/objcmp.py',f'{X}/obj/{a}.base.obj',f'{X}/obj/{a}.new.obj'],capture_output=True,text=True).stdout.strip().split('\n'); s=(s[-1] if s[-1:] else '?')+('' if len(s)<2 else ' :: '+s[0][:200])
    m=re.match(r'same (\d+) of (\d+)',s); ok=m and m[1]==m[2]
    R.append((a,'EQUAL' if ok else 'LOOK',s))
    if not ok: print(a,s[:300],flush=True)
    else: [os.remove(f'{X}/obj/{a}.{v}.obj') for v in('base','new')]
if not only: open(f,'w').write(''.join('\t'.join(r)+'\n' for r in R))
print('rows',len(R),'equal',sum(r[1]=='EQUAL' for r in R))
