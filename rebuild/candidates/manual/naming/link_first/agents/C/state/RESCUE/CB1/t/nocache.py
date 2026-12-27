# nocache.py LISTFILE...: rows of the lists whose source at origin/FullDecomp-C (tree W, clean text via git) has no census cache entry
import os,sys,hashlib,subprocess,re
W=os.environ['W']; C=set(os.listdir(os.environ['CENSUS_CACHE'])); R=os.environ.get('BASEREF','origin/FullDecomp-C')
P={m[1]:p for p in subprocess.run(['git','-C',W,'ls-tree','-r','--name-only',R,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') for m in [re.search(r'_([0-9a-f]{8})\.cpp$',p)] if m}
for f in sys.argv[1:]:
    A=sorted({l.split()[0].lower() for l in open(f) if re.match(r'[0-9a-fA-F]{8}\b',l)}); bad=[]
    for a in A:
        if a not in P: continue
        h=hashlib.sha1(subprocess.run(['git','-C',W,'show',R+':'+P[a]],capture_output=True).stdout).hexdigest()
        if '%s.%s.tsv'%(a,h) not in C: bad.append(a)
    print(os.path.basename(os.path.dirname(f))+'/'+os.path.basename(f),len(A),'rows, no cache:',len(bad),' '.join(bad))
