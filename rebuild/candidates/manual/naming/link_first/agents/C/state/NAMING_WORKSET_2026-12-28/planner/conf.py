"""conf.py: every path and the common readers. ONE place to change when new data come."""
import os,re,json,glob,subprocess,collections as C,functools,difflib,sys
S='/tmp/claude-0/s/912842151751/scratchpad/';W=S+'wt_coord/';CP=S+'tmp1/cp/';WS=S+'tmp1/ws/';ORD=S+'tmp1/ord/';OD=WS+'out/order/'
BASE_REV='f325da2f55'            # the tree the drafts were made on; the present text of $W may be newer: drafts are then merged three-way
# naming answers
N_GLOB=[WS+'out/[BS]*.jsonl']
# answers of the wrong-copy research: (glob of jsonl, folder of drafts, [folders of changed headers]). Later entries win over earlier ones for the same row.
W_SRC=[(CP+'out/P*.jsonl',CP+'out/drafts/'),(CP+'out/M*.jsonl',CP+'out/drafts/'),(CP+'out/Q*.jsonl',CP+'out/drafts/'),
       (CP+'out/H*.jsonl',CP+'out/drafts/'),(CP+'b2/M*.jsonl',CP+'b2/drafts/'),(CP+'b2/Q*.jsonl',CP+'b2/drafts/'),
       (CP+'out/FIX*.jsonl',CP+'out/drafts/'),(CP+'out/PAIR.jsonl',CP+'out/drafts/'),(CP+'out/S[0-9]*.jsonl',CP+'out/drafts/'),(CP+'b2/R*.jsonl',CP+'b2/drafts/')]   # order of DECISIONS.md 30: repairs, two-version families, second look
FINISHED=[WS+'out/tmp_S3/v/',WS+'out/tmp_S3/v_cure/']                                # finished texts <row>.cpp that belong to naming answers (gen15.py tries them; the later folder first)
HDR_DROP={'stlport/fable_vector_ccharstring_speed.h'}      # DECISIONS.md 33: not landed; inc_Q07 fable_vector_ccharstring_grow_speed.h stands
# folders whose sub-folders inc_*, host_*, owner_* hold changed headers (<x>/engine.. or <x>/tu/include/engine..) and host drafts (<x>/tu/src/compiled/..)
INC_ROOT=[CP+'out/drafts/',CP+'b2/drafts/',ORD+'nhdr/',ORD+'auto_hdr/',ORD+'hand_hdr/']          # nhdr/: header hunks that the naming patches need (nhdr.py); hand_hdr/: three hunks of the patch library set anew by hand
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
          '0079fe90 007a0310','004fe630 00516180','004b1670 004b91f0 004b99e0','00b3fc40 00b3f5e0','00a4b1d0 00a495f0',
          '0056f03d 0056f497 0056f4a1 0056f4b0','007fd580 007fdb10 007fda80','006f9640 006f9720','006e22f0 006e2000','005c1121 005c2831','005bacec 005bbb7d 005bb85a 005bbc4e',
          '0065d507 0065d533 0065d5a0 0065da6b 00660ae2 00660cce 00660d49 00660787 00660894 0066090a 00660980 006609f6 00660a6c','0059339a 0058f9bc',
          '00c338c0 00c33920 00c1c280',
          '00c27ef0 00c28050 00c28080 00c286f0 00c28870 012134d1 00c27ea0 00c29af0 00c29b30']
# what a builder must know beside the texts (DECISIONS.md): addresses -> line; stage.sh prints it with the kit that holds one of them
KITNOTE=[('00ab3b40 00ab4450 00ab4490 00ab4540 00ab4640 00a5e9c0','README line for A: rebuild/oracles/reloc_bindings.tsv ??0?$CArray@VCDataElement@CVertexStreamFormat@@@@QAE@ABV0@@Z: 00a5e0a0 -> 00a5e5c0 (00a5e0a0 is the vector copy constructor, 00a5e5c0 the 19-byte wrapper that calls it)'),
         ('00a4b1d0 00a495f0','README line for A: rebuild/oracles/reloc_bindings.tsv ??0CLipSyncFrameData@@QAE@ABV0@@Z -> 00a49c60 is wrong (00a49c60 = vector<CLipSyncPhoneme> copy constructor): the line moves to 00a4a870; 00a4a4f0 is the copy constructor of CArray<CLipSyncPhoneme> (evidence: order in two of our own compiled units, bodies identical)'),
         ('00a90fc0 00a91390 00a92740','DESCRIPTIVE.tsv: 00a90fc0 ConvertAnimatedVertices, 00a91390 ConvertStaticVertices (in no PDB list); 00a92740 loses its extern "C" declaration'),
         ('0079fe90 007a0310 004fe630 004b1670','the new `strong function` lines of check.py are the row\'s own function under its right name: fine'),
         ('008adf90','draft 008adf90_M06.cpp (shared headers) stands'),
         ('0056f497 0056f4a1 0056f4b0 0056f03d','owner_0056f03d.cpp is the source of 0056f03d, the other three are thin rows of it: README line for A (0056f03d belongs to the kit although it is no wrong-copy row)'),
         ('00507c30','the draft holds a fourth FITTED assert without evidence: look first in FableWin.exe / Ego_r (same function) how many asserts with which text stand there. Found: use them with the evidence line. Not found: leave the row out of the kit (it stays "partly" with the source of today)'),
         ('006b7760','draft and rename land together (own constructor under its PDB name)'),
         ('007fd580 007fdb10 007fda80','the three land together; 007fd580 is a partly cure'),
         ('00749280 0077b860','use the drafts, not the hunks of patch B_CALLERNAMES_5'),
         ('0092e950','after C_GETSUBDEF_1 and C_IPTR_2'),
         ('005c1121 005c2831','005c1121 is std::fill<NInventory::CItem*, CItem>: Leaf + rebuild/oracles/reloc_bindings.tsv line, caller 005c2831'),
         ('005bacec 005bbb7d 005bb85a 005bbc4e','005bacec, 005bbb7d and 005bb85a are respelled with 005bbc4e'),
         ('00eed6b0','changes engine/CPersonalScript_alextestScript.h for every reader (inline_depth(0) round the end of the predicate block of one Main): prove 00eed670 00eedbf0 00eed570 00eedc20 00eee6d0 00eed5a0 00eed870 again in the same kit'),
         ('00ef4b40','flag /d2inlT36 goes (proved with empty flags)'),
         ('00d701c0 00707b10','main reads this rewrite closely before the kit is handed over'),
         ('00d45060','takes the naming edit 00cdbfb0 after 00cd344a and 00cd3d2e'),
         ('0059339a 0058f9bc','0059339a gets its full Leaf (_Select1st + allocator) with or before 0058f9bc'),
         ('0088a5e0 0088aa30 006b6b30','without FABLE_RETAIL_..._FLOAT_COPY_CALLED (no cure); 008894a0 stays as in the tree'),
         ('00cd27b4','real name ??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ BEFORE the rows with that copy; then its lines in link_order_first.tsv (table of A: README line)'),
         ('006e7ab0','??1CMovieImpPointer / ??1CResourcePImp are stand-ins: ??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ'),
         ('0098dfd0 009f9cd0 00a01b10 00af6550 00905330 00ab37f0 00a98760 00a987b0','helper = the FUNCTION template DestroyDirectly<X> in an unnamed namespace, with a marker line; class templates DirectUse / CImplicitDestructorEmission are not allowed'),
         ('0065d507 0065d533 0065d5a0 0065da6b','one kit with their 28 user sources (ready texts tmp1/ws/out/tmp_S3/v and v_cure) and 00660ae2 00660cce 00660d49'),
         ('00708600 0075f3e0 007092b0 007094d0','needs the header hunks of B_CALLERNAMES_5')]
KITNOTE+=[('00c28870 00c27ef0 00c28050 00c28080 00c286f0 012134d1','00c27ef0 00c28050 00c28080 00c286f0 are thin rows of 00c28870 now: catalog CompilerFlags /O2 /Oy /W3 /EHsc /Gr /MD AND Compiler rtm-vs2003 for the four (CATALOG.tsv holds only the flags); 012134d1 is the funclet of 00c28870 and is compiled again. The behaviour tests of the five carry their own model and do not link the source'),
          ('0067cdd0','includes 0067c520 in place of 0067c720'),
          ('00cbfb7d','mends a REAL behaviour fault (`current + c` was pointer arithmetic in the CSExtractParameterList copy): the behaviour test must ask for "a,b" -> two entries')]
KITNOTE+=[('00ef71e0 00ef7600 00ef7be0 00ef80a0 00ef8d30','the five Mains become inline: HOME_CHANGE.tsv lines, they join the one request to A for the MAY list (DECISIONS.md 25 42)'),
          ('00f00c90','loses /d2inlT51 (catalog CompilerFlags empty)'),
          ('00e1ed50 00ef5ff0','thin rows accepted; "new STRONG function" for the Reference* helpers comes from the two landed hosts: accepted as it stands (DECISIONS.md 42)')]
# line edits that are half of a change (the rest is free text): not laid in, they stay with their free text for a hand
HALF={('00c1ac40','rebuild/include/libpk/CSoundSystemOwner.h'),('00c1ac40','rebuild/src/compiled/00/c0/CSoundSystem_CSoundSystem_00c094a0.cpp')}
# DECISIONS.md 47: lines put into a draft (address -> old, new)
_oc='#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR\n'
DRAFT_EDIT={a:[(_oc,'// Inline-budget: declared only (measured): without the define the Alloc 0x%s of this unit has the constructor 0x007E72A0 expanded, Fable.exe calls it; own bytes are the same.\n'%h+_oc)]
            for a,h in(('00eb3f40','00EB3C60'),('00eb55d0','00EB5450'))}
# addresses whose unit gets a kit of its own as early as its headers allow (DECISIONS.md 39)
EARLY={'00cbfb7d'}
# rows whose finished text in decided/ holds every naming edit: address -> proof (apply.py takes the text as it is)
HAND={r:'text of ord/decided/%s.cpp: %s'%(r,'own bytes equal with the host flags and rtm-vs2003, all names as decided') for r in('00c28870','00c27ef0','00c28050','00c28080','00c286f0')}
# the same for kits by the beginning of their name
KITNOTE2=[('C_WHDR_','no header with text for every reader: engine/CPersonalScript_EmptyScript.h, engine/CPersonalScript_alextestScript.h, engine/NGraphicAppearance_CTCGraphicAppearance_HelperPoint.h stand in the kit of their readers'),
          ('C_WHDR_','the conditions of DECISIONS.md 35 are in the texts (hdr_edits.py): `// Inline-budget:` lines with the measurement of the draft; allocate of map<ulong,ulong> in fable_map.h is plain inline now (forcing was not needed: 7 users measured)'),
          ('C_WHDR_STL','fable_vector_bool_grow_size.h and fable_vector_bool_overflow_size.h stop with an #error / typedef guard when both are included')]
# answers decided by main over the jsonl lines (row -> fields that replace those of the last answer)
POOL='class PKCHandleBasedMemoryPool, one unit: DECISIONS.md 36 38, compiled with the host flags and rtm-vs2003: 00c28870 522, 00c27ef0 81, 00c28050 47, 00c28080 85, 00c286f0 231 bytes EQUAL, no wrong copy'
DECIDED={'00c28870':dict(kind='cured',draft=S+'tmp1/ord/decided/00c28870.cpp',left='',needs='',cure=POOL),'012134d1':dict(kind='cured-by-host',host='00c28870',draft='',left='',needs='',cure='funclet of 00c28870, unchanged'),
         **{r:dict(kind='cured',draft=S+'tmp1/ord/decided/%s.cpp'%r,left='',needs='00c28870',b='main',dir=S+'tmp1/ord/decided/',flags='/EHsc /Gr /MD',cure='thin row of 00c28870. '+POOL) for r in('00c27ef0','00c28050','00c28080','00c286f0')},
         '0067cdd0':dict(kind='cured',draft='0067cdd0.cpp',dir=CP+'out/drafts/',b='FIXmain',left='',needs='0067c520',cure='thin row of 0067c520 in place of 0067c720 (DECISIONS.md 37)'),
         '00eed6b0':dict(hdr=['engine/CPersonalScript_alextestScript.h']),**{r:dict(kind='cured',draft=S+'tmp1/ord/decided/%s.cpp'%r,left='',needs='0056f03d',cure='thin row of 0056f03d (main)') for r in('0056f497','0056f4a1','0056f4b0')},
         '0056f03d':dict(kind='cured',draft='owner_0056f03d.cpp',left='',dir=CP+'out/drafts/',b='main',cure='source of four rows: 0056f497 0056f4a1 0056f4b0 stand in it (main)'),
         '00f3e120':dict(kind='cured',draft='owner_00f3e120.cpp',flags='/Gr /GS /d2inlT70',inc='inc_M04',hdr=['stlport/fable_containers.h','stlport/fable_vector_bool_grow_size.h'],cure='H04: owner draft + /GS on host and thin rows; replaces the REFUSED line of P06',left=''),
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
