"""conf.py: every path and the common readers. ONE place to change when new data come."""
import os,re,json,glob,subprocess,collections as C,functools,difflib,sys
S='/tmp/claude-0/s/912842151751/scratchpad/';W=S+'wt_coord/';CP=S+'tmp1/cp/';WS=S+'tmp1/ws/';ORD=S+'tmp1/ord/';OD=WS+'out/order/'
BASE_REV='f325da2f55'            # the tree the drafts were made on; the present text of $W may be newer: drafts are then merged three-way
# naming answers
N_GLOB=[WS+'out/[BS]*.jsonl']
# answers of the wrong-copy research: (glob of jsonl, folder of drafts, [folders of changed headers]). Later entries win over earlier ones for the same row.
W_SRC=[(CP+'out/P*.jsonl',CP+'out/drafts/'),(CP+'out/M*.jsonl',CP+'out/drafts/'),(CP+'out/Q*.jsonl',CP+'out/drafts/'),
       (CP+'b2/M*.jsonl',CP+'b2/drafts/'),(CP+'b2/Q*.jsonl',CP+'b2/drafts/'),(CP+'out/PAIR.jsonl',CP+'out/drafts/'),(CP+'out/H*.jsonl',CP+'out/drafts/'),
       (CP+'out/FIX*.jsonl',CP+'out/drafts/')]                                   # repairs of flagged drafts: always last
# folders whose sub-folders inc_*, host_*, owner_* hold changed headers (<x>/engine.. or <x>/tu/include/engine..) and host drafts (<x>/tu/src/compiled/..)
INC_ROOT=[CP+'out/drafts/',CP+'b2/drafts/',ORD+'nhdr/']          # nhdr/: header hunks that the naming patches need (nhdr.py)
# scripted cures (result.jsonl + ROW.cpp); the first folder that cures a row most wins
MECH=[CP+'mech/a/',CP+'mech/b/',CP+'mech/c/',CP+'b2/mech_a/']
W_ALL=CP+'ALL_WRONG.tsv';W_IN=CP+'in/';THIN=CP+'THIN_HOSTS.tsv'
FALLBACK_DRAFTS=[CP+'out/drafts/',CP+'b2/drafts/']
# compiler flags that belong to prepared patches (row, flags)
PFLAGS=[W+'rebuild/candidates/manual/naming/link_first/agents/C/plans/R2/R4/blocks/COMPILER_FLAGS.tsv']
PAIR={'00cdf160','00cddb10','004ab170','006e7bd0','006e7b80'}
ORDER16="cookbook section 16"
# groups of addresses that must stand in one kit whatever the data say, e.g. ['004db5bb 004e366b 00770810']; only addresses that are work count
TOGETHER=['00ab3b40 00ab4450 00ab4490 00ab4540 00ab4640 00a5e9c0 00a5e5c0','00a90fc0 00a91390 00a92740','004db5bb 004e366b 00770350 00770790 00770990 00770810',
          '0079fe90 007a0310','004fe630 00516180','004b1670 004b91f0 004b99e0','00b3fc40 00b3f5e0','00a4b1d0 00a495f0']
# what a builder must know beside the texts (DECISIONS.md): addresses -> line; stage.sh prints it with the kit that holds one of them
KITNOTE=[('00ab3b40 00ab4450 00ab4490 00ab4540 00ab4640 00a5e9c0','README line for A: rebuild/oracles/reloc_bindings.tsv ??0?$CArray@VCDataElement@CVertexStreamFormat@@@@QAE@ABV0@@Z: 00a5e0a0 -> 00a5e5c0 (00a5e0a0 is the vector copy constructor, 00a5e5c0 the 19-byte wrapper that calls it)'),
         ('00a4b1d0 00a495f0','README line for A: rebuild/oracles/reloc_bindings.tsv ??0CLipSyncFrameData@@QAE@ABV0@@Z -> 00a49c60 is wrong (00a49c60 = vector<CLipSyncPhoneme> copy constructor): remove the line when no row refers to the name; else settle 00a4a4f0 / 00a4a870 by the order in our own compiled unit'),
         ('00a90fc0 00a91390 00a92740','DESCRIPTIVE.tsv: 00a90fc0 ConvertAnimatedVertices, 00a91390 ConvertStaticVertices (in no PDB list); 00a92740 loses its extern "C" declaration'),
         ('0079fe90 007a0310 004fe630 004b1670','the new `strong function` lines of check.py are the row\'s own function under its right name: fine'),
         ('008adf90','draft 008adf90_M06.cpp (shared headers) stands')]
# answers decided by main over the jsonl lines (row -> fields that replace those of the last answer)
DECIDED={'00f3e120':dict(kind='cured',draft='owner_00f3e120.cpp',flags='/Gr /GS /d2inlT70',inc='inc_M04',hdr=['stlport/fable_containers.h','stlport/fable_vector_bool_grow_size.h'],cure='H04: owner draft + /GS on host and thin rows; replaces the REFUSED line of P06',left=''),
         '00770350':dict(kind='cured',draft='00770350.cpp',left='',cure='replacement draft of M07 stands (main), with the rename of 004db5bb'),'00770790':dict(kind='cured',draft='00770790.cpp',left='',cure='replacement draft of M07 stands (main), with the rename of 004db5bb')}
# headers whose text is that of a fixed kit; the hunks of the inc_* folders are dropped. Rows whose wrong copies that kit cures by its own text
KITHDR={'engine/CEngineMap.h':'C_WEATHER_1'}
KITCURE={r:'C_WEATHER_1' for r in '0041c090 00b3f5e0 00b3fc40 00b40260 00b40670 00b40bd0 00b412a0 00b41770 00b41a80 00b41c30 00b43720 00b43870 00b439c0 00b51f60 00b52090 00b52160 00b52dd0 00b54890 00b54e30'.split()}
# output of owncheck.py: a row with a BAD line is open until a later answer (batch FIX*) replaces it; NOHOME lines are shown with the kit
OWNLOG=[CP+'mech/oc[0-9].log',CP+'mech/oc[0-9][0-9].log']
DN='rebuild/oracles/descriptive_names.tsv'
HEX8=re.compile(r'(?<![0-9A-Za-z_])(?:0x)?([0-9a-fA-F]{8})(?![0-9A-Za-z])')
enc=dict(encoding='utf-8',errors='surrogateescape',newline='')
def rd(p):
    with open(p,**enc) as f:return f.read()
def wr(p,t):
    os.makedirs(os.path.dirname(p),exist_ok=True)
    with open(p,'w',**enc) as f:f.write(t)
def jl(p):
    o=[]
    for n,l in enumerate(open(p,errors='replace'),1):
        if l.strip():
            try:o.append(json.loads(l))
            except Exception as e:print('  unreadable line %s:%d %s'%(p,n,e))      # a file that is being written
    return o
def tsv(p,rows):
    with open(p,'w',errors='surrogateescape') as f:
        for r in rows:f.write('\t'.join(str(x).replace('\t',' ').replace('\r','').replace('\n','\\n') for x in r)+'\n')
@functools.lru_cache(None)
def moved():
    """files of $W that differ from BASE_REV (empty while the tree stands on it)"""
    r=subprocess.run(['git','--no-optional-locks','-C',W,'diff','--name-only',BASE_REV,'--','rebuild'],capture_output=True,text=True)
    if r.returncode:raise SystemExit('BASE_REV not in $W: '+r.stderr)
    return set(r.stdout.split('\n'))-{''}
@functools.lru_cache(None)
def wt(f):
    """text of the file in $W today, None when there is none"""
    return rd(W+f) if os.path.exists(W+f) else None
@functools.lru_cache(None)
def bt(f):
    """text of the file at BASE_REV"""
    if f not in moved():return wt(f)
    r=subprocess.run(['git','--no-optional-locks','-C',W,'show',BASE_REV+':'+f],capture_output=True)
    return r.stdout.decode('utf-8','surrogateescape') if r.returncode==0 else None
@functools.lru_cache(None)
def index():
    """address -> source file, address -> test file"""
    s={};t={}
    for d,o,e in(('rebuild/src/compiled/',s,'.cpp'),('rebuild/tests/',t,'_test.cpp')):
        for p in glob.iglob(W+d+'*/*/*'+e):
            m=re.search(r'_([0-9a-f]{8})'+re.escape(e)+'$',p)
            if m:o[m[1]]=p[len(W):]
    return s,t
@functools.lru_cache(None)
def flagsnow():
    ps=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read();o={}
    for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
        kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
        if 'Address' in kv:o[kv['Address'].lower()]=kv
    return o
@functools.lru_cache(None)
def thin():
    o={}
    for l in open(THIN):
        q=l.split()
        if len(q)>1:o.setdefault(q[1],[]).append(q[0])
    return o
@functools.lru_cache(None)
def hosts():
    o=C.defaultdict(list)
    for t,hs in thin().items():
        for h in hs:o[h].append(t)
    return o
def merge3(ours,base,theirs):
    """-> (text, number of conflicts). Conflicts of pure #define / pragma / comment lines are solved line by line (what either side takes away goes, what either side adds stays)"""
    if ours==base:return theirs,0
    if theirs==base or ours==theirs:return ours,0
    import tempfile
    with tempfile.TemporaryDirectory(dir=ORD) as d:
        for n,t in(('o',ours),('b',base),('t',theirs)):wr(d+'/'+n,t)
        r=subprocess.run(['git','merge-file','-p','--diff3','-L','W draft','-L','base','-L','other',d+'/o',d+'/b',d+'/t'],capture_output=True)
    if r.returncode==0:return r.stdout.decode('utf-8','surrogateescape'),0
    if r.returncode<0 or r.returncode>127:return ours,1
    t=r.stdout.decode('utf-8','surrogateescape');left=[0];pp=lambda l:not l.strip() or l.lstrip()[:1]=='#' or l.lstrip()[:2]=='//'
    def one(m):
        o,b,h=[x.splitlines(True) for x in(m[1],m[2],m[3])]
        if o==h:return ''.join(o)
        do=[l for l in b if l not in o];dh=[l for l in b if l not in h];ao=[l for l in o if l not in b];ah=[l for l in h if l not in b and l not in o]
        if all(map(pp,do+dh+ao+ah)):return ''.join([l for l in o if l not in dh]+ah) if not(set(ao)&set(dh)) else ''.join(o)
        left[0]+=1;return '<<<<<<< W draft\n%s=======\n%s>>>>>>> other\n'%(m[1],m[3])
    t=re.sub(r'<<<<<<< W draft\n(.*?)\|\|\|\|\|\|\| base\n(.*?)=======\n(.*?)>>>>>>> other\n?',one,t,flags=re.S)
    return t,left[0]
def naming():
    R={}
    for g in N_GLOB:
        for f in sorted(glob.glob(g)):
            for d in jl(f):
                d['b']=os.path.basename(f)[:-6]
                if d['a'] in R:print('  address twice',d['a'],R[d['a']]['b'],d['b'])
                R[d['a']]=d
    return R
row=lambda f:'/src/compiled/' in f
fa=lambda f:(re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f) or [None,None])[1]

def auto():
    """the layer of mkauto.py: file -> (md5 of the text it stands on, text or None), (file,address,state,md5 of the line) -> (done/open, proof)"""
    import hashlib
    A={};L={}
    if os.path.exists(ORD+'AUTO_LINES.tsv'):
        for l in open(ORD+'AUTO.tsv',errors='surrogateescape').read().split('\n')[1:]:
            q=l.split('\t')
            if len(q)>5:A[q[0]]=(q[5],rd(ORD+'auto/'+q[0]) if os.path.exists(ORD+'auto/'+q[0]) else None,q[1])
        for l in open(ORD+'AUTO_LINES.tsv',errors='surrogateescape').read().split('\n')[1:]:
            q=l.split('\t')
            if len(q)>5 and q[2] in('applied','fault'):L.setdefault(q[0],[]).append((q[1],q[5]))
            elif len(q)>5:L[q[0],q[1],q[3]]=(q[4],q[5])
    return A,L
def md(t):
    import hashlib
    return hashlib.md5(t.encode('utf8','surrogateescape')).hexdigest()
clean=lambda x:str(x).replace('\t',' ').replace('\r','').replace('\n','\\n')      # as tsv() writes it
def notrunning():
    """stage and trycheck must not read while run_all.sh writes"""
    try:p=int(open(ORD+'run.lock').read());os.kill(p,0)
    except Exception:return
    raise SystemExit('run_all.sh is writing ready/ now: try again in a minute')
