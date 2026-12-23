"""mkho.py KDIR NAME BASE : LANEROOT/sr/handover/NAME/ : edits.patch (rows, headers, tests against BASE, made and checked with a temporary index) and the kit's lists"""
import sys,os,re,subprocess,shutil,glob,tempfile
K,N,BASE=sys.argv[1:4]; B='LANEROOT/p9_b7/'; W=B+'wt2'; D='LANEROOT/sr/handover/'+N+'/'; k=B+K+'/'; os.makedirs(D,exist_ok=True)
def g(*a,ix=None,inp=None,ok=True):
    e=dict(os.environ); 
    if ix: e['GIT_INDEX_FILE']=ix
    r=subprocess.run(['git','-C',W]+list(a),capture_output=True,env=e,input=inp)
    if ok and r.returncode: sys.exit('git %s: %s'%(a[:3],r.stderr.decode()[-600:]))
    return r
F={}
for p in g('ls-tree','-r','--name-only',BASE,'rebuild/src/compiled','rebuild/tests').stdout.decode().split('\n'):
    m=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',p)
    if m: F.setdefault(m[1]+(m[2] or ''),[]).append(p)
ix=tempfile.mktemp(dir=B+'ho'); g('read-tree',BASE,ix=ix); A=open(k+'A.txt').read().split(); un=[]; ch=[]; warn=[]; II=[]
for p in sorted(glob.glob(k+'p/*.cpp')):
    n=os.path.basename(p)[:-4]; a=n[:8]
    if a not in A: continue
    q=F.get(n,[]); assert len(q)==1,(n,q); t=open(p,'rb').read()
    b=g('hash-object','-w','--path='+q[0],'--stdin',inp=t).stdout.decode().strip(); h=g('rev-parse',BASE+':'+q[0]).stdout.decode().strip()
    (un if b==h else ch).append(n)
    o=k+'hd/orig_%s.cpp'%a
    if '_test' not in n and os.path.exists(o):
        ob=g('hash-object','--path='+q[0],'--stdin',inp=open(o,'rb').read()).stdout.decode().strip()
        if ob!=h and b!=h: warn.append(n)
    II.append('100644 %s\t%s'%(b,q[0]))
g('update-index','--index-info',ix=ix,inp=('\n'.join(II)+'\n').encode())
miss=[a for a in A if not os.path.exists(k+'p/%s.cpp'%a)]
hp=k+'headers.patch'; hs=[]; bad=''
if os.path.exists(hp) and os.path.getsize(hp):
    hs=re.findall(r'^\+\+\+ b/(\S+)',open(hp,encoding='utf-8',errors='surrogateescape').read(),re.M)
    r=g('apply','--cached','--whitespace=nowarn',hp,ix=ix,ok=False)
    if r.returncode:
        r=g('apply','--cached','--3way','--whitespace=nowarn',hp,ix=ix,ok=False); bad='headers.patch needed 3way: '+r.stderr.decode()[-300:] if r.returncode==0 else 'HEADERS DO NOT APPLY: '+r.stderr.decode()[-500:]
P=g('diff','--cached','--binary','--no-color','--full-index',BASE,ix=ix).stdout; 
if len(P)>395*1024: P=g('diff','--cached','--binary','--no-color','-U1','--minimal',BASE,ix=ix).stdout
open(D+os.environ.get('PN','edits.patch'),'wb').write(P); os.remove(ix)
ix=tempfile.mktemp(dir=B+'ho'); g('read-tree',BASE,ix=ix); c=g('apply','--cached','--check',D+os.environ.get('PN','edits.patch'),ix=ix,ok=False); os.remove(ix)
open(D+'rows.txt','w').write('\n'.join(sorted(A))+'\n')
for f in 'KIT.tsv HAND.tsv README.md HOME_CHANGE.tsv PK_DEBT.tsv NOHOME_BOOK.tsv OPTION_S.tsv DIFFCOPY_REF.tsv DIFFCOPY_OK.txt DESCRIPTIVE.tsv CATALOG_EDITS.tsv EXPECTED_MOVES.tsv VT_GONE.tsv flags.tsv table.py lines.tsv newhdr.txt'.split():
    if os.path.exists(k+f) and os.path.getsize(k+f): shutil.copy(k+f,D+f)
if os.path.exists(k+'EMU_VALID.txt'): os.makedirs(D+'logs',exist_ok=True); shutil.copy(k+'EMU_VALID.txt',D+'logs/EMU_VALID.txt')
print('%s %s: rows %d (changed %d, unchanged %d%s), tests %d, headers %d, patch %d KB, apply --check %s'%(K,N,len(A),len([x for x in ch if '_test' not in x]),len([x for x in un if '_test' not in x]),', no text: '+' '.join(miss) if miss else '',len([x for x in ch+un if '_test' in x]),len(hs),len(P)//1024,'OK' if c.returncode==0 else 'FAIL '+c.stderr.decode()[-200:]))
if bad: print('   ',bad)
if warn: print('    BASE TEXT CHANGED since my text was made:',' '.join(warn))
big=[f for f in glob.glob(D+'**',recursive=True) if os.path.isfile(f) and os.path.getsize(f)>400*1024]
if big: print('    OVER 400 KB:',big)
