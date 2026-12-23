import os,re,sys,struct,collections
S='/tmp/claude-0/s/912842151751/scratchpad';W=S+'/wt_research';ME=S+'/research/C2'
C=W+'/rebuild/src/compiled'
def src_index():
    d={}
    for r,_,fs in os.walk(C):
        for f in fs:
            m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
            if m: d.setdefault(m.group(1),r+'/'+f)
    return d
def inp():
    return [dict(zip('part addr landed used n rows outside held'.split(),l.rstrip('\n').split('\t'))) for l in open(ME+'/tmp/script.tsv')]
_exe=None
def exe():
    global _exe
    if _exe is None:_exe=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
    return _exe
def rd(va,n): return exe()[va-0x400000:va-0x400000+n]
def load_pdb():
    """{symbol: set of PDB name sets}; std names of Ego_d left out as the rule says"""
    d=collections.defaultdict(set)
    for f,t in(('egor_pdb_names.tsv','Ego_r'),('fablewin_pdb_names.tsv','FableWin')):
        for l in open(W+'/ghidra_out/'+f,encoding='utf-8',errors='replace'):
            q=l.rstrip('\n').split('\t')
            if len(q)>1:d[q[1]].add(t)
    for l in open(W+'/ghidra_out/egod_carved_names.tsv',encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        for x in q[:2]:
            if x.startswith('?') and '@std@@' not in x and '@stdext@@' not in x:d[x].add('Ego_d')
    return d
def selfs():
    d={}
    for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
        q=l.rstrip('\n').split('\t');d[q[0]]=q[1]
    return d
def bindings():
    d=collections.defaultdict(set)
    for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1:d[q[0]].add(q[1])
    return d
def catalog():
    ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read();e={}
    for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
        kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
        if 'Address' in kv:e[kv['Address'].lower()]=kv
    return e
def claims():
    sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
    import claims_of
    n=claims_of.newest([W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'])
    return {k:q for k,q in n.items() if q[4].strip()=='claimed'}
_sz=None
def rowbytes(a):
    global _sz
    if _sz is None:
        _sz={}
        for l in open(W+'/rebuild/oracles/auto-re-candidates.tsv',encoding='utf-8',errors='replace'):
            q=l.rstrip('\n').split('\t')
            if len(q)>3:_sz[q[0].lower()]=q
    return _sz.get(a)
def refs(a,t):
    """retail references of row a to address t read from Fable.exe: [(offset,'call'|'jmp'|'abs')]"""
    q=rowbytes(a)
    if not q:return None
    try:n=len(bytes.fromhex(q[3]))
    except ValueError:return None
    va=int(a,16);tg=int(t,16);b=rd(va,n);o=[]
    for i in range(n-3):
        v=struct.unpack_from('<I',b,i)[0]
        if v==tg:o.append((i,'abs'))
        if i and b[i-1] in(0xe8,0xe9) and (va+i+4+v)&0xffffffff==tg:o.append((i-1,'call' if b[i-1]==0xe8 else 'jmp'))
        elif i>1 and b[i-2]==0x0f and 0x80<=b[i-1]<=0x8f and (va+i+4+v)&0xffffffff==tg:o.append((i-2,'jcc'))
    return o

def own(a,_c={}):
    """the row's own symbol: self_symbols.tsv, else its source's // Leaf: line"""
    if not _c:_c.update(s=selfs(),i=src_index())
    if a in _c['s']:return _c['s'][a]
    p=_c['i'].get(a)
    m=re.search(r'^// Leaf: *(\S+)',open(p,encoding='utf-8',errors='replace').read(),re.M) if p else None
    return m.group(1) if m else None
