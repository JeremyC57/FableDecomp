"""claimb.py ADDR... : claim lines of accounts B and C for the addresses, in COORDINATION_CLAIMS.tsv of origin/FullDecomp and origin/FullDecomp-B (after git fetch), and any other editor's inflight list"""
import subprocess,sys,os,glob
A=[a.lower() for a in sys.argv[1:]]; seen=set(); infl={p:set(open(p).read().split()) for p in glob.glob(os.environ['S']+'/p7_inflight/*.txt')}
for b in ('FullDecomp','FullDecomp-B','FullDecomp-C'):
    t=subprocess.run(['git','show','origin/%s:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'%b],capture_output=True,text=True,errors='replace').stdout
    for l in t.splitlines():
        q=l.split('\t')
        if len(q)>4 and q[1] in 'BC':
            for a in A:
                if a in l.lower() and (a,l) not in seen: seen.add((a,l)); print(a,q[0],q[1],q[4],q[2][:60],'|',(q[5] if len(q)>5 else '')[:120])
for a in A:
    w=[os.path.basename(p)[:-4] for p,s in infl.items() if a in s]
    if w!=['ED2']: print(a,'inflight:',w or 'nobody')
