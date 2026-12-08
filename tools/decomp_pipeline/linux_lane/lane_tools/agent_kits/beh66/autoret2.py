# autoret2.py <batchdir> <addr>...: from auto_<addr>.txt, try the minimal define set first (BASE, MEMBERS, CINTELLIGENTPOINTER, branch macro),
# fall back to the landed preamble's set; add the opt-in (ctor / Alloc as missing) and write the row.
import sys,os,re,subprocess
A=os.environ['A']; W=os.environ['W']; INC=W+'/rebuild/include'
pool={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_BEH.tsv')}
d=sys.argv[1]
def pdbsets(cls,sym):
    p=subprocess.run(['python3',A+'/tools/pdb.py',cls,re.escape(sym)],capture_output=True,text=True).stdout
    for l in p.splitlines():
        if l.split(' ')[0]==sym:
            s=[x.split(':')[0] for x in l.split(' ')[1:]]
            return ' + '.join({'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d.pdb'}[x] for x in s)+('' if len(s)>1 else ', one PDB')
    return None
for a in sys.argv[2:]:
    cls,M,D,nc,na,gn=open(f'{d}/auto_{a}.txt').read().rstrip('\n').split('\t')
    M=None if M=='None' else M; D=D.split(','); nc=int(nc); na=int(na); gn=gn=='1'
    r=pool[a]; ctor=r[6]
    minimal=['FABLE_RETAIL_CAISTATEGROUPBASE','FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS','FABLE_RETAIL_CINTELLIGENTPOINTER']+([M] if M else [])+[x for x in os.environ.get('EXTRA_DEFS','').split(',') if x]
    cs=pdbsets(cls,f'??0{cls}@@QAE@XZ'); als=pdbsets(cls,f'?Alloc@{cls}@@SIPAVCAIStateGroupBase@@XZ')
    if not cs or not als: print(a,cls,'PDB MISSING',cs,als); continue
    mac=None
    if nc==0 or na==0:
        env=dict(os.environ,NOCTOR='1' if nc>0 else '0',ALLOCSRC=als)
        if M: env['BRANCH']=M
        if gn: env['VIA_GETNAME']='1'
        ex=[]
        if os.environ.get('ADD_UPDATE')=='1':
            p=subprocess.run(['python3',A+'/tools/pdb.py',cls,r'\?Update@'],capture_output=True,text=True).stdout.split('\n')[0].split(' ')
            sym=p[0]; s=[x.split(':')[0] for x in p[1:]]
            acc={'U':'public','M':'protected','A':'private'}[re.match(r'\?Update@\w+@@(\w)AEXXZ',sym).group(1)]
            ex=[f'{acc}: virtual void Update();|Also the vtable-slot-12 override {sym} ('+' + '.join({'egor':'Ego_r.pdb','fwin':'FableWin.pdb','egod':'Ego_d.pdb'}[x] for x in s)+('' if len(s)>1 else ', one PDB')+f'; {acc} virtual): CAIStateGroupBase::Update is pure, so without it the class is abstract.']
        o=subprocess.run(['python3',A+'/tools/optin.py',cls,a,ctor,cs,'alloc' if na==0 else 'noalloc']+ex,capture_output=True,text=True,env=env)
        if o.returncode: print(a,cls,'OPTIN FAIL',o.stderr[-300:]); continue
        mac=o.stdout.strip().splitlines()[-1].split()[-1]
    for cand in (minimal,D):
        defs=[]; [defs.append(x) for x in cand+(['FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC'] if gn else [])+([mac] if mac else []) if x not in defs]
        o=subprocess.run(['python3',A+'/tools/mkrow.py',d,a,','.join(defs)],capture_output=True,text=True)
        if o.returncode: print(a,'MKROW FAIL',o.stderr[-300:]); break
        c=subprocess.run(['clang++','-fsyntax-only','-isystem',os.environ['S']+'/wine/vc71rtm/include','-m32','-target','i686-pc-windows-msvc','-fms-extensions','-fms-compatibility','-fms-compatibility-version=13.10','-w','-I',A+'/HEADERS','-I',INC,f'{d}/src/{a}.cpp'],capture_output=True,text=True)
        if not c.stderr.strip(): print(a,cls,'OK', 'minimal' if cand is minimal else 'preamble', 'optin='+str(mac)); break
        else: last=c.stderr
    else:
        print(a,cls,'CLANG FAIL'); print('   '+'\n   '.join(last.splitlines()[:6]))
