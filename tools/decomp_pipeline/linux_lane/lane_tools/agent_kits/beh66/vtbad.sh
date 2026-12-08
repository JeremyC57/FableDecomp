#!/bin/bash
# vtbad.sh <vft> <n>: vftable slots whose bound spelling(s) are in no PDB set (vtdump + PDB filter)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
cd $A; python3 tools/vtdump.py $1 $2 2>&1 | python3 -c "
import sys
G='$W/ghidra_out/'
pdb=set()
for f,c in (('egor_pdb_names.tsv',1),('fablewin_pdb_names.tsv',1),('egod_carved_names.tsv',0)):
  for l in open(G+f,errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>c: pdb.add(q[c])
for l in sys.stdin:
  q=l.split()
  if len(q)<3: print(l.strip()); continue
  alts=q[2].split('|')
  if not any(a in pdb for a in alts): print(l.strip()[:200])
"
