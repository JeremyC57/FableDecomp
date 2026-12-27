"""basepair.py RDIR : b_pairs.tsv may hold two targets for one (row, old name, new name): the variable and a member of it (+4). respell_batch.py takes the first line,
so only the line of the variable itself may stay: the target that HAND0.tsv gives for the same three. No such line in HAND0.tsv: stop (exit 1). (CB2, 2026-12-27, C_STATICS_2 0x01229E80)"""
import sys,os,collections
R=sys.argv[1]; L=open(R+'/b_pairs.tsv').read().splitlines(); T=collections.defaultdict(set); H={}; F={}   # F: the target in the first line, the one the builder would take
for l in L:
    q=l.split('\t')
    if len(q)>3: T[tuple(q[:3])].add(q[3]); F.setdefault(tuple(q[:3]),q[3])
for l in (open(R+'/HAND0.tsv').read().splitlines() if os.path.exists(R+'/HAND0.tsv') else []):
    q=l.split('\t')
    if len(q)>3: H.setdefault(tuple(q[:3]),set()).add(q[3])
out=[]; bad=0
for k,t in sorted(T.items()):
    if len(t)<2: continue
    h=H.get(k,set())&t
    if len(h)!=1: print('BASEPAIR STOP',k[0],k[1][:60],sorted(t),'HAND0',sorted(H.get(k,set()))); bad=1
    else: print('BASEPAIR',k[0],k[2][:60],'keeps',*h,'drops',*sorted(t-h),'FIRST LINE WAS '+F[k] if F[k] not in h else '')
if bad: sys.exit(1)
for l in L:
    q=l.split('\t')
    if len(q)>3 and len(T[tuple(q[:3])])>1 and q[3] not in H[tuple(q[:3])]: continue
    out.append(l)
open(R+'/b_pairs.tsv','w').write('\n'.join(out)+'\n'); print('BASEPAIR',len(L),'lines,',len(L)-len(out),'dropped')
