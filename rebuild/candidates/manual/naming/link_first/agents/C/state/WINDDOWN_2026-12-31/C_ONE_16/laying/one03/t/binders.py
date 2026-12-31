# binders.py ADDR...: landed rows that bind each address at HEAD (census), with the names
# The cache pm/head_pairs.json says for which state it was made ('base': rebuild/src/compiled and build_candidates.ps1 of origin/FullDecomp-C); it is made anew when that is not the present
# head's (main, 2026-12-29: an old cache listed 00b6b0b0 and 00f38930 under a name they had given up). A row without a census entry: a line on stderr, exit 2, the cache stays as it was.
import json,os,sys,collections,subprocess,threading,tempfile,fcntl
L=os.environ['L']; S=os.environ['S']; F=os.environ.get('BINDERS_CACHE') or L+'/pm/head_pairs.json'; T=S+'/wt_coord'; REF='origin/FullDecomp-C'
def base(): return subprocess.run(['git','-C',T,'rev-parse',REF+':rebuild/src/compiled',REF+':rebuild/build_candidates.ps1'],capture_output=True,text=True,check=True).stdout.split()
def load(b):
    try: d=json.load(open(F))
    except (OSError,ValueError): return None
    return d['pairs'] if d.get('base')==b else None
def make(b):
    sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); sys.dont_write_bytecode=True; import census_pairs as CP
    with tempfile.TemporaryDirectory(dir=os.path.dirname(F)) as d:
        os.makedirs(d+'/rebuild'); open(d+'/rebuild/build_candidates.ps1','wb').write(subprocess.run(['git','-C',T,'cat-file','blob',b[1]],capture_output=True,check=True).stdout); ent=CP.catalog(d)
    R=[(a,kv['Source']) for a,kv in ent.items()]; out={}; miss=[]
    p=subprocess.Popen(['git','-C',T,'cat-file','--batch'],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
    threading.Thread(target=lambda:(p.stdin.write(''.join('%s:%s\n'%(b[0],s) for _,s in R).encode()),p.stdin.close())).start()
    for a,s in R:
        h=p.stdout.readline().decode().split(); r=None
        if h and h[-1]!='missing': r=CP.pairs_of_text(os.environ['CENSUS_CACHE'],a,p.stdout.read(int(h[2])+1)[:-1])
        if r is None: miss.append(a)
        else: out[a],out[a+'#self']=r
    if miss or len(R)<50000: sys.stderr.write('binders.py STOP: %d catalogue rows read, %d without a census entry at %s (%s); the cache is not made\n'%(len(R),len(miss),REF,' '.join(miss[:8]))); sys.exit(2)
    n='%s.new%d'%(F,os.getpid()); json.dump({'base':b,'pairs':out,'miss':miss},open(n,'w')); os.replace(n,F); sys.stderr.write('binders.py: cache made anew for %s (%d rows)\n'%(REF,len(R)))
b=base(); P=load(b)
if P is None:
    with open(F+'.lock','w') as k:
        fcntl.flock(k,fcntl.LOCK_EX); P=load(b)
        if P is None: make(b); P=load(b)
A=set(sys.argv[1:]); R=collections.defaultdict(list)
for k,v in P.items():
    if k.endswith('#self'): continue
    for n,t in v:
        if t in A: R[t].append((k,n))
for a in sys.argv[1:]:
    print(a,P.get(a+'#self')); [print('    ',k,n[:110]) for k,n in sorted(set(R[a]))]
