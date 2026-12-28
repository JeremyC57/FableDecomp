import os,re,sys,csv,struct,subprocess,collections
S=os.environ['S'] if os.environ.get('S') else '/tmp/claude-0/s/912842151751/scratchpad'
W=os.environ['W']; L=os.environ['L']; R='/home/user/FableDecomp'
PL=R+'/rebuild/candidates/manual/naming/link_first/agents/C/plans'
LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0,LT+'/naming_batch')
import census_pairs as CP
csv.field_size_limit(1<<30)
CACHE=os.environ['CENSUS_CACHE']
_c={}
def cat():
    if 'c' not in _c: _c['c']=CP.catalog(W)
    return _c['c']
def src(a): return 'rebuild/src/compiled/'+cat()[a]['Source']
def tst(a): return 'rebuild/tests/'+cat()[a]['TestSource']
def head(p):
    r=subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True); return r.stdout.decode('utf-8','replace')
def pairs(a):
    """(grade,self,[(sym,target)]) of the census cache entry of HEAD's text"""
    import hashlib
    b=subprocess.run(['git','-C',W,'show','HEAD:'+src(a)],capture_output=True).stdout
    p=CACHE+'/%s.%s.tsv'%(a,hashlib.sha1(b).hexdigest())
    if not os.path.exists(p): return None
    l=open(p).read().split('\n'); h=l[0].split('\t'); return h[1],h[-1],[tuple(x.split('\t')[:2]) for x in l[1:] if x]
def flags(a): return cat()[a].get('CompilerFlags','')
def cc(p,o,fl):
    r=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',W+'/'+p,o]+[f for f in fl.split() if f not in('/O2','/Oy','/W3','none','(none)')],capture_output=True,text=True,cwd=W); return r.returncode,r.stdout+r.stderr
_e={}
def exe():
    if not _e:
        sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V
        p=os.environ.get('FABLE_EXE') or str(getattr(V,'EXE',''))
        d=open(p,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
        _e['d']=d; _e['s']=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
    return _e
def rd(va,n):
    e=exe(); r=va-0x400000
    for vs,v,rs,ro in e['s']:
        if v<=r<v+max(vs,rs): return e['d'][ro+r-v:ro+r-v+n]
def dw(va):
    b=rd(va,4); return struct.unpack('<I',b)[0] if b and len(b)==4 else None
_t={}
def bind():
    if 't' not in _t:
        t=collections.defaultdict(set); u=collections.defaultdict(set)
        for l in open(W+'/rebuild/oracles/reloc_bindings.tsv').read().split('\n')[1:]:
            q=l.split('\t')
            if len(q)>2: t[q[0]].add(q[1].lower().replace('0x','').zfill(8)); u[q[1].lower().replace('0x','').zfill(8)].add(q[0])
        _t['t']=t; _t['u']=u
    return _t['t'],_t['u']
def selfs():
    if 's' not in _t:
        d={}
        for l in open(W+'/rebuild/oracles/self_symbols.tsv').read().split('\n'):
            q=l.split('\t')
            if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): d[q[0]]=q[1]
        _t['s']=d
    return _t['s']
_p={}
def pdb(sym):
    """the PDB name sets that list sym"""
    if not _p:
        for k,f in (('Ego_r.pdb','egor_pdb_names'),('FableWin.pdb','fablewin_pdb_names'),('Ego_d.pdb','egod_carved_names')):
            _p[k]=set(re.split(r'[\t\n]',open(W+'/ghidra_out/%s.tsv'%f,errors='replace').read()))
    return [k for k in _p if sym in _p[k]]
def undname(s):
    r=subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n'); return r[-1]
