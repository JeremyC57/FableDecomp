"""ctorform.py KIT.. : every default constructor in the kit's rows (Leaf ??0..@XZ) and every default constructor that a changed header of the kit declares: flags in Ego_r.pdb and FableWin.pdb (class record,
overload without arguments), form in the kit (declared / not declared), MAY list. Output TSV on stdout."""
import sys,re,struct,glob,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'
sys.path.insert(0,S+'wt_cb2_g/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
from tpi import numleaf,cstr
def load(p):
    d=open(p,'rb').read(); o,t=struct.unpack_from('<II',d,4); R={}
    while o<len(d)-4:
        n,k=struct.unpack_from('<HH',d,o); R[t]=(k,d[o+4:o+2+n]); o+=n+2; t+=1
    return R
def pad(b,o):
    while o<len(b) and b[o]>=0xf0: o+=b[o]&0xf
    return o
P={p:load(S+'research/tpi/%s.tpi'%p) for p in ('Ego_r','FableWin')}
IX={}
for p,R in P.items():
    d=IX[p]={}
    for t,(k,b) in R.items():
        if k not in (0x1504,0x1505): continue
        c,pr,fl=struct.unpack_from('<HHI',b,0)
        if pr&0x80: continue
        z,q=numleaf(b,16); n,q=cstr(b,q); d.setdefault(n,[]).append(fl)
def nargs(R,t):
    k,b=R[t]
    if k!=0x1009: return None
    al=struct.unpack_from('<I',b,16)[0]; return struct.unpack_from('<I',R[al][1],0)[0]
def ctor(p,cls):
    """attribute of the constructor without arguments; None = no class; '-' = no such constructor in the record"""
    R=P[p]; out=set(); s=cls.split('::')[-1]
    if cls not in IX[p]: return 'no class'
    for fl in IX[p][cls]:
        fb=R[fl][1]; o=0; hit='-'
        while o<len(fb):
            lk=struct.unpack_from('<H',fb,o)[0]
            if lk==0x1511:
                at,t=struct.unpack_from('<HI',fb,o+2); q=o+8+(4 if (at>>2)&7 in (4,6) else 0); n,q=cstr(fb,q)
                if n==s and nargs(R,t)==0: hit=at
                o=pad(fb,q); continue
            if lk==0x150f:
                c,ml=struct.unpack_from('<HI',fb,o+2); n,q=cstr(fb,o+8)
                if n==s:
                    mb=R[ml][1]; m=0
                    while m<len(mb):
                        at,_,t=struct.unpack_from('<HHI',mb,m); m+=8+(4 if (at>>2)&7 in (4,6) else 0)
                        if nargs(R,t)==0: hit=at
                o=pad(fb,q); continue
            if lk==0x1400: o=pad(fb,numleaf(fb,o+8)[1]); continue
            if lk in (0x1401,0x1402): o=pad(fb,numleaf(fb,numleaf(fb,o+12)[1])[1]); continue
            if lk==0x150d: o=pad(fb,cstr(fb,numleaf(fb,o+8)[1])[1]); continue
            if lk==0x150e: o=pad(fb,cstr(fb,o+8)[1]); continue
            if lk==0x1510: o=pad(fb,cstr(fb,o+8)[1]); continue
            if lk==0x1502: o=pad(fb,cstr(fb,numleaf(fb,o+4)[1])[1]); continue
            if lk==0x1409: o=pad(fb,o+8); continue
            if lk==0x1404: o=pad(fb,o+8); continue
            hit='record %x'%lk; break
        out.add(hit)
    def f(x): return x if isinstance(x,str) else '%s %s'%({1:'private',2:'protected',3:'public'}.get(x&3,'?'),'compgen' if x&0x100 else 'written')
    return '/'.join(sorted(f(x) for x in out))
def cls_of(leaf):
    m=re.match(r'\?\?0((?:\w+@)+)@[QIA]AE@XZ$',leaf)
    return '::'.join(reversed(m[1].rstrip('@').split('@'))) if m else None
def head(h):
    r=subprocess.run(['git','-C',S+'wt_cb2_h','show','origin/FullDecomp-C:rebuild/include/'+h],capture_output=True); return r.stdout.decode('latin-1') if r.returncode==0 else None
def decl(t,c):
    """lines that declare c() in a header text"""
    s=c.split('::')[-1]; return [l.strip()[:110] for l in t.split('\n') if re.search(r'(?<![~\w:])%s\s*\(\s*(?:void)?\s*\)'%re.escape(s),l.split('//')[0]) and not re.search(r'\breturn\b|\bnew\b|=\s*%s'%re.escape(s),l)]
if __name__=='__main__':
    may=S+'wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py'
    rows=[]
    for K in sys.argv[1:]:
        R=L+'r/%s/'%K; seen=set()
        H={os.path.relpath(f,R+'inc'):open(f,errors='replace').read() for f in glob.glob(R+'inc/*/*.h')}
        for a in open(R+'in.txt').read().split():
            f=R+'e/%s.cpp'%a
            t=open(f,errors='replace').read() if os.path.exists(f) else ''
            m=re.search(r'(?m)^// Leaf: (\S+)',t); lf=m[1] if m else ''
            if not lf.startswith('??0'): continue
            c=cls_of(lf)
            if not c: rows.append((K,a,lf,'has arguments','','','','')); continue
            seen.add(c); h='engine/%s.h'%c.replace('::','_'); s=c.split('::')[-1]
            ht=H.get(h) or H.get('engine/%s.h'%s) or head(h) or head('engine/%s.h'%s) or ''
            d=decl(ht,c); thin=bool(re.search(r'(?m)^#include "\S*src/compiled/',t)); own=bool(re.search(r'(?m)^%s::%s\s*\('%(re.escape(s),re.escape(s)),t))
            rows.append((K,a,c,ctor('Ego_r',c),ctor('FableWin',c),'thin' if thin else 'own text','body written in the row' if own else 'no body in the row','header: '+(' | '.join(d) if d else 'no declaration' if ht else 'no header')))
        for h,t in sorted(H.items()):
            o=head(h) or ''
            for c in sorted(set(re.findall(r'(?m)^\s*(?:class|struct)\s+(\w+)\b[^;]*$',t))):
                n=[x for x in decl(t,c) if x not in decl(o,c)]
                if n and c not in seen: rows.append((K,'-',c,ctor('Ego_r',c),ctor('FableWin',c),h,'new declaration',' | '.join(n)))
    ad=[r[1] for r in rows if r[1]!='-']
    out=subprocess.run(['python3',S+'research/maylist.py',may]+ad,capture_output=True,text=True,env=dict(os.environ,S=S.rstrip('/'))).stdout.strip().split('\n')[-1]
    miss=set(re.findall(r'\b00[0-9a-f]{6}\b',out.split('missing',1)[1]))
    for r in rows: print('\t'.join(r+('-' if r[1]=='-' else 'not on MAY' if r[1] in miss else 'MAY',)))
