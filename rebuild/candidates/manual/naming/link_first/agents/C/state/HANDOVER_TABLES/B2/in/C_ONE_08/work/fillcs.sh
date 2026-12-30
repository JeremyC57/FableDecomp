# fillcs.sh : census entries of landed rows that the shared census has not read yet, into the own folder w/cs (hard links of the shared one), with the unchanged census program
source ./e8.sh; CS=$PWD/w/cs/census; N=$PWD; cp -aln $S/census/cache/. $CS/cache/ 2>/dev/null; cp $S/census/ovr.json $CS/
python3 - <<'P'
import sys,os; W=os.environ['W'].rstrip('/'); sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
P=CP.pairs(W,'w/cs/census/cache'); open('w/cs/miss','w').write('\n'.join(P[1])+'\n'); print('without an entry',len(P[1]))
P
( source $S/wine/env.sh >/dev/null 2>&1; export S=$N/w/cs FABLE_ROOT=$W CENSUS_OVERRIDE=$CS/ovr.json CENSUS_TAG=me- PYTHONDONTWRITEBYTECODE=1; cd $W; for w in 0 1; do nice -n 10 python3 $CS/drv.py $w 2 $N/w/cs/miss > $CS/logs/o$w 2>&1 & done; wait )
for a in $(cat w/cs/miss); do head -qn1 $CS/cache/$a.*.tsv 2>/dev/null | cut -f2 | tail -1; done | sort | uniq -c
