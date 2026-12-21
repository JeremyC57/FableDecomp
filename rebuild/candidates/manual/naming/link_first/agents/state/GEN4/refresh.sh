#!/bin/bash
# refresh.sh : GEN4 full candidate refresh at the worktree HEAD (tracker, index x2, evidence x2, self-only candidates, stand-in candidates, chains)
source $S/gen4/env.sh
export W=$S/wt_gen1 GEN=$S/gen4; cd $S/gen4; set -e
echo START $(date +%T) HEAD $(git -C $W rev-parse --short=10 HEAD)
(cd $W && python3 tools/decomp_pipeline/naming_status.py --out $S/gen4/trk --dump-rec $S/gen4/rec.json > $S/gen4/trk.log 2>&1)
python3 - <<'PY'
import json,re,os
S=os.environ['S']; W=S+'/wt_gen1'; trk=json.load(open(S+'/gen4/rec.json'))
LF=W+'/rebuild/candidates/manual/naming/link_first'
DONE=('agree_pdb','agree_std','agree_descriptive','generated_linkonly','agree_proc','agree_unverified','rtti_identified')
o=open(S+'/gen4/OPEN_NOW.tsv','w'); o.write('address\tgroup\tstatus_now\n'); n=0
for i in (1,2,3):
    for l in open('%s/LINK_BREAKING_OPEN.part%d.tsv'%(LF,i)):
        q=l.rstrip('\n').split('\t')
        if not re.fullmatch(r'[0-9a-f]{8}',q[0]) or q[3][0] not in '123': continue
        st=(trk.get(q[0]) or {}).get('status','-')
        if st in DONE: continue
        o.write('%s\t%s\t%s\n'%(q[0],q[3],st)); n+=1
print('open',n)
PY
OUT=$S/gen4/idx nice -n 10 python3 $S/gen1/tools/build_index.py > idx.log 2>&1
OUT=$S/gen4/idx_new SYMMAP=$S/codex_review/symbol_map/out_d1bddab846 nice -n 10 python3 $S/gen1/tools/build_index.py > idx_new.log 2>&1
OUT=$S/gen4/idx nice -n 10 python3 $S/gen1/tools/evidence.py OPEN_NOW.tsv EVIDENCE_OLDMAP.tsv > evidence.log 2>&1
OUT=$S/gen4/idx_new nice -n 10 python3 $S/gen1/tools/evidence.py OPEN_NOW.tsv EVIDENCE_NEWMAP.tsv > evidence_new.log 2>&1
echo EVIDENCE_DONE $(date +%T)
python3 tools/cidx.py so/cidx.pkl
python3 tools/so_cands.py
python3 tools/so_agent_rows.py
python3 tools/b_claims.py
IDXDIR=$S/gen4/idx EVID=EVIDENCE_OLDMAP.tsv OUTSFX=.oldmap python3 tools/candidates4.py > cand_old.log 2>&1
IDXDIR=$S/gen4/idx_new EVID=EVIDENCE_NEWMAP.tsv OUTSFX=.newmap python3 tools/candidates4.py > cand_new.log 2>&1
python3 - <<'PY'
import os
G=os.environ['S']+'/gen4'; g1=set(open(os.environ['S']+'/p7_inflight/GEN1.txt').read().split())
for b in ('CANDIDATES','CANDIDATES_VENDOR'):
    o=open(G+'/'+b+'.oldmap.tsv').read().splitlines(); n=open(G+'/'+b+'.newmap.tsv').read().splitlines()
    oa={l.split('\t')[0] for l in o[1:]}
    keep=[l for l in n[1:] if l.split('\t')[0] in oa and l.split('\t')[0] not in g1]
    open(G+'/'+b+'4.tsv','w').write('\n'.join([n[0]]+keep)+'\n'); print(b,len(keep))
PY
echo CANDS_DONE $(date +%T)
for d in c4 v4 so; do rm -rf $d/t2; done
./run_chain.sh $S/gen4/c4 $S/gen4/c4/t2 $S/gen4/CANDIDATES4.tsv > c4/run_t2.log 2>&1
./run_chain.sh $S/gen4/v4 $S/gen4/v4/t2 $S/gen4/CANDIDATES_VENDOR4.tsv > v4/run_t2.log 2>&1
./run_chain.sh $S/gen4/so $S/gen4/so/t2 $S/gen4/so/CANDIDATES_SO.tsv > so/run_t2.log 2>&1
echo REFRESH_DONE $(date +%T)
