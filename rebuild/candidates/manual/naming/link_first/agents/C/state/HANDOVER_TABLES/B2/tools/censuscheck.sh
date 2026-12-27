#!/bin/bash
# censuscheck.sh TREE: stops (exit 1) when a catalog row of TREE has no census entry for the sha1 of its present text. Fill: census/fill.sh in wt_census at that head.
S=${S:?}; cd "$1" || exit 1; python3 - $S <<'P'
import os,sys,hashlib
S=sys.argv[1]; sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
C=set(os.listdir(S+'/census/cache')); ent=CP.catalog('.'); m=[a for a,e in ent.items() if a+'.'+hashlib.sha1(open('rebuild/src/compiled/'+e['Source'].replace('\\','/'),'rb').read()).hexdigest()+'.tsv' not in C]
print('CENSUS rows',len(ent),'missing',len(m),' '.join(sorted(m)[:20])); sys.exit(1 if m else 0)
P
