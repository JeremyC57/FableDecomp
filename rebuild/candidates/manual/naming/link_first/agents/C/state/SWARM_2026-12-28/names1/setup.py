"""setup.py: called by setup.sh (read there)."""
import os,sys,re,csv,glob,pickle,shutil,subprocess,collections
S=os.environ['S']; W=os.environ['W'].rstrip('/')+'/'; H=os.path.dirname(os.path.abspath(__file__))+'/'; bad=[]
rd=lambda p:list(csv.DictReader(open(p,encoding='utf-8',errors='replace'),delimiter='\t',quoting=3))
for f in('ADDR.tsv','names.tsv','todo.tsv'):                                              # files that travel in parts
    q=sorted(glob.glob(H+f[:-4]+'_part*.tsv'))
    if q: open(H+f,'wb').write(b''.join(open(x,'rb').read() for x in q))
# 1. catalog, own names, binders
sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as C
ent=C.catalog(W[:-1]); P,miss,B={},[],{}; ms=set(ent); cache=os.environ.get('CENSUS') or S+'/census/cache'
if os.path.isdir(cache): P,miss=C.pairs(W[:-1],cache,None,ent); B=dict(C.binders(P)); ms=set(miss)
own={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] and re.fullmatch('[0-9a-f]{8}',q[0]): own[q[0]]=q[1]
for l in open(H+'self.tsv',encoding='latin1') if os.path.exists(H+'self.tsv') else []:
    q=l.rstrip('\n').split('\t'); own.setdefault(q[0],q[1])                                          # the rows of these kits, measured at the head the pack was made at
fill=no=0
for a in ent:
    if P.get(a+'#self'): continue
    s=own.get(a)
    if not s:
        try: m=re.search(r'(?m)^// Leaf: *(\S+)',open(W+'rebuild/src/compiled/'+ent[a]['Source'],encoding='latin1').read(9000))
        except OSError: m=None
        s=m[1] if m and re.match(r'\?.*Z$|[@_]\w',m[1]) else ''
    if s: P[a+'#self']=s; fill+=1
    else: no+=1
if ms:                                                                                   # rows the census does not have (new landings; all without a census): the landed table
    B=collections.defaultdict(set,{k:set(v) for k,v in B.items()})
    for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('(0x)?[0-9a-fA-F]{8}',q[1]): 
            y=q[1].lower().replace('0x',''); a=q[2].lower() if len(q)>2 else ''
            if a in ms: B[q[0],y].add(a); P.setdefault(a,[]); P[a]=list(P[a])+[(q[0],y)]
    B=dict(B)
pickle.dump((ent,P,miss,B),open(H+'pairs.pkl','wb')); print('rows',len(ent),'own names from the census',len(ent)-fill-no,'from tables and Leaf lines',fill,'without',no,'| pairs',len(B))
if not os.path.exists(H+'mkpack.py'):                                                    # the folder that makes the pack has its own lists and texts
    # 2. decided names, open work, grades
    D={r['address']:dict(right=r['name'],why='',conf='') for r in rd(H+'names.tsv')}; pickle.dump(D,open(H+'dec.pkl','wb'))
    T=rd(H+'todo.tsv'); g={r['row']:(int(r['grade']),r['note']) for r in rd(H+'GRADES.tsv')}
    pickle.dump([(r['address'],r['row'],r['now'],r['wanted']) for r in T],open(H+'todo.pkl','wb'))
    # 3. texts: the head's text plus the patch
    shutil.rmtree(H+'texts',ignore_errors=True); shutil.rmtree(H+'t/p',ignore_errors=True); os.makedirs(H+'texts'); os.makedirs(H+'t/p'); gone=[]
    for p in sorted(glob.glob(H+'patches/*.patch')):
        F=[f.decode() for f in re.findall(rb'(?m)^diff --git a/(\S+) b/',open(p,'rb').read())]
        for f in F:
            q=H+'t/p/'+f; os.makedirs(os.path.dirname(q),exist_ok=True)
            if os.path.exists(W+f): shutil.copyfile(W+f,q)
        for f in F:                                                                          # file by file: a row that has moved on does not stop the others
            r=subprocess.run(['git','apply','--whitespace=nowarn','--include='+f,p],cwd=H+'t/p',capture_output=True,text=True,env=dict(os.environ,GIT_CEILING_DIRECTORIES=H+'t',GIT_DIR=H+'t/none')); a=f[-12:-4]
            if r.returncode or not os.path.exists(H+'t/p/'+f): gone.append(a); g.pop(a,None); continue
            o=H+'texts/'+f; os.makedirs(os.path.dirname(o),exist_ok=True); shutil.move(H+'t/p/'+f,o)
    shutil.rmtree(H+'t/p',ignore_errors=True); pickle.dump(g,open(H+'gr_l1.pkl','wb'))
    for r in glob.glob(H+'kits/*.rows'):                                                      # rows whose text no longer fits the head are written again
        k=r[:-5]; R=set(open(r).read().split())&set(gone)
        if R:
            for e,s in(('write',lambda x:x|R),('grade2',lambda x:x-R)):
                x=set(open(k+'.'+e).read().split()); open(k+'.'+e,'w').write('\n'.join(sorted(s(x)))+'\n')
    print('texts',len(glob.glob(H+'texts/rebuild/src/compiled/*/*/*.cpp')),'| the head has moved on for',len(gone),' '.join(gone[:30]))
# 4. ADDR.tsv against the names of the head
os.makedirs(H+'t/trk',exist_ok=True); r=subprocess.run([sys.executable,'-B',W+'tools/decomp_pipeline/naming_status.py','--out',H+'t/trk','--dump-rec',H+'t/rec.json'],cwd=W,capture_output=True,text=True)
if r.returncode: bad.append('naming_status.py: '+r.stderr[-300:])
else:
    r=subprocess.run([sys.executable,'-B',H+'recheck.py'],cwd=H,capture_output=True,text=True); print(r.stdout.strip())
    if r.returncode: bad.append('recheck.py: '+r.stderr[-300:])
# 5. header switches for onename.py
r=subprocess.run([sys.executable,'-B',H+'hneed.py'],cwd=H,capture_output=True,text=True)
if r.returncode: bad.append('hneed.py: '+r.stderr[-300:])
else: print('header switches',r.stdout.strip()[-120:])
if not os.path.exists(os.environ['FABLE_EXE']): bad.append('no Fable.exe at '+os.environ['FABLE_EXE'])
if len(ent)-no<50000: bad.append('own names of only %d rows: set CENSUS'%(len(ent)-no))
print('SETUP '+('OK' if not bad else 'NOT COMPLETE: '+' | '.join(bad)))
