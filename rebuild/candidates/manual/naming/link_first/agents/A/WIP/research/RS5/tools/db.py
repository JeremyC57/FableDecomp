#!/usr/bin/env python3
"""Shared facts for RS5: names, proofs, claims, uses. Read only."""
import os,re,csv,sys,collections,glob,subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
W=S+'/wt_gen'; LP=S+'/lanes/LK2/lp4'; OUT=S+'/lanes/LK2/out4'; ME=S+'/research/RS5'
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import lkcommon as L
A0=re.compile(r'\?A0x[0-9a-f]{8}')
bl=lambda s:A0.sub('?A0x',s)
def tsv(p,skip=1):
    r=[l.rstrip('\r\n').split('\t') for l in open(p,encoding='utf-8',errors='replace')]
    return r[skip:]
selfn=L.read_self(LP+'/self.tsv')
rows={r[0]:r[1:] for r in tsv(LP+'/rows.tsv')}
rowsof=collections.defaultdict(list)
for a,n in selfn.items(): rowsof[bl(n)].append(a)
pdb=collections.defaultdict(set)
for l in tsv(W+'/ghidra_out/egor_pdb_names.tsv',0):
    if len(l)>1: pdb[bl(l[1])].add('Ego_r')
for l in tsv(W+'/ghidra_out/fablewin_pdb_names.tsv',0):
    if len(l)>1: pdb[bl(l[1])].add('FableWin')
for l in tsv(W+'/ghidra_out/egod_carved_names.tsv',2):
    if len(l)>2 and l[2]=='1' and '@std@@' not in l[0] and '@stdext@@' not in l[0]: pdb[bl(l[0])].add('Ego_d')
names={r[0]:r[1:] for r in tsv(W+'/rebuild/candidates/manual/naming/status/NAMES.tsv')}
desc={}
for r in tsv(W+'/rebuild/oracles/descriptive_names.tsv'):
    if len(r)>1: desc[(r[0],bl(r[1]))]=r[2] if len(r)>2 else ''
bind=collections.defaultdict(set)
for r in tsv(W+'/rebuild/oracles/reloc_bindings.tsv'): bind[r[1]].add(r[0])
claims={}
for r in tsv(W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',0):
    if len(r)<5: continue
    for a in re.split(r'[ ,]+',r[2]): claims[a.lower()]=(r[1],r[4],r[5] if len(r)>5 else '')
origB={r[0] for r in tsv(W+'/rebuild/candidates/manual/naming/link_first/ORIG_OPEN_FACTS.tsv')}
def owner(a):
    c=claims.get(a); o=[]
    if a in origB: o.append('B-list')
    if c and c[1]=='claimed': o.append(c[0]+'-claim')
    if '00c00000'<=a<='00c1ffff': o.append('NE4')
    return '+'.join(o)
src={}
for p in glob.glob(W+'/rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if m: src[m.group(1)]=p
_dem={}
def dem(ns):
    ns=[n for n in set(ns) if n not in _dem]
    q=[n for n in ns if n.startswith('?')]
    if q:
        o=subprocess.run(['llvm-undname'],input='\n'.join(q)+'\n',capture_output=True,text=True).stdout.split('\n')
        s=set(q); cur=None
        for l in o:
            if cur is None and l in s: cur=l; continue
            if cur is not None and l.strip(): _dem[cur]=l; cur=None
    for n in ns: _dem.setdefault(n,n)
    return _dem
def mark(a):
    """who has a row that must be edited"""
    return owner(a) or 'free'
BP=S+'/research/B_plans'
HOT={r[0]:r[1:] for r in tsv(BP+'/HOT.tsv')}
BLINE=collections.defaultdict(set); BNEW={}
for p in glob.glob(BP+'/lines/*.tsv'):
    for r in tsv(p):
        if len(r)<5: continue
        BLINE[r[0]].add(os.path.basename(p)[:-4])
        if r[1]=='self' and r[4]: BNEW[r[2]]=r[4]
BFIN={r[0]:r[1:] for r in tsv(BP+'/FINISHED.tsv')}
BPLAN={}
for k in '1234':
    for r in tsv(BP+'/PLAN%s.tsv'%k):
        if len(r)>2: BPLAN[r[0]]=(r[1],r[2],r[3] if len(r)>3 else '','PLAN'+k)
def who(a):
    """row a: who will edit it"""
    if a in BLINE: return 'B:'+'+'.join(sorted(BLINE[a]))
    if '00c00000'<=a<='00c1ffff': return 'NE4'
    c=claims.get(a)
    if c and c[1]=='claimed': return c[0]+'-claim'
    if a in origB: return 'B-list'
    return 'free'
