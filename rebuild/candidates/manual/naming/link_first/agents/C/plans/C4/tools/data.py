#!/usr/bin/env python3
"""data.py: shared readers of C4's scripts. Run with S set. Entries, claims, catalog, bindings, demangled names, retail call targets."""
import os,re,sys,glob,json,subprocess,collections as C,struct
S=os.environ.get('S','/tmp/claude-0/s/912842151751/scratchpad'); W=S+'/wt_research'; T=S+'/research/C4'; LC=W+'/rebuild/candidates/manual/naming/link_first/agents/C/lists'
sys.path.insert(0,S); sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
sys.dont_write_bytecode=True
import claims_of
import census_pairs as CP
def entries():
    L=[l.rstrip('\n').split('\t') for l in open(LC+'/SPELLINGS.tsv')][1:]
    R=[r+['']*(8-len(r)) for r in L if r[0]=='engine' and int(r[1],16)>=0xa80000]
    return [dict(home=r[1],P=r[2],X=r[3],n=int(r[4]),callers=r[5].split(),outside=r[6],held=r[7]) for r in R]
def claims():
    """newest line of an address wins; tmp/claims_origin.tsv = git show origin/FullDecomp:.../COORDINATION_CLAIMS.tsv, made just before the hand-back"""
    p=T+'/tmp/claims_origin.tsv'; p=p if os.path.exists(p) else W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'
    return {k:(v[1],v[4],v[5]) for k,v in claims_of.newest([p]).items()}
def held(cl,a): c=cl.get(a); return c[0] if c and c[1].strip()=='claimed' else ''
def bplan():
    d={}
    for f in glob.glob(W+'/rebuild/candidates/manual/naming/link_first/agents/B/plans/lines/*.tsv'):
        for l in open(f,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if re.fullmatch('[0-9a-f]{8}',q[0]): d.setdefault(q[0],set()).add(os.path.basename(f)[:-4])
    return d
def src(ent,a): return W+'/rebuild/src/compiled/'+ent[a]['Source']
def tsv(p): 
    L=open(p,errors='replace').read().splitlines(); h=L[0].split('\t'); return [dict(zip(h,(l.split('\t')+['']*len(h))[:len(h)])) for l in L[1:]]
def demangle(names):
    names=list(names); r=subprocess.run(['llvm-undname'],input='\n'.join(names)+'\n',capture_output=True,text=True).stdout
    out={}; 
    for b in r.split('\n\n'):
        q=b.strip('\n').split('\n')
        if len(q)>=2 and q[0].startswith('?'): out[q[0]]=q[1]
    return out
class Exe:
    def __init__(s): s.b=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
    def u32(s,va): return struct.unpack_from('<I',s.b,va-0x400000)[0]
    def calls(s,a,n):
        """rel32 targets inside [a,a+n): {site: target}; byte scan, so a false hit needs a data byte E8 with a target in .text"""
        r={}
        for i in range(a-0x400000,a-0x400000+n-4):
            op=s.b[i]
            if op in(0xE8,0xE9): r[i+0x400000]=(i+0x400005+struct.unpack_from('<i',s.b,i+1)[0])&0xffffffff
        return r
