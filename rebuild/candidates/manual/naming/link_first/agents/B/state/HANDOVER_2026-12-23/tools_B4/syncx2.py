"""syncx2.py [REF] : x2's rebuild/include, src, tests, manifest and oracles brought to REF (default: w2's origin/FullDecomp), except the files that open kits hold: rows of the kits in LIVE and headers of their hd/"""
import subprocess,sys,os,glob,hashlib
B='LANEROOT/p9_b4/'; ref=sys.argv[1] if len(sys.argv)>1 else 'refs/remotes/origin/FullDecomp'; LIVE=open(B+'LIVE').read().split()
G=lambda *a,**k: subprocess.run(['git','-C',B+'w2','--no-optional-locks',*a],capture_output=True,**k).stdout
mine=set(); hd=set()
for k in LIVE:
    mine|=set(open(B+k+'/rows.txt').read().split()); hd|={os.path.basename(f) for f in glob.glob(B+k+'/hd/**/*.h',recursive=True)}
T={}
for l in G('ls-tree','-r',ref,'--','rebuild/include','rebuild/src','rebuild/tests','rebuild/build_candidates.ps1','rebuild/manifest','rebuild/oracles').decode().splitlines():
    m,p=l.split('\t',1); T[p]=m.split()[2]
need=[]
for p,h in T.items():
    f=B+'x2/'+p
    try: d=open(f,'rb').read()
    except OSError: need.append(p); continue
    if hashlib.sha1(b'blob %d\0'%len(d)+d).hexdigest()!=h: need.append(p)
n=0; kept=[]
for p in need:
    a=os.path.basename(p).split('.')[0].replace('_test','')[-8:]
    if os.path.basename(p) in hd or a in mine: kept.append(p); continue
    d=G('cat-file','blob',T[p]); os.makedirs(os.path.dirname(B+'x2/'+p),exist_ok=True); open(B+'x2/'+p,'wb').write(d); n+=1
print('synced',n,'kept',len(kept)); [print(' kept',p) for p in kept if p.endswith('.h')]
