# overlap.py : files staged by two of B's kits that have not landed, and staged files whose text on FullDecomp changed since the build
import csv,os,subprocess,hashlib,collections
K='/opt/fable_lane/codex_review/kits/'; R='/home/user/FableDecomp'; os.environ['GIT_OPTIONAL_LOCKS']='0'; by=collections.defaultdict(list)
t=subprocess.run(['git','-C',R,'ls-tree','-r','origin/FullDecomp','rebuild/src','rebuild/include','rebuild/tests'],capture_output=True,text=True).stdout
blob={l.split('\t')[1]:l.split()[2] for l in t.splitlines()}
gh=lambda b:hashlib.sha1(b'blob %d\0'%len(b)+b).hexdigest()
for k in sorted(os.listdir(K)):
    st=K+k+'/stage/'; fs=[os.path.relpath(os.path.join(d,f),st) for d,_,x in os.walk(st) for f in x]
    same=[f for f in fs if blob.get(f)==gh(open(st+f,'rb').read())]
    if not fs or len(same)*2>len(fs): continue
    for f in fs:
        if f not in same: by[f].append(k)
    old=0
    if os.path.exists(K+k+'/FILES.tsv'):
        for r in csv.DictReader(open(K+k+'/FILES.tsv'),delimiter='\t'):
            p=r['staged_path']
            if p in blob and r.get('head_sha1') and p not in same:
                h=subprocess.run(['git','-C',R,'show','origin/FullDecomp:'+p],capture_output=True).stdout
                if r['head_sha1'] not in (hashlib.sha1(h).hexdigest(),hashlib.sha1(h.replace(b'\r\n',b'\n')).hexdigest()): old+=1; print('  CHANGED SINCE BUILD',k,p)
    print(k,'open, files',len(fs),'stale',old)
for f,ks in by.items():
    if len(ks)>1: print('  TWO KITS',f,ks)
