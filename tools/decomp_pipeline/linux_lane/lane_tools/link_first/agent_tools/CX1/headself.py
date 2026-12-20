#!/usr/bin/env python3
# headself.py : for every open.tsv item, the row's self at the worktree HEAD (self_symbols.tsv) against the self recorded in open.tsv; prints items whose self changed (fixed by another kit)
import csv,subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_cx1'
t=subprocess.run(['git','-C',W,'show','HEAD:rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True,errors='replace').stdout
cur={l.split('\t')[0].lower():l.split('\t')[1] for l in t.splitlines() if '\t' in l}
n=0
for r in csv.DictReader(open(S+'/p9_cx1/open.tsv'),delimiter='\t'):
    a=r['addr']; c=cur.get(a)
    if c and c!=r['self']: n+=1; print(a,r['group'],r['self'][:60],'->',c[:90])
print('changed',n)
