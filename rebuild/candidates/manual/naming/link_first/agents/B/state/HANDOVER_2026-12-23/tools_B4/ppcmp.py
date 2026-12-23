"""ppcmp.py KDIR HEADERDIR.. : every landed source and test that reaches one of the changed headers, preprocessed with HEAD's include tree and with the changed one; the text must be equal outside the kit's rows.
HEADERDIR holds the changed engine headers (flat). Work folder pp/ (FullDecomp's rebuild/include, src, tests by git archive)."""
import sys,os,re,subprocess,shutil,collections
from concurrent.futures import ThreadPoolExecutor
B='LANEROOT/p9_b4/'; K=sys.argv[1]; W=B+'pp/'; kit=set(open(B+K+'/rows.txt').read().split())
new={f:os.path.join(d,f) for d in sys.argv[2:] for f in os.listdir(d) if f.endswith('.h')}
shutil.rmtree(W,ignore_errors=True); os.makedirs(W+'a')
subprocess.run('git -C %sw2 --no-optional-locks archive refs/remotes/origin/FullDecomp rebuild/include rebuild/src rebuild/tests | tar x -C %sa'%(B,W),shell=True,check=True)
subprocess.run(['cp','-al',W+'a',W+'b'],check=True)
for h,p in new.items():
    t=W+'b/rebuild/include/engine/'+h; assert os.path.exists(t),h; os.unlink(t); shutil.copy(p,t)
inc=collections.defaultdict(set); src=[]
for d in ('include','src/compiled','tests'):
    for r,_,F in os.walk(W+'a/rebuild/'+d):
        for f in F:
            p=os.path.join(r,f)
            if not f.endswith(('.h','.cpp','.hpp','.inl')): continue
            t=open(p,encoding='latin-1').read()
            for m in re.findall(r'^\s*#\s*include\s*["<]([^">]+)',t,re.M): inc[os.path.basename(m)].add(p)
            if f.endswith('.cpp'): src.append(p)
seen=set(); q=list(new)
while q:
    for p in inc.get(q.pop(),()):
        if p not in seen: seen.add(p); q.append(os.path.basename(p))
U=sorted(p for p in src if p in seen)
if os.environ.get('ONLY'): O=set(open(os.environ['ONLY']).read().split()); U=[p for p in U if p[len(W)+2:] in O]
for t in 'ab':   # tests that include their row by address: the runner puts <addr>.cpp beside them
    os.makedirs(W+t+'/shim',exist_ok=True)
for p in src:
    m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if m and '/src/compiled/' in p:
        for t in 'ab': open(W+t+'/shim/%s.cpp'%m[1],'w').write('#include "%s"\n'%p.replace(W+'a/',W+t+'/')) if (not os.environ.get('ONLY') or any(m[1] in u for u in U)) else None
print(len(src),'sources and tests,',len(U),'can reach',' '.join(new),flush=True)
SI=[x for x in sys.argv if 0] or [os.environ['VCINC']]
C=['clang','-E','-P','-w','-x','c++','-fms-extensions','-fms-compatibility','-fmsc-version=1310','-nostdinc','-D_MSC_VER=1310','-D_USE_ANSI_CPP','--target=i686-pc-windows-msvc']
for h in new:   # control tree c: the changed headers with one more declaration each, outside every switch
    pass
subprocess.run(['cp','-al',W+'b',W+'c'],check=True)
for h in new:
    t=W+'c/rebuild/include/engine/'+h; x=open(t).read(); k=x.rstrip().rindex('#endif'); os.unlink(t); open(t,'w').write(x[:k]+'extern int ppcmp_control_%s;\n'%h.split('.')[0]+x[k:])
def pp(t,p):
    x=p.replace(W+'a/',W+t+'/'); g=subprocess.run(['nice']+C+['-I'+W+t+'/rebuild/include','-I'+W+t+'/rebuild/tests','-I'+W+t+'/shim','-isystem',SI[0],x],capture_output=True); return g.returncode,g.stdout.replace((W+t+'/').encode(),b''),g.stderr   # __FILE__ holds the work folder
def one(p):
    a,b=pp('a',p),pp('b',p); c=None
    if a[0]==b[0]==0:
        hit=[h for h in new if ('engine/'+h).encode() in subprocess.run(['nice']+C+['-H','-I'+W+'a/rebuild/include','-I'+W+'a/rebuild/tests','-I'+W+'a/shim','-isystem',SI[0],p],capture_output=True).stderr]
        if hit:
            t=pp('c',p); c=(hit,[h for h in hit if ('ppcmp_control_'+h.split('.')[0]).encode() not in t[1]])
    return p,a,b,c
eq=0; bad=[]; stop=[]; seen_h=collections.Counter(); miss=[]; far=0
with ThreadPoolExecutor(3) as ex:
    for p,a,b,c in ex.map(one,U):
        if a[0] or b[0]: stop.append((p,(a[2] or b[2]).split(b'\n')[0][-160:].decode(errors='replace'),a[0]==b[0] and a[1]==b[1])); continue
        if c is None: far+=1
        else:
            seen_h.update(c[0]); miss+=[(p,h) for h in c[1]]
        if a[1]==b[1]: eq+=1
        else: bad.append(p)
own=[p for p in bad if any(p.endswith(('_%s.cpp'%x,'_%s_test.cpp'%x)) for x in kit)]
print('DONE both runs ended with 0:',eq+len(bad),'equal',eq,'different',len(bad),'of them kit rows',len(own),'| not counted, a run stopped:',len(stop),'| includes none of the headers:',far)
print('control: files per header',dict(seen_h),'; the added declaration was missed in',len(miss)); [print('  MISS',*m) for m in miss[:5]]
for p in bad: print('  ','kit' if p in own else 'OUTSIDE',p[len(W)+2:])
for p,e,q in stop: print('   STOPPED',p[len(W)+2:],'cut texts equal' if q else 'cut texts differ',e)
if not os.environ.get('KEEP'): shutil.rmtree(W)
