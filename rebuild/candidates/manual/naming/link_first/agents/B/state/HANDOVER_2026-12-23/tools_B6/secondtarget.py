"""secondtarget.py kNN [REV] : a name of HAND.tsv (new column) that FullDecomp's reloc_bindings.tsv or self_symbols.tsv binds to ANOTHER address through a row outside the kit (respell_batch: 'second target ... already bound')"""
import sys,subprocess,os,glob
P='LANEROOT/p9_b6/'; k=sys.argv[1]; rev=sys.argv[2] if len(sys.argv)>2 else 'origin/FullDecomp'
def sh(f): return subprocess.run(['git','-C','LANEROOT/wt_b6','show',f'{rev}:rebuild/oracles/{f}'],capture_output=True,text=True,errors='replace').stdout.replace('\r','').split('\n')
kit={os.path.basename(f)[:8] for f in glob.glob(P+k+'/thin/*.cpp')}
B={}
for l in sh('reloc_bindings.tsv'):
    q=l.split('\t')
    if len(q)>2: B.setdefault(q[0],set()).add((q[1],q[2]))
for l in sh('self_symbols.tsv'):
    q=l.split('\t')
    if len(q)>1: B.setdefault(q[1],set()).add((q[0],q[0]))
n=0; seen=set(); mine={}
for l in open(P+k+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4 or '?A0x' in q[2] or q[2].startswith('_$E'): continue   # per-file names
    mine.setdefault(q[2],set()).add(q[3])
    for t,o in B.get(q[2],()):
        for own in o.replace(',',' ').split():
            if t!=q[3] and own not in kit and (q[2],t,own) not in seen: seen.add((q[2],t,own)); print('STOP',q[2][:110],'kit',q[3],'HEAD',t,'by',own); n+=1
for s,t in mine.items():
    if len(t)>1: print('STOP two targets in HAND',s[:110],sorted(t)); n+=1
print('secondtarget:',k,n,'STOP'); sys.exit(1 if n else 0)
