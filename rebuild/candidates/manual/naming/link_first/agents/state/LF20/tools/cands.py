# cands.py : tier C candidates for LF20 (group 1, outside B band/list, not paused/held), sorted by recipe + confidence
import csv,collections,re,glob,os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
W=S+'/wt_lf3'
r=list(csv.DictReader(open(S+'/research/pilot/EVIDENCE_ALL.tsv'),delimiter='\t'))
own=set()
for f in glob.glob(S+'/p7_inflight/*.txt')+[S+'/hp_samples/active.txt']:
    if f.endswith('LF1.txt'): continue
    for l in open(f):
        m=re.match(r'\s*(?:0x)?([0-9a-fA-F]{8})',l)
        if m: own.add(m.group(1).lower())
for l in open(W+'/rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv'):
    m=re.match(r'\s*(?:0x)?([0-9a-fA-F]{8})',l)
    if m: own.add(m.group(1).lower())
held=set(x.lower() for x in '007adb50 006f4c20 00792880 00797c20 004ae200 004c2950 004c4490 00553c00 00630d00 00787f29 006f19a0 006f2350 0056a320 0056a5c0 00765cc0 00768fa0 00466f54 00467445 0046ad59 0046aecc 005c2831 0046bd11 0042fd58'.split())
want={'R2_TRACKER_PDB':0,'R1_RTTI_DTOR':1,'R1b_STORE_DTOR':3,'R3_CALLER_RESPELL':2,'R8a_BINDER_HEADER':4}
conf={'high':0,'medium-high':1,'medium':2,'low':3}
out=[]
for x in r:
    a=x['address'].lower()
    if x['group']!='1_collision' or x['recipe'] not in want: continue
    if 0x00900000<=int(a,16)<=0x00bfffff or a in own or a in held: continue
    if 'port' not in x['fix_kind'] and x['recipe']!='R3_CALLER_RESPELL': continue
    out.append((want[x['recipe']],conf.get(x['confidence'],9),a,x))
out.sort(key=lambda t:(t[0],t[1],t[2]))
import sys
for w,c,a,x in out:
    print('\t'.join([a,x['recipe'],x['confidence'],x['fix_kind'][:60],x['self'][:70],x['proposed'][:80],x['cluster_open'],x['n_exact_binders'],x['twins'][:40]]))
print(len(out),file=sys.stderr)
