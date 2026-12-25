#!/usr/bin/env python3
"""copies_before.py HAND.tsv ROWS.txt OUTDIR [names|old|all] : before a kit is built, reads the shared symbol cache ($S/orphan_cache, newest entry of each row) for
  NEW  every landed row outside the kit whose object defines a name the kit gives to one of its own functions (HAND.tsv lines with owner == target).
       That row is compiled at HEAD and its copy compared with Fable.exe at the home's address: EQ, or DIFF with the names it calls, and USED when a relocation of the object names the copy (class table, call; the weak ??_E alias counts).
       A DIFF copy that is USED has to be cured in the same kit or stays open work.
  OLD  every landed row outside the kit whose object defines or refers to a name that the kit removes (old self name that no other landed row keeps): the "orphaned spellings" of the full gate.
Env: S, W (tree to compile in, only read), LT, FABLE_EXE. One compile at a time, 90 s limit. Objects go to OUTDIR/obj and are used again. The cache can be older than the row's text or lack a row (the last line counts them):
this is a search ahead of time, steps 3d and 6b of the gate stay the proof."""
import sys,os,re,struct,subprocess,collections
W=os.environ['W'];LT=os.environ['LT'];os.chdir(W);sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator'];import decl_check as DC,census_pairs as CP
hand,rows,out=[os.path.abspath(x) if i<2 or os.path.isabs(x) else x for i,x in enumerate(sys.argv[1:4])];mode=sys.argv[4] if len(sys.argv)>4 else 'all'
R=set(re.findall(r'\b[0-9a-f]{8}\b',open(rows).read()));NEW={};OLD={};ent=CP.catalog('.');SELF=collections.defaultdict(set);H={}
for l in open('rebuild/oracles/self_symbols.tsv'): q=l.rstrip('\n').split('\t'); SELF[q[1]].add(q[0]);H[q[0]]=q[1]
for l in open(hand).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4: continue
    if q[0]==q[3]:
        if q[1]!=q[2]: NEW[q[2]]=q[0]
        if q[1]!=q[2] and not SELF[q[1]]-R: OLD[q[1]]=q[0]
best={}
for e in os.scandir(os.environ['S']+'/orphan_cache'):
    a=e.name[:8]
    if e.name.endswith('.tsv') and a in ent:
        m=e.stat().st_mtime
        if a not in best or m>best[a][0]: best[a]=(m,e.path)
D=collections.defaultdict(set);U=collections.defaultdict(set)
for a,(m,p) in best.items():
    if a in R: continue
    for l in open(p,errors='replace'):
        x=l[2:].rstrip('\n')
        if l[:1]=='D' and x in NEW: D[x].add(a)
        if x in OLD: U[x].add((a,'defines' if l[:1]=='D' else 'refers to'))
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
SEC=[(struct.unpack_from('<I',b,o+i*40+12)[0]+0x400000,struct.unpack_from('<I',b,o+i*40+16)[0],struct.unpack_from('<I',b,o+i*40+20)[0]) for i in range(n)]
def rd(a,k):
    for v,s,r in SEC:
        if v<=a<v+s: return b[r+a-v:r+a-v+k]
def obj(r):
    f=f'{out}/obj/{r}.obj'; os.makedirs(out+'/obj',exist_ok=True)
    if not os.path.exists(f): subprocess.run(['nice','-n','10','timeout','90','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],f]+[x for x in (ent[r].get('CompilerFlags') or '').split() if x not in('none','(none)','/O2','/Oy','/W3')],capture_output=True,env={**os.environ,'FABLE_ROOT':W})
    return f if os.path.exists(f) else None
def cmp(f,a,N):
    sc,sy=DC.read(f); K=DC._key(sc); i=[K[k] for k in K if k[2]==N]
    if not i: return None
    s=sc[i[0]]; d=bytearray(next(s[k] for k in ('data','raw','bytes') if k in s)); x=bytearray(rd(int(a,16),len(d))); C=[]
    for of,j,ty in s['rel']:
        t=struct.unpack_from('<I',x,of)[0]; t=(t+int(a,16)+of+4)&0xffffffff if ty==20 else t; w,h=H.get('%08x'%t),sy[j]['name']
        if w and not h.startswith('$') and w!=h: C.append(f'{t:08x} {w[:60]} / {h[:60]}')
        d[of:of+4]=x[of:of+4]=b'\0'*4
    while d and d[-1] in(0xcc,0x90): d.pop()
    al={N,N.replace('??_G','??_E',1)}; u=any(sy[j]['name'] in al for q,z in enumerate(sc) if z is not s and '.debug' not in str(z.get('name','')) for of,j,ty in z.get('rel',[]))
    return bytes(d)==bytes(x[:len(d)]),len(d),u,C
if mode in('all','names'):
    for N,a in sorted(NEW.items(),key=lambda x:x[1]):
        for r in sorted(D[N]):
            f=obj(r); c=cmp(f,a,N) if f else None
            if not c: print('NEW',a,'in',r,'no object' if not f else 'not defined at HEAD (old cache entry)',N[:100]); continue
            print('NEW',a,'in',r,'EQ' if c[0] else 'DIFF',c[1],'bytes','USED' if c[2] else 'unused',N[:100],('other names (landed / copy): '+'; '.join(c[3][:3])) if c[3] else '',flush=True)
if mode in('all','old'):
    for N,a in sorted(OLD.items(),key=lambda x:x[1]):
        for r,w in sorted(U[N]):
            leaf=re.search(r'^// Leaf:[ \t]*(\S+)',open('rebuild/src/compiled/'+ent[r]['Source'],errors='replace').read(),re.M); print('OLD',a,r,w,N[:120],'(own name of that row in its Leaf comment)' if leaf and leaf[1]==N else '')
print(len(NEW),'new names,',len(OLD),'removed names;',sum(1 for a in ent if a not in best),'landed rows have no cache entry')
