"""split.py ADDR... : for data/function targets: every spelling bound to the address, with the landed rows whose CURRENT source names its identifier (or the census shows it), and the claim state on origin/FullDecomp"""
import re,sys,os,collections,subprocess,glob
A=set(sys.argv[1:]); B=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] in A: B[q[1]].add(q[0])
N={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/candidates/manual/naming/status/NAMES.tsv',errors='replace') if l.split('\t')[0] in A}
norm=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
C=os.environ['CENSUS_CACHE']; new={}
for e in os.scandir(C):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in new or new[a][0]<m: new[a]=(m,e.path)
S={x:t for t in B for x in B[t] if norm(x)!=norm(N.get(t,''))}; U=collections.defaultdict(set)
for a,(m,p) in new.items():
    for l in open(p,errors='replace'):
        x=l.split('\t')[0]
        if x in S: U[x].add(a)
ident=lambda x:(re.match(r'\?+(?:_7)?\$?(\w+)@',x) or [0,x])[1]
rows=set().union(*U.values()) if U else set()
mine=set(re.findall(r'\b[0-9a-f]{8}\b',open(os.environ['S']+'/p7_inflight/ED4.txt').read()))
CL={}
r=subprocess.run(['git','show','origin/FullDecomp:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'],capture_output=True).stdout.decode('utf-8','replace').split('\n')
for l in r:
    q=l.split('\t')
    if len(q)>4:
        for a in re.findall(r'[0-9a-f]{8}',q[2]): 
            if a in rows: CL[a]=(q[0],q[1],q[4],q[5][:60] if len(q)>5 else '')
F={}
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'): F[f[-12:-4]]=f
for t in sorted(B):
    print('==',t,N.get(t))
    for x in sorted(B[t]):
        if x not in S: continue
        o=[]
        for a in sorted(U[x]):
            src=open(F[a],errors='replace').read() if a in F else ''; src=re.sub(r'//[^\n]*','',src); inc=ident(x) in src
            if a in mine: o.append(a+':MINE'+('' if inc else ':notinsource')); continue
            o.append(a+(':'+'/'.join(CL[a][:3]) if a in CL else ':unclaimed')+('' if inc else ':notinsource'))
        print('  ',x[:90],'|',' '.join(o) or 'NO USER')
